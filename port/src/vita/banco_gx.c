/* RKO (26/11/26 08:02) — T9.2 (A): el pase G de scon4-banco (contrato port/src/vita/banco_ext.h; ADR 008, T9.2: el spike de la imagen): gxdec en el
 * A9 sobre un .dff de combate de SCON4 (port/src/gfx/dff.c lo lee; el reproductor pone la RAM de consola de cada frame), frame a frame, sin
 * GPU. Lo que hará el backend de la Vita antes de dibujar nada, medido por partes (µs de plat_us; todo arranca del MISMO registro de GX, el
 * de antes del frame, salvo «est», que lleva el suyo):
 *   us_h      gxdec con el hash FNV (el gxdec de siempre, scon4_gx), sin visitante
 *   us_sh     gxdec SIN el hash (banco_gx_sinhash.c: el mismo gxdec.c con GXDEC_SIN_HASH), sin visitante: el piso del decodificador
 *   us_est    el estado de GX al día: gxtrad_analizar (gxdec con hash + mapa de TLUT y mapas de textura, sin salida) + estado_gx_tomar +
 *             estado_gx_guardar (los 9400 bytes del estado serializable); lo que lleva el backend para poder restaurar y para no perder
 *             paletas que HSD no recarga
 *   us_vis    gxdec con hash + el visitante del censo de T9.0 (claves del TEV y del pipeline, texturas por etapa, lotes por estado, en
 *             tablas hash): una cota ALTA de lo que costará clasificar cada dibujo por estado
 *   us_cache  la cota de la CACHÉ DE DL: cada DL distinta (por dirección y tamaño) se decodifica la primera vez y las siguientes se saltan
 *             (como haría una caché de mallas): gxdec sin hash sobre la FIFO del frame sin los CALL_DL ya vistos + una consulta de la
 *             tabla por cada CALL_DL. Solo tiene sentido con un .dff grabado con el CALL_DL tal cual (dl_en_linea = 0; el de T9.0 lleva las
 *             DL en línea: ahí no hay CALL_DL y us_cache ≈ us_sh). Si el contenido de una DL ya vista cambia (se comprueba con un hash, FUERA
 *             de la medida) se cuenta en «dl_cambiadas»: la caché por dirección no valdría tal cual. Las órdenes de estado (BP/CP/XF) DENTRO
 *             de las DL se cuentan aparte («estado_en_dl»): si hay, saltar la DL deja el registro distinto y la cota es optimista.
 *   us_paq    RKO (27/11/26 23:15) — T9.9a (A): gxpaq_frame entero (port/src/gfx/gxpaq.h: gxestado + vértices canónicos + lotes por estado + la
 *             caché de mallas de las DL VALIDADA por contenido), con su propio GxEstado y su caché viva entre vueltas (vuelta 1 fría; las
 *             siguientes, calientes). Lleva el gxdec de scon4_gx (CON hash): sin él, restar ≈ us_h − us_sh. paq_lotes y paq_aciertos (aciertos de
 *             la caché de DL) van en el .gx.tsv.
 *   us_tex    RKO (28/11/26 02:22) — T9.9b (A): el trabajo de gxtex (port/src/gfx/gxtex.h) en cada dibujo, cronometrado solo alrededor de las llamadas
 *             (gxtex_mapa de los mapas sucios que el dibujo usa: ids, versiones —el hash del contenido, una vez por frame y clave—, búsqueda en
 *             la caché y, si falta, la conversión), sobre gxestado_frame con su propio GxEstado y la caché de texturas viva entre vueltas
 *             (vuelta 1 fría; las siguientes, calientes). tex_conv (conversiones del frame) y tex_kb (KiB vivos de la caché) van en el .gx.tsv.
 *             RKO (04/12/26 09:37) — T9.13a (B): las versiones van ahora por la memo de gxtex (GxTexCacheCfg.ver_modo: copia + comparación, la
 *             MISMA versión sin hashear si los bytes no cambian); opciones «tex_ver=N» (0 memo, por defecto; 1 el hash siempre = lo medido hasta
 *             T9.12b-3; 2 memo con el memcmp de la libc; 3 ablación sin validar, solo tiempo) y «tex_bytes» (fuera de us_tex: hash, comparación,
 *             memcmp y lectura sobre los mismos bytes del frame); lo de us_tex va además a <base>.gxtex.tsv y a unas líneas del resumen.
 *             RKO (04/12/26 10:22) — T9.13a (B): DECISIÓN DEL USUARIO (10:16): por defecto, la SUMA en lote (gxtex_cache_validar al empezar el
 *             frame, DENTRO de us_tex); tex_ver sigue la numeración nueva de gxtex.h (0 suma en lote, 1 hash, 2 memcmp, 3 ablación, 4 memo en
 *             lote exacta, 5 suma en el dibujo, 6 memo en el dibujo = la entrega 1); «tex_pld=N» = distancia del pld; autoprueba NEON siempre.
 * Y por frame, lo que cuenta el censo de T9.0 (build/t90/b/censo.c, copiado aquí: dibujos, vértices, bytes de vértice, dibujos con PNMTXIDX,
 * configuraciones del TEV y texturas distintas en el frame, copias del EFB, lotes por estado, dibujos de ≤ 4 vértices): en Linux, con el
 * mismo .dff, las mismas cifras que build/t90/b/med/<escena>.censo; más los bytes de la FIFO, de las DL y de la FIFO sin las DL ya vistas.
 * Fuera de la medida: aplicar las actualizaciones de memoria del frame (dff_repro_frame_entero), el pase del censo para contar (salvo us_vis),
 * construir la FIFO reducida y comprobar el contenido de las DL. Cada medida lee la misma FIFO justo después de la anterior: las cachés de la
 * CPU ya la tienen (la primera, us_h, es la única «fría»); en la Vita la L2 (512 KiB) no guarda un frame de combate (≈ 0,3-0,9 MB).
 *
 * escenarios.txt: «<nombre> <iso> <frames> G [opciones]»: lee <dir>/dff/<nombre>.dff (la ISO no se usa); frames = cuántos frames del .dff
 * (0 = todos). Opciones (separadas por espacios; van en el nombre de los resultados como en P: «G vueltas=2 hilo» → <nombre>.G-vueltas2-hilo.*):
 *   vueltas=N       recorre el .dff N veces (3 por defecto); las estadísticas son de las vueltas 2..N (cachés llenas, también la de DL) y la
 *                   1.ª se resume aparte («fría»: el primer frame con la caché de DL vacía)
 *   hilo            todo el bucle en OTRO hilo fijado al núcleo `nucleo=K` (1 por defecto): Vita: sceKernelCreateThread con
 *                   SCE_KERNEL_CPU_MASK_USER_K; Linux: pthread con afinidad a la K-ésima CPU permitida al proceso (como banco_video.c)
 *   carga           a la vez, un hilo que copia memoria sin parar (2 × 4 MiB, memcpy) en el núcleo `carga_nucleo=K` (0 por defecto): el choque
 *                   en el bus y la L2 (lo que haría la simulación en su núcleo); el resumen da su caudal
 *   cola            RKO (04/12/26 14:00) — T9.13b-1 (B): el lado de GX en COLA (port/src/gfx/gxcola.h; decisión del usuario 04/12/26, «c1»):
 *                   un hilo hace de juego (núcleo `cola_prod=K`, 2 por defecto): pone la RAM del frame N (dff_repro_frame_entero), lo mete en
 *                   la cola y sigue «jugando» `cola_j=MS` ms (memcpy de 256 KiB: lo de C+L2+A+D(N+1) del juego) hasta la BARRERA
 *                   (gxcola_juntar), y luego `cola_l=MS` ms más (la lógica L1(N+1), con gxcola parado) antes de poner la RAM del N+1. El
 *                   trabajador («scon4-gxcola», núcleo `nucleo=K`) hace por frame SOLO us_paq + us_tex (lo mismo que sin cola: misma salida
 *                   en el .gx.tsv: paq_lotes, paq_aciertos, tex_conv…; sin us_h/us_sh/us_est/us_vis/us_cache ni censo). Por frame, en
 *                   <base>.gxcola.tsv y el resumen: us_cola (TODO el trabajo: gxpaq_frame + la pasada de gxestado_frame de gxtex —con el
 *                   gxdec CON hash, otra decodificación de la FIFO— + gxtex; us_paq y us_tex son sus trozos), us_espera (lo que el juego espera en la barrera),
 *                   us_ret (de meter a que empieza el trabajador) y us_per (periodo del frame del juego). `cola_serie` = el mismo camino sin
 *                   hilo (el trabajo, dentro de meter, en el hilo del juego: la referencia). Con «carga», la carga en `carga_nucleo`.
 *                   RKO (04/12/26 14:21): por defecto UNA pasada: gxtex va dentro de gxpaq_frame (GxPaqConfig.cb_dibujo, sobre es_paq; us_paq
 *                   incluye entonces us_tex) y no hay gxestado_frame; `cola_dos` = las dos pasadas de arriba (la entrega 1, como referencia).
 * Salida: <base>.gx.tsv (una fila por vuelta y frame) y <base>.gx.txt (el resumen: p50/p95/p99/máx de cada medida, medias del censo, la
 * caché de DL); banco.c escribe <base>.resumen.txt y <base>.log.
 * Memoria (Vita): el .dff entero va al montón (dff_abrir: realloc a saltos hasta 64 MiB), más 25 MiB de la RAM del reproductor y ≈ 8 MiB de
 * tablas: por eso el montón de newlib del banco pasa de 64 a 128 MiB (banco.c); caben .dff de hasta 64 MiB.
 * Vita: el trampolín de las llamadas al sistema (trampolin.S) es GLOBAL y de un solo hilo (fila 98): con «hilo» o «carga» se apaga mientras
 * corren (aquí no hay corrutinas: cada hilo usa su pila) y se restaura al acabar; el hilo de gxdec no hace E/S ni reserva memoria (la carga
 * reserva sus 8 MiB al empezar, como en banco_video.c).
 * RKO (03/12/26 07:28) — T9.12 (A): ya no se apaga: el trampolín es POR HILO (TPIDRURO) y «scon4-carga» y «scon4-gx» se crean con plat_hilo_crear
 * (cada uno con su registro). */
#if !defined(__vita__)
#define _GNU_SOURCE
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "banco_ext.h"
#include "dff.h"
#include "estado_gx.h"
#include "gxdec.h"
#include "gxpaq.h" /* RKO (27/11/26 23:15) — T9.9a (A) */
#include "gxtex.h" /* RKO (28/11/26 02:22) — T9.9b (A) */
#include "gxcola.h" /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
#include "gxtrad.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#else
#include <pthread.h>
#include <sched.h>
#endif

/* banco_gx_sinhash.c: gxdec.c con GXDEC_SIN_HASH */
int bgx_sh_gxdec_run(GxDec* d, const uint8_t* fifo, uint32_t len, GxVisitante v, void* ud);

/* ------------------------------------------------------------------------------------- el censo (de build/t90/b/censo.c) -- */
/* Copiado de build/t90/b/censo.c (RKO 25/11/26 18:43, T9.0 B), sin cambios en lo que cuenta: el visitante, las tablas y las texturas. */
#define HCAP (1u << 16)
typedef struct { uint64_t k; uint32_t n; uint32_t extra; } Ent;
typedef struct { Ent* e; uint32_t n; } Tabla;
static int ins(Tabla* t, uint64_t k, uint32_t extra) { /* 1 si es nuevo */
    uint32_t i = (uint32_t)(k * 0x9E3779B97F4A7C15ull >> 48) & (HCAP - 1);
    if (!k) k = 1;
    while (t->e[i].k) { if (t->e[i].k == k) { t->e[i].n++; return 0; } i = (i + 1) & (HCAP - 1); }
    t->e[i].k = k; t->e[i].n = 1; t->e[i].extra = extra; t->n++; return 1;
}
static int tnew(Tabla* t) { t->e = calloc(HCAP, sizeof(Ent)); t->n = 0; return t->e ? 0 : -1; }
static void tclr(Tabla* t) { memset(t->e, 0, HCAP * sizeof(Ent)); t->n = 0; }
static uint64_t fnv(uint64_t h, uint32_t v) { for (int i = 0; i < 4; i++) { h ^= (v >> (8 * i)) & 0xFF; h *= 0x100000001b3ull; } return h; }

static const int bw[16] = {8, 8, 8, 8, 4, 4, 4, 0, 8, 8, 4, 0, 0, 0, 8, 0}, bh[16] = {8, 4, 4, 4, 4, 4, 4, 0, 8, 4, 4, 0, 0, 0, 8, 0};
static const int bpp[16] = {4, 8, 8, 16, 16, 16, 32, 0, 4, 8, 16, 0, 0, 0, 4, 0};
static const int vbpp[16] = {8, 8, 16, 16, 16, 32, 32, 0, 4, 8, 32, 0, 0, 0, 4, 0};
static const int vbpp_rgba[16] = {8, 8, 16, 16, 16, 32, 32, 0, 32, 32, 32, 0, 0, 0, 4, 0};

typedef struct {
    Tabla tev_tot, tev_fr, pip_tot, vfmt_tot, tex_tot, tex_fr;
    uint64_t dib, vtx, vbytes, dib_env, vtx_env, dib_tex;
    uint32_t copias, copias_px;
    uint64_t tex_nat_fr, tex_vita_fr, tex_rgba_fr;
    uint64_t tex_nat_tot, tex_vita_tot, tex_rgba_tot;
    uint32_t etapas_hist[17];
    uint64_t ult_estado; uint64_t cambios, pequenos, xf_entre;
    uint32_t xf_desde_dib;
    /* T9.2 (A): además, los CALL_DL de la FIFO del frame (posición, dirección, tamaño) y las órdenes de estado dentro de las DL */
    uint32_t n_dl, cap_dl;
    struct { uint32_t pos, dir, tam; } *dl;
    uint64_t estado_en_dl, bytes_dl;
} Censo;

static uint32_t niveles(const GxRegFile* r, int m) {
    uint32_t m0 = r->bp[(m < 4 ? 0x80 : 0xA0) + (m & 3)], m1 = r->bp[(m < 4 ? 0x84 : 0xA4) + (m & 3)];
    uint32_t mn = (m0 >> 5) & 7;
    if (mn == 1 || mn == 2 || mn == 5 || mn == 6) return ((m1 >> 8) & 0xFF) / 16 + 1;
    return 1;
}
static void textura(Censo* c, const GxRegFile* r, int m) {
    uint32_t i0 = r->bp[(m < 4 ? 0x88 : 0xA8) + (m & 3)], i3 = r->bp[(m < 4 ? 0x94 : 0xB4) + (m & 3)];
    uint32_t w = (i0 & 0x3FF) + 1, h = ((i0 >> 10) & 0x3FF) + 1, f = (i0 >> 20) & 0xF, dir = (i3 & 0xFFFFFF) << 5, nv = niveles(r, m);
    uint64_t k = fnv(fnv(fnv(0xcbf29ce484222325ull, dir), i0), nv);
    if (!bw[f]) return;
    uint64_t nat = 0, vi = 0, rg = 0;
    for (uint32_t l = 0; l < nv && w && h; l++) {
        uint32_t ww = (w + bw[f] - 1) / bw[f] * bw[f], hh = (h + bh[f] - 1) / bh[f] * bh[f];
        nat += (uint64_t)ww * hh * bpp[f] / 8; vi += (uint64_t)ww * hh * vbpp[f] / 8; rg += (uint64_t)ww * hh * vbpp_rgba[f] / 8;
        w >>= 1; h >>= 1;
    }
    if (ins(&c->tex_fr, k, 0)) { c->tex_nat_fr += nat; c->tex_vita_fr += vi; c->tex_rgba_fr += rg; }
    if (ins(&c->tex_tot, k, f)) { c->tex_nat_tot += nat; c->tex_vita_tot += vi; c->tex_rgba_tot += rg; }
}

static int vis(void* ud, const GxRegFile* r, const GxCmd* cm) {
    Censo* c = ud;
    /* T9.2 (A): los CALL_DL de la FIFO (para la caché de DL) y lo que cambia el estado dentro de una DL */
    if (cm->tipo == GXDEC_CALL_DL && cm->prof == 0 && c->n_dl < c->cap_dl) {
        c->dl[c->n_dl].pos = cm->pos, c->dl[c->n_dl].dir = cm->dl_dir, c->dl[c->n_dl].tam = cm->dl_tam;
        c->n_dl++;
        c->bytes_dl += cm->dl_tam;
    }
    if (cm->prof == 1 && (cm->tipo == GXDEC_BP || cm->tipo == GXDEC_CP || cm->tipo == GXDEC_XF || cm->tipo == GXDEC_XF_INDX)) c->estado_en_dl++;
    if (cm->tipo == GXDEC_BP && cm->reg == 0x52 && !(cm->valor & (1u << 14))) {
        uint32_t s = r->bp[0x4A];
        c->copias++; c->copias_px += ((s & 0x3FF) + 1) * (((s >> 10) & 0x3FF) + 1);
    }
    if (cm->tipo == GXDEC_XF || cm->tipo == GXDEC_XF_INDX) c->xf_desde_dib = 1;
    if (cm->tipo != GXDEC_DIBUJO || cm->nvtx == 0) return 0;
    uint32_t gm = r->bp[0x00];
    uint32_t ntex = gm & 0xF, ncol = (gm >> 4) & 7, nst = ((gm >> 10) & 0xF) + 1, nind = (gm >> 16) & 7;
    uint64_t h = 0xcbf29ce484222325ull;
    h = fnv(h, gm & 0x7FFFF & ~(3u << 14)); /* sin cull (bits 14-15): no es del sombreador */
    for (uint32_t s = 0; s < nst; s++) {
        h = fnv(h, r->bp[0xC0 + 2 * s]); h = fnv(h, r->bp[0xC1 + 2 * s]);
        uint32_t tr = r->bp[0x28 + s / 2]; h = fnv(h, (s & 1) ? (tr >> 12) & 0xFFF : tr & 0xFFF);
        if (nind) h = fnv(h, r->bp[0x10 + s]);
    }
    for (int k = 0; k < 8; k++) h = fnv(h, r->bp[0xF6 + k]);
    h = fnv(h, (r->bp[0xF3] >> 16) & 0xFF);
    h = fnv(h, (r->bp[0xF1] >> 20) & 0xF);
    if (nind) { h = fnv(h, r->bp[0x27]); }
    h = fnv(h, r->xf_reg[0x09]);
    for (int k = 0x0E; k <= 0x11; k++) h = fnv(h, r->xf_reg[k]);
    h = fnv(h, r->xf_reg[0x3F]);
    for (uint32_t k = 0; k < ntex && k < 8; k++) { h = fnv(h, r->xf_reg[0x40 + k]); h = fnv(h, r->xf_reg[0x50 + k]); }
    (void)ncol;
    ins(&c->tev_tot, h, nst); ins(&c->tev_fr, h, nst);
    uint32_t vk = (uint32_t)fnv(fnv(fnv(fnv(0xcbf29ce484222325ull, r->cp[0x50]), r->cp[0x60]), r->cp[0x70 + cm->vat]), r->cp[0x80 + cm->vat]);
    uint64_t pk = fnv(fnv(fnv(fnv(fnv(h, r->bp[0x40]), r->bp[0x41] & ~0u), (gm >> 14) & 3), vk), r->bp[0x43]);
    ins(&c->pip_tot, pk, 0); ins(&c->vfmt_tot, vk, 0);
    c->etapas_hist[nst]++;
    c->dib++; c->vtx += cm->nvtx; c->vbytes += (uint64_t)cm->nvtx * cm->vsz;
    GxVtxAttr a[GXDEC_NATTR]; gxdec_vtx(r, cm->vat, a);
    if (a[GXDEC_ATTR_PNMTXIDX].tipo) { c->dib_env++; c->vtx_env += cm->nvtx; }
    /* texturas de las etapas usadas (tref con enable) e indirectas */
    uint32_t usados = 0;
    for (uint32_t s = 0; s < nst; s++) {
        uint32_t tr = r->bp[0x28 + s / 2], e = (s & 1) ? tr >> 12 : tr;
        if (e & 0x40) usados |= 1u << (e & 7);
    }
    for (uint32_t s = 0; s < nind && s < 4; s++) usados |= 1u << ((r->bp[0x27] >> (6 * s)) & 7);
    if (usados) c->dib_tex++;
    for (int m = 0; m < 8; m++) if (usados & (1u << m)) textura(c, r, m);
    { uint64_t e = pk; for (int m = 0; m < 8; m++) if (usados & (1u << m)) { e = fnv(e, r->bp[(m < 4 ? 0x94 : 0xB4) + (m & 3)]); e = fnv(e, r->bp[(m < 4 ? 0x88 : 0xA8) + (m & 3)]); e = fnv(e, r->bp[(m < 4 ? 0x80 : 0xA0) + (m & 3)]); }
      e = fnv(e, r->bp[0x20]); e = fnv(e, r->bp[0x21]); /* scissor */
      if (e != c->ult_estado) c->cambios++;
      c->ult_estado = e; }
    if (cm->nvtx <= 4) c->pequenos++;
    if (c->xf_desde_dib) c->xf_entre++;
    c->xf_desde_dib = 0;
    return 0;
}
static void nada(void* ud, const void* d, uint32_t n) { (void)ud; (void)d; (void)n; }

/* ----------------------------------------------------------------------------------------------------------- la caché de DL -- */
/* abierta, por (dirección, tamaño); el hash del contenido solo para comprobar (fuera de la medida) */
#define DLCAP (1u << 15)
typedef struct { uint64_t k, h; } DlEnt;
static DlEnt* dlc;
static uint32_t dlc_n;
static uint32_t dl_ranura(uint64_t k) { return (uint32_t)(k * 0x9E3779B97F4A7C15ull >> 40) & (DLCAP - 1); }
/* la consulta de la medida: 1 si está */
static int dl_esta(uint64_t k) {
    uint32_t i = dl_ranura(k);
    while (dlc[i].k) { if (dlc[i].k == k) return 1; i = (i + 1) & (DLCAP - 1); }
    return 0;
}
static uint64_t hash_bytes(const uint8_t* p, uint32_t n) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

/* ------------------------------------------------------------------------------------------------------------- el trabajo -- */
typedef struct {
    uint16_t vuelta, frame;
    uint32_t dib, vtx, vbytes, dib_env, vtx_env, tev, tex, copias, lotes, peq;
    uint32_t b_fifo, b_dl, n_dl, dl_nuevas, b_red;
    uint32_t us_h, us_sh, us_est, us_vis, us_cache;
    uint32_t us_paq, paq_lotes, paq_aciertos; /* RKO (27/11/26 23:15) — T9.9a (A) */
    /* RKO (04/12/26 09:36) — T9.13a (A): el desglose de us_paq (GxPaqStats.us_* con «paq_fases»; anidados) y los bytes hasheados y copiados */
    uint32_t paq_val, paq_rep, paq_fre, paq_lote, paq_hv, paq_copia, paq_dib, paq_vtx;
    uint32_t paq_ya, paq_tramos; /* RKO (04/12/26 10:19) — T9.13a (A): bytes que «ya estaban» (no se copian) y tramos repetidos en bloque */
    uint32_t us_tex, tex_conv, tex_kb;        /* RKO (28/11/26 02:22) — T9.9b (A) */
    /* RKO (04/12/26 09:37) — T9.13a (B): versiones de gxtex por la memo (iguales a la copia / hasheadas, KiB de copias) y, con «tex_bytes», el
     * coste por byte de cada forma de validar sobre los mismos bytes del frame (fuera de us_tex): hash, comparación propia, memcmp, solo leer */
    uint32_t tex_m_ig, tex_m_hash, tex_m_kb, tex_b_kb, tex_b_hash, tex_b_cmp, tex_b_libc, tex_b_leer;
    /* RKO (04/12/26 09:54) — T9.13a (B): el lote (µs de gxtex_cache_validar, dentro de us_tex; validadas y usadas sin leer), los ids por el atajo y
     * con «tex_bytes» la suma de una lectura (gxtex_suma) y leer con NEON */
    uint32_t tex_lote_us, tex_lote_ig, tex_lote_us_n, tex_ids_at, tex_ids_le, tex_b_suma, tex_b_leern;
    /* RKO (04/12/26 10:22) — T9.13a (B): tramos cronometrados de us_tex en el frame (cada uno, dos plat_us) y con «tex_bytes»: KB distintos (la
     * unión de los rangos de la memo: lo que se leería sin repetir) y µs de 1000 plat_us (lo que la medida añade por tramo) */
    uint32_t tex_tramos, tex_b_union_kb, tex_b_reloj1000;
    uint32_t us_cola, us_espera, us_ret, us_per; /* RKO (04/12/26 14:00) — T9.13b-1 (B): el modo «cola» (cabecera) */
} Fila;

typedef struct {
    const BancoCtx* ctx;
    Dff d;
    DffRepro rp;
    GxRegFile r_ini;   /* el registro grabado (dff_estado_regfile), al empezar cada vuelta */
    EstadoGx e_ini;    /* el del traductor tras la FIFO de estado inicial (con las TLUT), al empezar cada vuelta */
    GxTrad tr;
    Censo c;
    uint8_t* red;      /* la FIFO del frame sin los CALL_DL ya vistos */
    uint32_t cap_red;
    uint8_t est_buf[ESTADO_GX_TAM];
    Fila* filas;
    uint32_t nfr, vueltas, nfilas;
    int hilo, carga, nucleo, carga_nucleo;
    /* resultados del trabajo (sin E/S dentro) */
    int err;
    char msg[200];
    uint64_t dl_cambiadas, dl_vistas, estado_en_dl, errores_gxdec;
    uint32_t ult_rc;
    GxEstado es_paq; /* RKO (27/11/26 23:15) — T9.9a (A): us_paq (su estado y su caché de DL, vivos entre vueltas) */
    GxPaq paq;
    int paq_listo;
    int paq_sinhash, paq_fases; /* RKO (04/12/26 09:36) — T9.13a (A): opciones del pase G para us_paq (cabecera: «paq_*») */
    uint32_t paq_abl;
    GxEstado es_tex; /* RKO (28/11/26 02:22) — T9.9b (A): us_tex (su estado y su caché de texturas, vivos entre vueltas) */
    GxTexCache texc;
    unsigned tex_sucias;
    uint64_t tex_us;
    int tex_listo;
    int tex_ver, tex_bytes; /* RKO (04/12/26 09:37) — T9.13a (B): opciones del pase G para us_tex (cabecera: «tex_*») */
    uint32_t tex_auto_mal, tex_auto_n; /* RKO (04/12/26 10:02) — T9.13a (B): la autoprueba de gxtex_iguales y gxtex_suma (NEON en la Vita) */
    uint32_t tex_pld, tex_tramos; /* RKO (04/12/26 10:22) — T9.13a (B): «tex_pld=N» (GxTexCacheCfg.pld) y los tramos del frame */
    /* RKO (04/12/26 14:00) — T9.13b-1 (B): el modo «cola» (cabecera): opciones, la cola, el búfer del «juego» y sus cuentas */
    int cola, cola_serie, cola_prod, cola_dos; /* cola_dos: RKO (04/12/26 14:21), la pasada doble de la entrega 1 */
    uint32_t cola_juego_ms, cola_l1_ms;
    GxCola gc;
    uint8_t* juego_buf;
    uint64_t juego_bytes, cola_dormidas, cola_esperas, cola_despertares;
} Trabajo;

/* RKO (28/11/26 02:22) — T9.9b (A): el camino de las texturas del backend (como port/tests/gxtex_medir.c): en cada dibujo, los mapas pendientes pasan a
 * sucios (con su gxestado_tex_tlut, como gxestado al resolver) y se convierten los que el dibujo usa; solo eso se cronometra */
static int vis_tex(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* cm, const GxEstOrden* o) {
    Trabajo* w = (Trabajo*)ud;
    unsigned pend, usar, m;
    int re;
    uint64_t t0;
    (void)o;
    if (cm->tipo != GXDEC_DIBUJO) return 0;
    pend = gxestado_tex_pendientes(es);
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &re);
    w->tex_sucias |= pend;
    usar = w->tex_sucias & gxtex_mapas_usados(r);
    if (usar == 0) return 0;
    w->tex_sucias &= ~usar;
    t0 = plat_us();
    for (m = 0; m < 8; m++)
        if (usar & (1u << m)) (void)gxtex_mapa(&w->texc, es, r, m);
    w->tex_us += plat_us() - t0;
    w->tex_tramos++; /* RKO (04/12/26 10:22) — T9.13a (B) */
    return 0;
}
/* RKO (04/12/26 14:21) — T9.13b-1 (B): vis_tex como gancho de gxpaq (GxPaqConfig.cb_dibujo: cada dibujo no vacío; una vez por DL en los aciertos
 * → idempotente: pend se vacía y usar = sucias & usados queda en 0) */
static void bg_cb_tex(void* ud, GxEstado* es, const GxRegFile* r) {
    GxCmd cm;
    memset(&cm, 0, sizeof cm);
    cm.tipo = GXDEC_DIBUJO;
    (void)vis_tex(ud, es, r, &cm, NULL);
}

/* RKO (04/12/26 09:37) — T9.13a (B): «tex_bytes»: lo que cuesta cada forma de validar las versiones sobre los MISMOS bytes del frame (las
 * texturas y TLUT que gxtex comprobó en él: gxtex_memo_frame; solo con la memo, tex_ver ≠ 1), fuera de us_tex y una tras otra (la L2 de 512 KiB
 * no guarda un frame: ≈ 650-740 KB de GX + sus copias): tex_b_hash = gxestado_hash (lo de T9.9b), tex_b_cmp = gxtex_iguales con la copia,
 * tex_b_libc = memcmp de la libc, tex_b_leer = solo leer los bytes (suma de palabras de 32 bits: el piso de una validación de una lectura) */
static volatile uint32_t bg_tex_sumidero;
static uint32_t bg_tex_leer(const uint8_t* p, uint32_t n) {
    uint32_t s = 0, x, i;
    for (i = 0; i + 4u <= n; i += 4u) memcpy(&x, p + i, 4), s += x;
    return s;
}
/* RKO (04/12/26 09:54) — T9.13a (B): leer con NEON de 64 en 64 bytes y pld 512 por delante (en el PC, el mismo bucle en C) */
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
static uint32_t bg_tex_leern(const uint8_t* p, uint32_t n) {
    uint32x4_t a = vdupq_n_u32(0), b = vdupq_n_u32(0);
    uint32_t i = 0;
    for (; i + 64u <= n; i += 64u) {
        __builtin_prefetch(p + i + 512);
        a = vaddq_u32(a, vreinterpretq_u32_u8(vld1q_u8(p + i))), b = vaddq_u32(b, vreinterpretq_u32_u8(vld1q_u8(p + i + 16u)));
        a = vaddq_u32(a, vreinterpretq_u32_u8(vld1q_u8(p + i + 32u))), b = vaddq_u32(b, vreinterpretq_u32_u8(vld1q_u8(p + i + 48u)));
    }
    a = vaddq_u32(a, b);
    return vgetq_lane_u32(a, 0) + vgetq_lane_u32(a, 1) + vgetq_lane_u32(a, 2) + vgetq_lane_u32(a, 3) + i;
}
#else
static uint32_t bg_tex_leern(const uint8_t* p, uint32_t n) { return bg_tex_leer(p, n & ~63u); }
#endif

/* RKO (04/12/26 10:02) — T9.13a (B): AUTOPRUEBA en el aparato de gxtex_iguales y gxtex_suma (en la Vita van por NEON, que el PC no ejecuta): con
 * búferes al azar de tamaños raros y desalineados, iguales = 1 con la copia y 0 con cada byte cambiado (todos hasta 1100 bytes; 300 al azar en
 * los grandes); la suma frente a una referencia escalar escrita aquí (carril = palabra LE % 16, h = h·P + (w ^ (w >> 15)), n en el valor
 * inicial, cola con ceros; RKO (04/12/26 10:22) — T9.13a (B): P = 0x9E3779B3 y el xorshift, como gxtex.h). Cuenta pruebas (tex_auto_n) y
 * fallos (tex_auto_mal: van al resumen y hacen que el pase salga con 1) */
static void bg_tex_suma_ref(const uint8_t* p, uint32_t n, uint32_t s[16]) {
    uint32_t i, k;
    for (k = 0; k < 16u; k++) s[k] = n ^ (k * 0x85EBCA77u);
    for (i = 0, k = 0; i < n; i += 4u, k = (k + 1u) & 15u) {
        uint32_t w = 0, j;
        for (j = 0; j < 4u && i + j < n; j++) w |= (uint32_t)p[i + j] << (8u * j);
        s[k] = s[k] * 0x9E3779B3u + (w ^ (w >> 15));
    }
}
static void bg_tex_autoprueba(Trabajo* w) {
    static const uint32_t TAM[] = {0, 1, 3, 4, 63, 64, 65, 255, 256, 257, 511, 512, 513, 1023, 1100, 4096 + 17, 65536 + 3, 300000};
    uint8_t *a = malloc(300000 + 64), *b = malloc(300000 + 64);
    uint32_t sem = 0x1234567u, t, d, i, n, j, s1[16], s2[16];
    if (!a || !b) { free(a), free(b); w->tex_auto_mal++; return; }
    for (t = 0; t < sizeof TAM / sizeof TAM[0]; t++)
        for (d = 0; d < 4; d++) { /* desalineado 0-3 en a, d·5 en b */
            uint8_t *x = a + d, *y = b + ((d * 5u) & 15u);
            n = TAM[t];
            for (i = 0; i < n; i++) sem = sem * 1664525u + 1013904223u, x[i] = (uint8_t)(sem >> 24);
            memcpy(y, x, n);
            w->tex_auto_n++;
            if (gxtex_iguales(x, y, n) != 1) w->tex_auto_mal++;
            gxtex_suma(x, n, s1), bg_tex_suma_ref(x, n, s2);
            w->tex_auto_n++;
            if (memcmp(s1, s2, sizeof s1) != 0) w->tex_auto_mal++;
            for (j = 0; j < (n <= 1100u ? n : 300u); j++) {
                uint32_t o = n <= 1100u ? j : (sem = sem * 1664525u + 1013904223u) % n;
                y[o] ^= (uint8_t)(1u << (j & 7u));
                w->tex_auto_n++;
                if (gxtex_iguales(x, y, n) != 0) w->tex_auto_mal++;
                y[o] ^= (uint8_t)(1u << (j & 7u));
                if (j < 64u || (j & 15u) == 0) { /* la suma con un byte cambiado = la de referencia (y distinta de la buena) */
                    x[o] ^= 0x5Au;
                    gxtex_suma(x, n, s1), bg_tex_suma_ref(x, n, s2);
                    w->tex_auto_n++;
                    if (memcmp(s1, s2, sizeof s1) != 0) w->tex_auto_mal++;
                    x[o] ^= 0x5Au;
                }
            }
        }
    free(a), free(b);
}

static void bg_tex_bytes(Trabajo* w, Fila* fl) {
    const uint8_t *p, *q;
    uint32_t i, n, s = 0, kb = 0;
    uint64_t t0;
    for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) kb += n;
    fl->tex_b_kb = kb >> 10;
    t0 = plat_us();
    for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) s ^= gxestado_hash(p, n);
    fl->tex_b_hash = (uint32_t)(plat_us() - t0);
    t0 = plat_us();
    for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) s += q ? (uint32_t)gxtex_iguales(p, q, n) : 0u;
    fl->tex_b_cmp = (uint32_t)(plat_us() - t0);
    t0 = plat_us();
    for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) s += q ? (uint32_t)(memcmp(p, q, n) == 0) : 0u;
    fl->tex_b_libc = (uint32_t)(plat_us() - t0);
    t0 = plat_us();
    for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) s += bg_tex_leer(p, n);
    fl->tex_b_leer = (uint32_t)(plat_us() - t0);
    { /* RKO (04/12/26 09:54) — T9.13a (B): la suma de los modos SUMA (una lectura, 16 polinomios NEON) y leer con NEON + pld (el piso de una lectura) */
        uint32_t su[16];
        t0 = plat_us();
        for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) gxtex_suma_pld(p, n, su, w->tex_pld), s += su[0]; /* RKO (04/12/26 10:22): con tex_pld */
        fl->tex_b_suma = (uint32_t)(plat_us() - t0);
        t0 = plat_us();
        for (i = 0; gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) s += bg_tex_leern(p, n);
        fl->tex_b_leern = (uint32_t)(plat_us() - t0);
    }
    { /* RKO (04/12/26 10:22) — T9.13a (B): la unión de los rangos (¿se lee algo dos veces?) y lo que cuestan 1000 plat_us */
        static struct { uintptr_t a, b; } R[4096], x;
        uint32_t nr = 0, j, k;
        uint64_t u = 0;
        uintptr_t fin = 0;
        for (i = 0; nr < 4096u && gxtex_memo_frame(&w->texc, &i, &p, &q, &n);) R[nr].a = (uintptr_t)p, R[nr].b = (uintptr_t)p + n, nr++;
        for (j = 1; j < nr; j++) /* inserción: pocas decenas */
            for (k = j; k > 0 && R[k - 1].a > R[k].a; k--) x = R[k], R[k] = R[k - 1], R[k - 1] = x;
        for (j = 0; j < nr; j++) {
            uintptr_t a = R[j].a > fin ? R[j].a : fin;
            if (R[j].b > a) u += R[j].b - a;
            if (R[j].b > fin) fin = R[j].b;
        }
        fl->tex_b_union_kb = (uint32_t)(u >> 10);
        t0 = plat_us();
        for (j = 0; j < 1000u; j++) s += (uint32_t)plat_us();
        fl->tex_b_reloj1000 = (uint32_t)(plat_us() - t0);
    }
    bg_tex_sumidero = s;
}

static void un_frame(Trabajo* w, uint32_t v, uint32_t f, GxDec* dec) {
    const uint8_t* p;
    uint32_t n, k, nr = 0, pos = 0;
    uint64_t t0;
    Fila* fl = &w->filas[w->nfilas];
    Censo* c = &w->c;
    GxRegFile r0;
    GxDec d2;
    int rc;

    if (dff_repro_frame_entero(&w->rp, f, &p, &n) != DFF_OK) { w->err = 1, snprintf(w->msg, sizeof w->msg, "frame %u: dff_repro_frame_entero", f); return; }
    r0 = dec->r;
    memset(fl, 0, sizeof *fl);
    fl->vuelta = (uint16_t)v, fl->frame = (uint16_t)f, fl->b_fifo = n;
    /* us_h: gxdec con hash */
    gxdec_iniciar(&d2, &w->rp.mem), d2.r = r0;
    t0 = plat_us();
    rc = gxdec_run(&d2, p, n, NULL, NULL);
    fl->us_h = (uint32_t)(plat_us() - t0);
    /* us_sh: sin hash */
    gxdec_iniciar(&d2, &w->rp.mem), d2.r = r0;
    t0 = plat_us();
    rc |= bgx_sh_gxdec_run(&d2, p, n, NULL, NULL);
    fl->us_sh = (uint32_t)(plat_us() - t0);
    /* us_est: el estado al día (registro, TLUT, mapas) y serializado */
    t0 = plat_us();
    rc |= gxtrad_analizar(&w->tr, p, n, &w->rp.mem);
    {
        EstadoGx e;
        estado_gx_tomar(&w->tr.es, &e);
        estado_gx_guardar(&e, w->est_buf, sizeof w->est_buf);
    }
    fl->us_est = (uint32_t)(plat_us() - t0);
    /* us_vis: el censo (y el registro que sigue al siguiente frame) */
    {
        uint64_t d0 = c->dib, v0 = c->vtx, b0 = c->vbytes, e0 = c->dib_env, ve0 = c->vtx_env, l0 = c->cambios, q0 = c->pequenos, s0 = c->estado_en_dl;
        uint32_t c0 = c->copias;
        tclr(&c->tev_fr), tclr(&c->tex_fr);
        c->tex_nat_fr = c->tex_vita_fr = c->tex_rgba_fr = 0;
        c->n_dl = 0, c->bytes_dl = 0;
        t0 = plat_us();
        rc |= gxdec_run(dec, p, n, vis, c);
        fl->us_vis = (uint32_t)(plat_us() - t0);
        fl->dib = (uint32_t)(c->dib - d0), fl->vtx = (uint32_t)(c->vtx - v0), fl->vbytes = (uint32_t)(c->vbytes - b0);
        fl->dib_env = (uint32_t)(c->dib_env - e0), fl->vtx_env = (uint32_t)(c->vtx_env - ve0), fl->tev = c->tev_fr.n, fl->tex = c->tex_fr.n;
        fl->copias = c->copias - c0, fl->lotes = (uint32_t)(c->cambios - l0), fl->peq = (uint32_t)(c->pequenos - q0);
        fl->n_dl = c->n_dl, fl->b_dl = (uint32_t)c->bytes_dl;
        if (v == 1) w->estado_en_dl += c->estado_en_dl - s0;
    }
    /* la FIFO reducida (fuera de la medida): sin los CALL_DL de DL ya vistas; las nuevas entran en la tabla */
    for (k = 0; k < c->n_dl; k++) {
        uint64_t key = ((uint64_t)c->dl[k].dir << 32) | c->dl[k].tam;
        const uint8_t* q = gxdec_host(&w->rp.mem, c->dl[k].dir, c->dl[k].tam);
        uint64_t h = q ? hash_bytes(q, c->dl[k].tam) : 0;
        uint32_t i = dl_ranura(key);
        while (dlc[i].k && dlc[i].k != key) i = (i + 1) & (DLCAP - 1);
        memcpy(w->red + nr, p + pos, c->dl[k].pos - pos), nr += c->dl[k].pos - pos;
        pos = c->dl[k].pos;
        if (dlc[i].k == key) { /* vista: se salta */
            w->dl_vistas++;
            if (dlc[i].h != h) w->dl_cambiadas++, dlc[i].h = h;
            pos += 9;
        } else if (dlc_n + 1 < DLCAP) { /* nueva: se decodifica (va en la FIFO reducida) y se apunta */
            dlc[i].k = key, dlc[i].h = h, dlc_n++;
            fl->dl_nuevas++;
        }
    }
    memcpy(w->red + nr, p + pos, n - pos), nr += n - pos;
    fl->b_red = nr;
    /* us_cache: una consulta por CALL_DL + gxdec sin hash sobre la FIFO reducida */
    gxdec_iniciar(&d2, &w->rp.mem), d2.r = r0;
    t0 = plat_us();
    {
        uint32_t esta = 0;
        for (k = 0; k < c->n_dl; k++) esta += (uint32_t)dl_esta(((uint64_t)c->dl[k].dir << 32) | c->dl[k].tam);
        rc |= bgx_sh_gxdec_run(&d2, w->red, nr, NULL, NULL);
        if (esta != c->n_dl) w->err = 1, snprintf(w->msg, sizeof w->msg, "frame %u: la caché de DL no tiene todas", f);
    }
    fl->us_cache = (uint32_t)(plat_us() - t0);
    /* RKO (27/11/26 23:15) — T9.9a (A): us_paq, gxpaq_frame con su estado (el que sigue al frame anterior) y la caché de DL viva */
    t0 = plat_us();
    rc |= gxpaq_frame(&w->paq, &w->es_paq, p, n, &w->rp.mem);
    fl->us_paq = (uint32_t)(plat_us() - t0);
    fl->paq_lotes = w->paq.st.lotes, fl->paq_aciertos = w->paq.st.dl_aciertos;
    { /* RKO (04/12/26 09:36) — T9.13a (A): el desglose (0 sin «paq_fases») y los bytes */
        const GxPaqStats* s = &w->paq.st;
        fl->paq_val = s->us_val, fl->paq_rep = s->us_rep, fl->paq_fre = s->us_fre, fl->paq_lote = s->us_lote;
        fl->paq_hv = s->bytes_hv, fl->paq_copia = s->bytes_copia, fl->paq_dib = s->dibujos, fl->paq_vtx = s->vertices;
        fl->paq_ya = s->ya_vtx + s->ya_mtx + s->ya_idx, fl->paq_tramos = s->tramos; /* RKO (04/12/26 10:19) — T9.13a (A) */
    }
    /* RKO (28/11/26 02:22) — T9.9b (A): us_tex, gxtex en los dibujos con su estado (el que sigue al frame anterior) y la caché de texturas viva */
    w->tex_us = 0;
    gxtex_cache_frame(&w->texc);
    t0 = plat_us(); /* RKO (04/12/26 09:54) — T9.13a (B): los modos LOTE validan al empezar el frame (la RAM ya es la del frame): DENTRO de us_tex */
    gxtex_cache_validar(&w->texc);
    fl->tex_lote_us = (uint32_t)(plat_us() - t0);
    w->tex_us += fl->tex_lote_us;
    rc |= gxestado_frame(&w->es_tex, p, n, &w->rp.mem, vis_tex, w);
    fl->us_tex = (uint32_t)w->tex_us, fl->tex_conv = w->texc.st.conversiones, fl->tex_kb = w->texc.st.kb_vivos;
    fl->tex_m_ig = w->texc.st.memo_iguales, fl->tex_m_hash = w->texc.st.memo_hash, fl->tex_m_kb = w->texc.st.memo_kb; /* RKO (04/12/26 09:37) — T9.13a (B) */
    fl->tex_lote_ig = w->texc.st.lote_iguales, fl->tex_lote_us_n = w->texc.st.lote_usadas; /* RKO (04/12/26 09:54) — T9.13a (B) */
    fl->tex_ids_at = w->texc.st.ids_atajo, fl->tex_ids_le = w->texc.st.ids_lentos;
    fl->tex_tramos = w->tex_tramos, w->tex_tramos = 0; /* RKO (04/12/26 10:22) — T9.13a (B) */
    if (w->tex_bytes) bg_tex_bytes(w, fl);
    if (rc) w->errores_gxdec++, w->ult_rc = (uint32_t)rc;
    w->nfilas++;
}

/* RKO (04/12/26 14:00) — T9.13b-1 (B): el modo «cola» (cabecera). El trabajador: lo de us_paq y us_tex de un_frame, igual (mismas llamadas y
 * mismos campos de la Fila, que es f->extra: la escribe solo el trabajador hasta juntar) */
static int bg_cola_trabajo(void* ud, const GxColaFrame* f) {
    Trabajo* w = (Trabajo*)ud;
    Fila* fl = (Fila*)f->extra;
    uint64_t t0 = plat_us(), t1;
    int rc;
    /* RKO (04/12/26 14:21) — T9.13b-1 (B): UNA pasada (por defecto): gxtex va DENTRO de gxpaq_frame (GxPaqConfig.cb_dibujo = bg_cb_tex, sobre
     * es_paq): la caché de texturas empieza el frame y valida ANTES; us_paq incluye entonces lo de gxtex (us_tex, cronometrado aparte, es su
     * trozo: el «gxpaq solo» es us_paq − us_tex). «cola_dos» = lo de la entrega 1 (gxpaq y luego gxestado_frame(es_tex) con vis_tex) */
    w->tex_us = 0;
    gxtex_cache_frame(&w->texc);
    t1 = plat_us();
    gxtex_cache_validar(&w->texc);
    fl->tex_lote_us = (uint32_t)(plat_us() - t1);
    w->tex_us += fl->tex_lote_us;
    t1 = plat_us();
    rc = gxpaq_frame(&w->paq, &w->es_paq, f->fifo, f->len, &w->rp.mem);
    fl->us_paq = (uint32_t)(plat_us() - t1);
    fl->paq_lotes = w->paq.st.lotes, fl->paq_aciertos = w->paq.st.dl_aciertos;
    {
        const GxPaqStats* s = &w->paq.st;
        fl->paq_val = s->us_val, fl->paq_rep = s->us_rep, fl->paq_fre = s->us_fre, fl->paq_lote = s->us_lote;
        fl->paq_hv = s->bytes_hv, fl->paq_copia = s->bytes_copia, fl->paq_dib = s->dibujos, fl->paq_vtx = s->vertices;
        fl->paq_ya = s->ya_vtx + s->ya_mtx + s->ya_idx, fl->paq_tramos = s->tramos;
    }
    if (w->cola_dos) rc |= gxestado_frame(&w->es_tex, f->fifo, f->len, &w->rp.mem, vis_tex, w);
    fl->us_tex = (uint32_t)w->tex_us, fl->tex_conv = w->texc.st.conversiones, fl->tex_kb = w->texc.st.kb_vivos;
    fl->tex_m_ig = w->texc.st.memo_iguales, fl->tex_m_hash = w->texc.st.memo_hash, fl->tex_m_kb = w->texc.st.memo_kb;
    fl->tex_lote_ig = w->texc.st.lote_iguales, fl->tex_lote_us_n = w->texc.st.lote_usadas;
    fl->tex_ids_at = w->texc.st.ids_atajo, fl->tex_ids_le = w->texc.st.ids_lentos;
    fl->tex_tramos = w->tex_tramos, w->tex_tramos = 0;
    fl->us_cola = (uint32_t)(plat_us() - t0);
    return rc;
}

#define BG_JUEGO_KB 256u
/* el «juego» entre meter y la barrera (y en L1): memcpy de 2 × 128 KiB hasta que pasen «ms» (0: nada); toca el bus como el juego */
static void bg_cola_jugar(Trabajo* w, uint32_t ms) {
    uint64_t t0 = plat_us(), fin = t0 + (uint64_t)ms * 1000u;
    const uint32_t h = BG_JUEGO_KB * 512u;
    if (!ms || !w->juego_buf) return;
    do {
        memcpy(w->juego_buf + h, w->juego_buf, h);
        memcpy(w->juego_buf, w->juego_buf + h, h);
        w->juego_bytes += 2u * h;
    } while (plat_us() < fin);
}

/* el productor (hace de juego): por frame, la RAM del frame N + meter + jugar + BARRERA + L1; las vueltas como bg_todo */
static void bg_cola_todo(Trabajo* w) {
    GxColaCfg cc;
    uint64_t t_ant = 0;
    memset(&cc, 0, sizeof cc);
    cc.trabajo = bg_cola_trabajo, cc.ud = w, cc.nucleo = w->nucleo, cc.pila = 1u << 20, cc.serie = w->cola_serie, cc.reloj = plat_us;
    if (gxcola_iniciar(&w->gc, &cc) != 0) { w->err = 1, snprintf(w->msg, sizeof w->msg, "cola: gxcola_iniciar no pudo (núcleo %d)", w->nucleo); return; }
    for (uint32_t v = 1; v <= w->vueltas && !w->err; v++) {
        /* nada pendiente aquí (cada frame junta): el trabajador está parado */
        estado_gx_poner(&w->es_paq, &w->e_ini);
        estado_gx_poner(&w->es_tex, &w->e_ini), w->tex_sucias = 0;
        for (uint32_t f = 0; f < w->nfr && !w->err; f++) {
            Fila* fl = &w->filas[w->nfilas];
            GxColaFrame cf;
            const uint8_t* p;
            uint32_t n;
            uint64_t t0 = plat_us(), t1;
            int rc;
            if (dff_repro_frame_entero(&w->rp, f, &p, &n) != DFF_OK) {
                w->err = 1, snprintf(w->msg, sizeof w->msg, "frame %u: dff_repro_frame_entero", f);
                break;
            }
            memset(fl, 0, sizeof *fl);
            fl->vuelta = (uint16_t)v, fl->frame = (uint16_t)f, fl->b_fifo = n;
            cf.n = f, cf.fifo = p, cf.len = n, cf.extra = fl;
            gxcola_meter(&w->gc, &cf); /* C(N) */
            bg_cola_jugar(w, w->cola_juego_ms); /* resto de C, L2, A, D(N+1) */
            t1 = plat_us();
            rc = gxcola_juntar(&w->gc); /* la barrera, al salir de D(N+1) */
            fl->us_espera = (uint32_t)(plat_us() - t1);
            fl->us_ret = w->gc.st.us_retraso;
            if (cc.serie) fl->us_espera = 0; /* en serie el trabajo fue dentro de meter */
            bg_cola_jugar(w, w->cola_l1_ms); /* L1(N+1): aquí el juego puede escribir la RAM de N */
            fl->us_per = t_ant ? (uint32_t)(t0 - t_ant) : 0;
            t_ant = t0;
            if (rc) w->errores_gxdec++, w->ult_rc = (uint32_t)rc;
            w->nfilas++;
        }
    }
    w->cola_dormidas = w->gc.st.dormidas, w->cola_esperas = w->gc.st.esperas, w->cola_despertares = w->gc.st.despertares;
    gxcola_cerrar(&w->gc);
}

static void bg_todo(Trabajo* w) {
    GxDec dec;
    if (w->cola) { bg_cola_todo(w); return; } /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
    for (uint32_t v = 1; v <= w->vueltas && !w->err; v++) {
        gxdec_iniciar(&dec, &w->rp.mem);
        dec.r = w->r_ini;
        estado_gx_poner(&w->tr.es, &w->e_ini);
        estado_gx_poner(&w->es_paq, &w->e_ini); /* RKO (27/11/26 23:15) — T9.9a (A): el de gxpaq (la caché de DL sigue viva) */
        estado_gx_poner(&w->es_tex, &w->e_ini), w->tex_sucias = 0; /* RKO (28/11/26 02:22) — T9.9b (A): el de gxtex (la caché sigue viva) */
        for (uint32_t f = 0; f < w->nfr && !w->err; f++) {
            un_frame(w, v, f, &dec);
            if (!w->hilo && w->ctx->despierta) w->ctx->despierta(); /* en otro hilo lo hace el que espera (bg_correr) */
        }
    }
}

/* --------------------------------------------------------------------------------------------------- hilos (otro núcleo) -- */
/* como banco_video.c (T8.25, C) */
static volatile int bg_carga_parar;
static volatile uint64_t bg_carga_bytes;

static void bg_carga_bucle(void) {
    size_t n = 4u << 20;
    uint8_t *a = malloc(n), *b = malloc(n);
    uint64_t hecho = 0;
    if (a && b) {
        memset(a, 0x5A, n), memset(b, 0xA5, n);
        while (!bg_carga_parar) {
            memcpy(b, a, n);
            memcpy(a, b, n);
            hecho += 2 * (uint64_t)n;
            bg_carga_bytes = hecho;
        }
    }
    free(a), free(b);
}

#if defined(__vita__)
/* RKO (03/12/26 07:28) — T9.12 (A): con plat_hilo_crear (registro propio en el trampolín por hilo): fn(void*) y núcleo k = bit k */
static int bg_vita_dec(void* p) {
    bg_todo((Trabajo*)p);
    return 0;
}
static int bg_vita_carga(void* p) {
    (void)p;
    bg_carga_bucle();
    return 0;
}
#else
static void* bg_pt_dec(void* p) {
    bg_todo((Trabajo*)p);
    return NULL;
}
static void* bg_pt_carga(void* p) {
    (void)p;
    bg_carga_bucle();
    return NULL;
}
static int bg_cpu(int k) { /* la K-ésima CPU permitida al proceso: -1 si no hay tantas */
    cpu_set_t s;
    if (sched_getaffinity(0, sizeof s, &s) != 0) return -1;
    for (int c = 0, i = 0; c < CPU_SETSIZE; c++)
        if (CPU_ISSET(c, &s) && i++ == k) return c;
    return -1;
}
#endif

static int bg_correr(Trabajo* w, double* mbs, char* donde, size_t ndonde) {
    uint64_t t0 = plat_us();
    /* RKO (04/12/26 14:00) — T9.13b-1 (B): con «cola», el hilo «scon4-gx» hace de juego en `cola_prod` (y gxcola, su trabajador, en `nucleo`) */
    const int nh = w->cola ? w->cola_prod : w->nucleo;
    *mbs = 0;
    bg_carga_parar = 0, bg_carga_bytes = 0;
    if (!w->hilo && !w->carga) {
        snprintf(donde, ndonde, "en el hilo del banco (sin fijar núcleo)");
        bg_todo(w);
        return 0;
    }
#if defined(__vita__)
    if ((w->hilo && (nh < 0 || nh > 2)) || (w->carga && (w->carga_nucleo < 0 || w->carga_nucleo > 2)) ||
        (w->cola && (w->nucleo < 0 || w->nucleo > 2)))
        return snprintf(w->msg, sizeof w->msg, "núcleo fuera de 0-2"), -1;
    /* RKO (03/12/26 07:28) — T9.12 (A): sin apagar el trampolín (por hilo); plat_hilo_crear registra cada hilo y plat_hilo_esperar lo borra */
    int tc = -1, td = -1;
    int r = 0;
    if (w->carga) {
        tc = plat_hilo_crear("scon4-carga", bg_vita_carga, NULL, 0x10000, 1u << w->carga_nucleo, 0); /* creado y sin arrancar: ya borrado */
        if (tc < 0) r = -1;
        else sceKernelDelayThread(200000); /* que la carga esté en marcha antes de medir */
    }
    if (r == 0 && w->hilo) {
        td = plat_hilo_crear("scon4-gx", bg_vita_dec, w, 1u << 20, 1u << nh, 0);
        if (td < 0) r = -1;
        else
            while (plat_hilo_esperar(td, NULL, 500000) == 1) /* esperar despertando la Vita (≥ 1 por segundo) */
                if (w->ctx->despierta) w->ctx->despierta();
    } else if (r == 0) {
        bg_todo(w);
    }
    double s = (double)(plat_us() - t0) / 1e6;
    bg_carga_parar = 1;
    if (tc >= 0) plat_hilo_esperar(tc, NULL, 0);
    if (r != 0) return snprintf(w->msg, sizeof w->msg, "no se pudo crear un hilo (0x%08X / 0x%08X)", (unsigned)td, (unsigned)tc), -1;
    *mbs = s > 0 ? (double)bg_carga_bytes / 1e6 / s : 0;
    snprintf(donde, ndonde, "%s", w->hilo ? "gxdec en el hilo «scon4-gx», núcleo " : "gxdec en el hilo del banco");
    if (w->hilo) snprintf(donde + strlen(donde), ndonde - strlen(donde), "%d", nh);
    if (w->cola) snprintf(donde + strlen(donde), ndonde - strlen(donde), " (el juego); gxcola %s %d", w->cola_serie ? "EN SERIE, sin hilo; núcleo pedido" : "en «scon4-gxcola», núcleo", w->nucleo);
    if (w->carga) snprintf(donde + strlen(donde), ndonde - strlen(donde), "; carga (memcpy 2 x 4 MiB) en el núcleo %d", w->carga_nucleo);
    return 0;
#else
    pthread_t pc, pd;
    int cd = bg_cpu(nh), cc = bg_cpu(w->carga_nucleo), r = 0, hay_c = 0;
    if ((w->hilo && cd < 0) || (w->carga && cc < 0) || (w->cola && bg_cpu(w->nucleo) < 0))
        return snprintf(w->msg, sizeof w->msg, "no hay tantas CPU permitidas"), -1;
    if (w->carga) {
        pthread_attr_t a;
        cpu_set_t s;
        CPU_ZERO(&s);
        CPU_SET(cc, &s);
        pthread_attr_init(&a);
        pthread_attr_setaffinity_np(&a, sizeof s, &s);
        if (pthread_create(&pc, &a, bg_pt_carga, NULL) != 0) r = -1;
        else hay_c = 1;
        pthread_attr_destroy(&a);
    }
    if (r == 0 && w->hilo) {
        pthread_attr_t a;
        cpu_set_t s;
        CPU_ZERO(&s);
        CPU_SET(cd, &s);
        pthread_attr_init(&a);
        pthread_attr_setaffinity_np(&a, sizeof s, &s);
        pthread_attr_setstacksize(&a, 1u << 20);
        if (pthread_create(&pd, &a, bg_pt_dec, w) != 0) r = -1;
        else pthread_join(pd, NULL);
        pthread_attr_destroy(&a);
    } else if (r == 0) {
        bg_todo(w);
    }
    double s = (double)(plat_us() - t0) / 1e6;
    bg_carga_parar = 1;
    if (hay_c) pthread_join(pc, NULL);
    if (r != 0) return snprintf(w->msg, sizeof w->msg, "no se pudo crear un hilo"), -1;
    *mbs = s > 0 ? (double)bg_carga_bytes / 1e6 / s : 0;
    snprintf(donde, ndonde, "%s", w->hilo ? "gxdec en un hilo fijado a la CPU " : "gxdec en el hilo del banco");
    if (w->hilo) snprintf(donde + strlen(donde), ndonde - strlen(donde), "%d (índice %d entre las permitidas)", cd, nh);
    if (w->cola) snprintf(donde + strlen(donde), ndonde - strlen(donde), " (el juego); gxcola %s %d (índice %d)", w->cola_serie ? "EN SERIE, sin hilo; CPU pedida" : "en su hilo, CPU",
                          bg_cpu(w->nucleo), w->nucleo); /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
    if (w->carga) snprintf(donde + strlen(donde), ndonde - strlen(donde), "; carga (memcpy 2 x 4 MiB) en la CPU %d (índice %d entre las permitidas)", cc, w->carga_nucleo);
    return 0;
#endif
}

/* ------------------------------------------------------------------------------------------------------------- resumen -- */
static int cmp32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
/* p50/p95/p99/máx y media (ms) de la columna desplazada «off» de las filas de las vueltas ≥ vmin */
static void bg_estad(const Trabajo* w, size_t off, uint32_t vmin, uint32_t* tmp, double out[5]) {
    uint32_t n = 0;
    double s = 0;
    for (uint32_t i = 0; i < w->nfilas; i++)
        if (w->filas[i].vuelta >= vmin) tmp[n] = *(const uint32_t*)((const uint8_t*)&w->filas[i] + off), s += tmp[n++];
    memset(out, 0, 5 * sizeof out[0]);
    if (!n) return;
    qsort(tmp, n, sizeof tmp[0], cmp32);
    out[0] = tmp[n / 2] / 1e3, out[1] = tmp[(uint32_t)((uint64_t)n * 95 / 100)] / 1e3, out[2] = tmp[(uint32_t)((uint64_t)n * 99 / 100)] / 1e3;
    out[3] = tmp[n - 1] / 1e3, out[4] = s / n / 1e3;
}

/* RKO (04/12/26 09:37) — T9.13a (B): lo de us_tex aparte: <base>.gxtex.tsv (una fila por vuelta y frame) y unas líneas para el resumen (en txt,
 * hasta cap; devuelve lo escrito): el modo de las versiones, la memo (iguales / hasheadas por frame, KiB de copias) y con «tex_bytes» el p50 de
 * cada forma de validar (ms y MB/s sobre los KB del frame) */
static size_t bg_tex_resumen(const Trabajo* w, uint32_t vmin, uint32_t* tmp, char* txt, size_t cap) {
    /* RKO (04/12/26 09:55) — T9.13a (B): + los modos 4-6, el lote, el atajo de ids, la suma y leer con NEON */
    /* RKO (04/12/26 10:22) — T9.13a (B): numeración nueva (decisión del usuario 10:16: la suma en lote por defecto) */
    static const char* const MODO[8] = {"suma en lote (por defecto; NO exacta como la copia)", "hash siempre (T9.9b)", "memo (memcmp de la libc)",
                                        "ABLACIÓN (sin validar)", "memo en lote (exacta)", "suma en el dibujo", "memo en el dibujo (exacta; entrega 1)", "?"};
    char ruta[600];
    FILE* f;
    double e[5], kb = 0, ig = 0, ha = 0, mkb = 0, lig = 0, lus = 0, iat = 0, ile = 0, tra = 0, ukb = 0, rel = 0;
    uint32_t n = 0, i;
    size_t k = 0;
    snprintf(ruta, sizeof ruta, "%s.gxtex.tsv", w->ctx->base);
    remove(ruta); /* Vita3K no trunca con «w» */
    if ((f = fopen(ruta, "w")) != NULL) {
        fprintf(f, "# RKO — scon4-banco pase G, us_tex (T9.13a B): tex_ver=%d; µs por frame; tex_b_* solo con tex_bytes (fuera de us_tex)\n", w->tex_ver);
        fprintf(f, "vuelta\tframe\tus_tex\ttex_conv\ttex_kb\tmemo_iguales\tmemo_hash\tmemo_kb\tb_kb\tb_us_hash\tb_us_cmp\tb_us_libc\tb_us_leer\t"
                   "lote_us\tlote_iguales\tlote_usadas\tids_atajo\tids_lentos\tb_us_suma\tb_us_leern\ttramos\tb_union_kb\tb_us_reloj1000\n");
        for (i = 0; i < w->nfilas; i++) {
            const Fila* x = &w->filas[i];
            fprintf(f, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n", x->vuelta, x->frame, x->us_tex,
                    x->tex_conv, x->tex_kb, x->tex_m_ig, x->tex_m_hash, x->tex_m_kb, x->tex_b_kb, x->tex_b_hash, x->tex_b_cmp, x->tex_b_libc,
                    x->tex_b_leer, x->tex_lote_us, x->tex_lote_ig, x->tex_lote_us_n, x->tex_ids_at, x->tex_ids_le, x->tex_b_suma, x->tex_b_leern,
                    x->tex_tramos, x->tex_b_union_kb, x->tex_b_reloj1000); /* RKO (04/12/26 10:22) — T9.13a (B): + tramos, unión, reloj */
        }
        fclose(f);
    }
    for (i = 0; i < w->nfilas; i++)
        if (w->filas[i].vuelta >= vmin) {
            const Fila* x = &w->filas[i];
            kb += x->tex_b_kb, ig += x->tex_m_ig, ha += x->tex_m_hash, mkb += x->tex_m_kb, n++;
            lig += x->tex_lote_ig, lus += x->tex_lote_us_n, iat += x->tex_ids_at, ile += x->tex_ids_le;
            tra += x->tex_tramos, ukb += x->tex_b_union_kb, rel += x->tex_b_reloj1000; /* RKO (04/12/26 10:22) — T9.13a (B) */
        }
    if (n) kb /= n, ig /= n, ha /= n, mkb /= n, lig /= n, lus /= n, iat /= n, ile /= n, tra /= n, ukb /= n, rel /= n;
    if (cap < 768) return 0;
    k += (size_t)snprintf(txt + k, cap - k, "us_tex (T9.13a B): versiones = %s (tex_ver=%d); memo: %.1f iguales y %.1f hasheadas por frame, %.0f KiB de copias\n",
                          MODO[w->tex_ver & 7], w->tex_ver, ig, ha, mkb);
    bg_estad(w, offsetof(Fila, tex_lote_us), vmin, tmp, e);
    k += (size_t)snprintf(txt + k, cap - k, "  lote: p50 %.3f ms (dentro de us_tex), %.1f validadas y %.1f usadas sin leer por frame; ids: %.1f por el atajo, %.1f lentos\n",
                          e[0], lig, lus, iat, ile);
    /* RKO (04/12/26 10:22) — T9.13a (B): tramos cronometrados por frame (cada uno, 2 plat_us dentro de us_tex) y, con tex_bytes, lo que cuesta */
    k += (size_t)snprintf(txt + k, cap - k, "  medida: %.1f tramos por frame en us_tex; tex_pld=%u%s", tra, w->tex_pld, w->tex_bytes ? "" : "\n");
    if (w->tex_bytes)
        k += (size_t)snprintf(txt + k, cap - k, "; 1000 plat_us = %.0f µs (≈ %.3f ms de reloj por frame); KB distintos (unión) %.0f de %.0f\n", rel,
                              rel / 1000.0 * 2.0 * tra / 1000.0, ukb, kb);
    k += (size_t)snprintf(txt + k, cap - k, "  autoprueba de gxtex_iguales/gxtex_suma: %u pruebas, %u FALLOS%s\n", w->tex_auto_n, w->tex_auto_mal,
                          w->tex_auto_mal ? " (¡MAL!)" : ""); /* RKO (04/12/26 10:02) — T9.13a (B) */
    if (w->tex_bytes) {
        static const struct { const char* n; size_t off; } B[] = {{"hash", offsetof(Fila, tex_b_hash)}, {"cmp", offsetof(Fila, tex_b_cmp)},
                                                                  {"libc", offsetof(Fila, tex_b_libc)}, {"leer", offsetof(Fila, tex_b_leer)},
                                                                  {"suma", offsetof(Fila, tex_b_suma)}, {"leerN", offsetof(Fila, tex_b_leern)}};
        k += (size_t)snprintf(txt + k, cap - k, "  tex_bytes (%.0f KB/frame), p50 ms (MB/s):", kb);
        for (i = 0; i < 6; i++) {
            bg_estad(w, B[i].off, vmin, tmp, e);
            k += (size_t)snprintf(txt + k, cap - k, " %s %.3f (%.0f)", B[i].n, e[0], e[0] > 0 ? kb * 1024.0 / 1e6 / (e[0] / 1e3) : 0.0);
        }
        k += (size_t)snprintf(txt + k, cap - k, "\n");
    }
    return k < cap ? k : cap - 1;
}

/* RKO (04/12/26 14:00) — T9.13b-1 (B): lo del modo «cola»: <base>.gxcola.tsv (una fila por vuelta y frame) y unas líneas para el resumen
 * (p50/p95/p99/máx/media en ms de us_cola, us_espera, us_ret, us_per y, como referencia, us_paq y us_tex dentro de us_cola) */
static size_t bg_cola_resumen(const Trabajo* w, uint32_t vmin, uint32_t* tmp, char* txt, size_t cap) {
    static const struct { const char* n; size_t off; } C[] = {
        {"us_cola   gxpaq+gxtex en el trabajador", offsetof(Fila, us_cola)}, {"us_espera el juego en la barrera", offsetof(Fila, us_espera)},
        {"us_ret    de meter a empezar", offsetof(Fila, us_ret)},             {"us_per    periodo del juego", offsetof(Fila, us_per)}};
    char ruta[600];
    FILE* f;
    double e[5];
    size_t k = 0;
    snprintf(ruta, sizeof ruta, "%s.gxcola.tsv", w->ctx->base);
    remove(ruta); /* Vita3K no trunca con «w» */
    if ((f = fopen(ruta, "w")) != NULL) {
        fprintf(f, "# RKO — scon4-banco pase G, modo cola (T9.13b-1 B): %s; cola_j=%u cola_l=%u ms; µs por frame\n",
                w->cola_serie ? "EN SERIE" : "trabajador en su hilo", (unsigned)w->cola_juego_ms, (unsigned)w->cola_l1_ms);
        fprintf(f, "vuelta\tframe\tus_cola\tus_paq\tus_tex\tus_espera\tus_ret\tus_per\tpaq_lotes\tpaq_aciertos\ttex_conv\n");
        for (uint32_t i = 0; i < w->nfilas; i++) {
            const Fila* x = &w->filas[i];
            fprintf(f, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n", x->vuelta, x->frame, x->us_cola, x->us_paq, x->us_tex, x->us_espera, x->us_ret,
                    x->us_per, x->paq_lotes, x->paq_aciertos, x->tex_conv);
        }
        fclose(f);
    }
    if (cap < 700) return 0;
    /* RKO (04/12/26 14:21) — T9.13b-1 (B): + una/dos pasadas */
    k += (size_t)snprintf(txt + k, cap - k, "COLA (T9.13b-1 B, barrera al salir del dibujo N+1): %s, %s; juego %u ms antes de la barrera + %u ms de L1\n",
                          w->cola_serie ? "EN SERIE (referencia)" : "trabajador en su hilo",
                          w->cola_dos ? "DOS pasadas (gxpaq + gxestado_frame de gxtex)" : "UNA pasada (gxtex en cb_dibujo de gxpaq; us_paq lo incluye)",
                          (unsigned)w->cola_juego_ms, (unsigned)w->cola_l1_ms);
    for (unsigned m = 0; m < sizeof C / sizeof C[0]; m++) {
        bg_estad(w, C[m].off, vmin, tmp, e);
        k += (size_t)snprintf(txt + k, cap - k, "  %-38s %7.3f %7.3f %7.3f %7.3f %7.3f\n", C[m].n, e[0], e[1], e[2], e[3], e[4]);
    }
    k += (size_t)snprintf(txt + k, cap - k, "  esperas %llu, dormidas %llu, despertares %llu; juego: %.0f MB copiados\n", (unsigned long long)w->cola_esperas,
                          (unsigned long long)w->cola_dormidas, (unsigned long long)w->cola_despertares, (double)w->juego_bytes / 1e6);
    return k < cap ? k : cap - 1;
}

static Trabajo W; /* grande (GxTrad, el búfer del estado): fuera de la pila */

int banco_gx(const BancoCtx* ctx) {
    Trabajo* w = &W;
    char ruta[600], donde[200];
    double mbs = 0;
    int rc = 2;
    uint64_t t0;

    memset(w, 0, sizeof *w);
    w->ctx = ctx;
    w->vueltas = 3, w->nucleo = 1, w->carga_nucleo = 0;
    w->cola_prod = 2; /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
    w->tex_ver = GXTEX_VER_DEF; /* RKO (04/12/26 11:19) — T9.13a (B): sin tex_ver=N, el defecto de gxtex según la plataforma (en la Vita, 0) */
    { /* opciones */
        char a[192], *t, *sp = NULL;
        snprintf(a, sizeof a, "%s", ctx->arg ? ctx->arg : "");
        for (t = strtok_r(a, " \t", &sp); t; t = strtok_r(NULL, " \t", &sp)) {
            if (!strncmp(t, "vueltas=", 8)) w->vueltas = (uint32_t)atoi(t + 8);
            else if (!strcmp(t, "hilo")) w->hilo = 1;
            else if (!strncmp(t, "nucleo=", 7)) w->nucleo = atoi(t + 7);
            else if (!strcmp(t, "carga")) w->carga = 1;
            else if (!strncmp(t, "carga_nucleo=", 13)) w->carga_nucleo = atoi(t + 13);
            /* RKO (04/12/26 09:36) — T9.13a (A): us_paq con el gxdec SIN hash (bgx_sh_gxdec_run, como irá en la Vita), con el desglose por fases
             * (GxPaqConfig.reloj = plat_us) y con ablaciones (GXPAQ_ABL_*: la salida de gxpaq NO vale, solo el tiempo) */
            else if (!strcmp(t, "paq_sinhash")) w->paq_sinhash = 1;
            else if (!strcmp(t, "paq_fases")) w->paq_fases = 1;
            else if (!strncmp(t, "paq_abl=", 8)) w->paq_abl = (uint32_t)strtoul(t + 8, NULL, 0);
            /* RKO (04/12/26 09:37) — T9.13a (B): us_tex con las versiones por GxTexCacheCfg.ver_modo y «tex_bytes» (el coste por byte de cada
             * validación, fuera de us_tex). RKO (04/12/26 10:22): numeración de gxtex.h tras la decisión del usuario (0 = suma en lote, por defecto;
             * 1 el hash; 2 memcmp libc; 3 ablación; 4 memo en lote exacta; 5 suma en el dibujo; 6 memo en el dibujo) y «tex_pld=N» (GxTexCacheCfg.pld) */
            else if (!strncmp(t, "tex_ver=", 8)) w->tex_ver = atoi(t + 8);
            else if (!strcmp(t, "tex_bytes")) w->tex_bytes = 1;
            else if (!strncmp(t, "tex_pld=", 8)) w->tex_pld = (uint32_t)atoi(t + 8);
            /* RKO (04/12/26 14:00) — T9.13b-1 (B): el modo «cola» (cabecera) */
            else if (!strcmp(t, "cola")) w->cola = 1;
            else if (!strcmp(t, "cola_serie")) w->cola = 1, w->cola_serie = 1;
            else if (!strcmp(t, "cola_dos")) w->cola = 1, w->cola_dos = 1; /* RKO (04/12/26 14:21) — T9.13b-1 (B) */
            else if (!strncmp(t, "cola_prod=", 10)) w->cola_prod = atoi(t + 10);
            else if (!strncmp(t, "cola_j=", 7)) w->cola_juego_ms = (uint32_t)atoi(t + 7); /* nombres cortos: la etiqueta de los resultados es de 48 */
            else if (!strncmp(t, "cola_l=", 7)) w->cola_l1_ms = (uint32_t)atoi(t + 7);
            else { ctx->pant("pase G: opción desconocida «%s»\n", t); return 2; }
        }
        if (w->vueltas < 1 || w->vueltas > 100) { ctx->pant("pase G: vueltas=1..100\n"); return 2; }
        if (w->cola) { /* RKO (04/12/26 14:00) — T9.13b-1 (B): el juego va en su hilo; tex_bytes no cabe en el trabajador */
            w->hilo = 1;
            if (w->tex_bytes || w->cola_juego_ms > 100 || w->cola_l1_ms > 100) { ctx->pant("pase G: cola sin tex_bytes y cola_j/cola_l ≤ 100\n"); return 2; }
            if (w->cola_juego_ms || w->cola_l1_ms) w->juego_buf = malloc(BG_JUEGO_KB * 1024u);
            if ((w->cola_juego_ms || w->cola_l1_ms) && !w->juego_buf) { ctx->pant("pase G: sin memoria\n"); return 2; }
            if (w->juego_buf) memset(w->juego_buf, 0x3C, BG_JUEGO_KB * 1024u);
        }
    }
    snprintf(ruta, sizeof ruta, "%s/dff/%s.dff", ctx->dir, ctx->nombre);
    ctx->pant("pase G: %s, %u vueltas%s%s\n", ruta, w->vueltas, w->hilo ? ", en otro hilo" : "", w->carga ? ", con carga" : "");
    t0 = plat_us();
    if (dff_abrir(&w->d, ruta) != DFF_OK) { ctx->pant("pase G: %s\n", w->d.error); fprintf(stderr, "pase G: %s\n", w->d.error); return 2; }
    w->nfr = ctx->frames && ctx->frames < w->d.n_frames ? ctx->frames : w->d.n_frames;
    ctx->pant("  .dff: %u frames (uso %u), %.1f MB, %s; leído en %.1f s\n", w->d.n_frames, w->nfr, (double)w->d.tam / 1e6, w->d.cab.juego,
              (double)(plat_us() - t0) / 1e6);
    /* RKO (26/11/26 09:53) — T9.2 (orq): %zu → %lu con conversión: la newlib de VitaSDK no conoce %zu, descoloca los argumentos y el %s siguiente
     * leía basura (caída en strlen en la Vita real, sesión del 26/11/26; la misma trampa que en T8.25) */
    fprintf(stderr, "pase G: %s: %u frames (uso %u), %lu bytes, juego «%s», FIFO %llu B, actualizaciones %llu B\n", ruta, w->d.n_frames, w->nfr,
            (unsigned long)w->d.tam, w->d.cab.juego, (unsigned long long)w->d.bytes_fifo, (unsigned long long)w->d.bytes_act);
    {
        uint32_t maxf = 0;
        for (uint32_t f = 0; f < w->nfr; f++)
            if (w->d.frames[f].fifo_tam > maxf) maxf = w->d.frames[f].fifo_tam;
        w->cap_red = maxf + 64;
    }
    w->c.cap_dl = 1u << 16;
    w->red = malloc(w->cap_red);
    w->filas = calloc((size_t)w->nfr * w->vueltas, sizeof(Fila));
    w->c.dl = calloc(w->c.cap_dl, sizeof *w->c.dl);
    dlc = calloc(DLCAP, sizeof(DlEnt)), dlc_n = 0;
    if (!w->red || !w->filas || !w->c.dl || !dlc || tnew(&w->c.tev_tot) || tnew(&w->c.tev_fr) || tnew(&w->c.pip_tot) || tnew(&w->c.vfmt_tot) ||
        tnew(&w->c.tex_tot) || tnew(&w->c.tex_fr) || dff_repro_iniciar(&w->rp, &w->d, 1) != DFF_OK) {
        ctx->pant("pase G: sin memoria\n");
        goto fin;
    }
    w->rp.texturas_antes = 1; /* como el censo y dffview */
    dff_estado_regfile(&w->d, &w->r_ini);
    { /* RKO (04/12/26 09:36) — T9.13a (A): la configuración de siempre (gxpaq_iniciar con NULL) + las opciones paq_* */
        GxPaqConfig pc;
        memset(&pc, 0, sizeof pc);
        pc.max_paleta = GXPAQ_PALETA_DEF, pc.cache_kb = GXPAQ_CACHE_KB_DEF, pc.cache_dl = 1;
        if (w->paq_sinhash) pc.dec_run = bgx_sh_gxdec_run;
        if (w->paq_fases) pc.reloj = plat_us;
        pc.ablar = w->paq_abl;
        if (w->cola && !w->cola_dos) pc.cb_dibujo = bg_cb_tex, pc.ud = w; /* RKO (04/12/26 14:21) — T9.13b-1 (B): gxtex en la pasada de gxpaq */
        gxestado_iniciar(&w->es_paq), gxpaq_iniciar(&w->paq, &pc), w->paq_listo = 1; /* RKO (27/11/26 23:15) — T9.9a (A) */
    }
    { /* RKO (04/12/26 09:37) — T9.13a (B): la configuración de siempre (gxtex_cache_iniciar con NULL) + tex_ver */
        GxTexCacheCfg tc;
        memset(&tc, 0, sizeof tc);
        tc.ver_modo = (uint8_t)w->tex_ver;
        tc.pld = (uint16_t)w->tex_pld; /* RKO (04/12/26 10:22) — T9.13a (B) */
        gxestado_iniciar(&w->es_tex), gxtex_cache_iniciar(&w->texc, &tc), w->tex_listo = 1; /* RKO (28/11/26 02:22) — T9.9b (A) */
        bg_tex_autoprueba(w); /* RKO (04/12/26 10:02) — T9.13a (B): fuera de toda medida */
    }
    { /* el traductor (solo análisis: sin sumidero útil) con el estado inicial y las TLUT de la TMEM grabada, como el censo */
        uint32_t ne = dff_estado_fifo(&w->d, DFF_ESTADO_TLUT, NULL, 0);
        uint8_t* est = malloc(ne ? ne : 1);
        if (!est) { ctx->pant("pase G: sin memoria\n"); goto fin; }
        dff_estado_fifo(&w->d, DFF_ESTADO_TLUT, est, ne);
        gxtrad_iniciar(&w->tr, nada, NULL);
        w->tr.es.dec.mem = w->rp.mem;
        gxtrad_analizar(&w->tr, est, ne, &w->rp.mem);
        estado_gx_tomar(&w->tr.es, &w->e_ini);
        free(est);
    }
    t0 = plat_us();
    if (bg_correr(w, &mbs, donde, sizeof donde) != 0 || w->err) {
        ctx->pant("pase G: %s\n", w->msg);
        fprintf(stderr, "pase G: %s\n", w->msg);
        goto fin;
    }
    ctx->pant("  %u frames medidos en %.1f s (%s)\n", w->nfilas, (double)(plat_us() - t0) / 1e6, donde);
    /* la tabla */
    {
        FILE* f;
        snprintf(ruta, sizeof ruta, "%s.gx.tsv", ctx->base);
        remove(ruta); /* Vita3K no trunca con «w» */
        if ((f = fopen(ruta, "w")) != NULL) {
            fprintf(f, "# RKO — scon4-banco pase G (T9.2): %s; µs por frame (us_h gxdec con hash, us_sh sin hash, us_est gxtrad_analizar+estado_gx, "
                       "us_vis gxdec+visitante del censo, us_cache caché de DL: sin hash y sin las DL ya vistas); bytes de la FIFO, de las DL y de la reducida\n",
                    ctx->nombre);
            /* RKO (27/11/26 23:15) — T9.9a (A): + us_paq, paq_lotes y paq_aciertos al final */
            fprintf(f, "vuelta\tframe\tdibujos\tvertices\tvbytesKB\tdib_env\tvtx_env\ttev_fr\ttex_fr\tcopias\tlotes\tpeq4\tb_fifo\tb_dl\tn_dl\tdl_nuevas\tb_red\t"
                       "us_h\tus_sh\tus_est\tus_vis\tus_cache\tus_paq\tpaq_lotes\tpaq_aciertos\tus_tex\ttex_conv\ttex_kb\n"); /* RKO (28/11/26 02:22) — T9.9b (A): + us_tex, tex_conv, tex_kb */
            for (uint32_t i = 0; i < w->nfilas; i++) {
                const Fila* x = &w->filas[i];
                fprintf(f, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n", x->vuelta, x->frame, x->dib,
                        x->vtx, x->vbytes >> 10, x->dib_env, x->vtx_env, x->tev, x->tex, x->copias, x->lotes, x->peq, x->b_fifo, x->b_dl, x->n_dl,
                        x->dl_nuevas, x->b_red, x->us_h, x->us_sh, x->us_est, x->us_vis, x->us_cache, x->us_paq, x->paq_lotes, x->paq_aciertos,
                        x->us_tex, x->tex_conv, x->tex_kb);
            }
            fclose(f);
        }
    }
    /* el resumen */
    {
        static const struct { const char* n; size_t off; } M[] = {
            {"us_h     gxdec con hash", offsetof(Fila, us_h)},           {"us_sh    gxdec sin hash", offsetof(Fila, us_sh)},
            {"us_est   gxtrad_analizar + estado_gx", offsetof(Fila, us_est)}, {"us_vis   gxdec + visitante del censo", offsetof(Fila, us_vis)},
            {"us_cache caché de DL (cota)", offsetof(Fila, us_cache)},
            {"us_paq   gxpaq_frame (T9.9a)", offsetof(Fila, us_paq)}, /* RKO (27/11/26 23:15) — T9.9a (A) */
            {"us_tex   gxtex en los dibujos (T9.9b)", offsetof(Fila, us_tex)}}; /* RKO (28/11/26 02:22) — T9.9b (A) */
        uint32_t vmin = w->vueltas >= 2 ? 2 : 1, n = 0;
        uint32_t* tmp = malloc(sizeof(uint32_t) * (w->nfilas ? w->nfilas : 1));
        double sd = 0, sv = 0, sb = 0, sdl = 0, sndl = 0, sred = 0, sl = 0, sp = 0, sc = 0, ste = 0, stx = 0;
        char txt[6144]; /* RKO (04/12/26 14:00) — T9.13b-1 (B): 4096 → 6144 (+ las líneas de la cola) */
        size_t k = 0;
        FILE* f;
        if (!tmp) goto fin;
        for (uint32_t i = 0; i < w->nfilas; i++) {
            const Fila* x = &w->filas[i];
            if (x->vuelta != 1) continue;
            sd += x->dib, sv += x->vtx, sb += x->b_fifo, sdl += x->b_dl, sndl += x->n_dl, sred += x->b_red, sl += x->lotes, sp += x->peq,
                sc += x->copias, ste += x->tev, stx += x->tex, n++;
        }
        if (!n) n = 1;
        k += (size_t)snprintf(txt + k, sizeof txt - k,
                              "%s: %u frames × %u vueltas (estadísticas de las vueltas %u..%u; %s)\n"
                              "por frame (vuelta 1): %.0f dibujos, %.0f vértices, %.0f lotes por estado, %.0f de <=4 vértices, %.1f TEV, %.1f texturas, "
                              "%.2f copias del EFB\n"
                              "FIFO %.0f KB/frame; %.1f CALL_DL/frame con %.0f KB de DL (%.0f %% de lo recorrido); FIFO sin las DL ya vistas %.0f KB\n",
                              ctx->nombre, w->nfr, w->vueltas, vmin, w->vueltas, donde, sd / n, sv / n, sl / n, sp / n, ste / n, stx / n, sc / n,
                              sb / n / 1e3, sndl / n, sdl / n / 1e3, sb + sdl > 0 ? 100.0 * sdl / (sb + sdl) : 0.0, sred / n / 1e3);
        k += (size_t)snprintf(txt + k, sizeof txt - k, "caché de DL: %u DL distintas; %llu aciertos, %llu con el contenido cambiado; %llu órdenes de estado "
                                                       "(BP/CP/XF) dentro de las DL en la vuelta 1\n",
                              dlc_n, (unsigned long long)w->dl_vistas, (unsigned long long)w->dl_cambiadas, (unsigned long long)w->estado_en_dl);
        k += (size_t)snprintf(txt + k, sizeof txt - k, "ms por frame                              p50     p95     p99     máx   media\n");
        for (unsigned m = 0; m < sizeof M / sizeof M[0]; m++) {
            double e[5];
            bg_estad(w, M[m].off, vmin, tmp, e);
            k += (size_t)snprintf(txt + k, sizeof txt - k, "  %-38s %7.3f %7.3f %7.3f %7.3f %7.3f\n", M[m].n, e[0], e[1], e[2], e[3], e[4]);
        }
        { /* RKO (04/12/26 09:38) — T9.13a (A): las opciones de us_paq y su desglose (ms; «KB» = KiB por frame); líneas propias */
            static const struct { const char* n; size_t off; double div; } P[] = {
                {"paq_val  validar la caché de DL", offsetof(Fila, paq_val), 1e3}, {"paq_rep  repetir los aciertos", offsetof(Fila, paq_rep), 1e3},
                {"paq_fre  dibujos frescos", offsetof(Fila, paq_fre), 1e3},        {"paq_lote abrir lotes (anidado)", offsetof(Fila, paq_lote), 1e3},
                {"paq_hv   KB comparados (validar)", offsetof(Fila, paq_hv), 1024.0}, {"paq_cop  KB de la caché (a copiar)", offsetof(Fila, paq_copia), 1024.0},
                /* RKO (04/12/26 10:19) — T9.13a (A): de los de paq_cop, los que ya estaban en su sitio (no se copian) y los tramos (cuenta) */
                {"paq_ya   KB vtx+mtx+idx ya en su sitio", offsetof(Fila, paq_ya), 1024.0}, {"paq_tra  tramos en bloque", offsetof(Fila, paq_tramos), 1.0}};
            k += (size_t)snprintf(txt + k, sizeof txt - k, "us_paq con%s hash de gxdec, fases %s, ablar=%u\n", w->paq_sinhash ? " SIN" : "",
                                  w->paq_fases ? "sí" : "no", (unsigned)w->paq_abl);
            for (unsigned m = 0; m < sizeof P / sizeof P[0]; m++) {
                double e[5];
                if (!w->paq_fases && m < 4) continue;
                bg_estad(w, P[m].off, vmin, tmp, e);
                for (unsigned j = 0; j < 5; j++) e[j] = e[j] * 1e3 / P[m].div; /* bg_estad divide entre 1e3 */
                k += (size_t)snprintf(txt + k, sizeof txt - k, "  %-38s %7.3f %7.3f %7.3f %7.3f %7.3f\n", P[m].n, e[0], e[1], e[2], e[3], e[4]);
            }
        }
        if (w->nfilas)
            k += (size_t)snprintf(txt + k, sizeof txt - k, "fría (vuelta 1, frame 0): us_h %.3f ms, us_cache %.3f ms, us_paq %.3f ms (caché de DL vacía)\n",
                                  w->filas[0].us_h / 1e3, w->filas[0].us_cache / 1e3, w->filas[0].us_paq / 1e3);
        if (k < sizeof txt) k += bg_tex_resumen(w, vmin, tmp, txt + k, sizeof txt - k); /* RKO (04/12/26 09:37) — T9.13a (B) */
        if (w->cola && k < sizeof txt) k += bg_cola_resumen(w, vmin, tmp, txt + k, sizeof txt - k); /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
        if (w->carga) k += (size_t)snprintf(txt + k, sizeof txt - k, "carga: %.0f MB/s de memcpy en el otro núcleo\n", mbs);
        if (w->errores_gxdec) k += (size_t)snprintf(txt + k, sizeof txt - k, "AVISO: %llu frames con error de gxdec (el último %d)\n",
                                                    (unsigned long long)w->errores_gxdec, (int)w->ult_rc);
        free(tmp);
        ctx->pant("%s", txt);
        fputs(txt, stderr);
        snprintf(ruta, sizeof ruta, "%s.gx.txt", ctx->base);
        remove(ruta);
        if ((f = fopen(ruta, "w")) != NULL) {
            fprintf(f, "# RKO — scon4-banco pase G (T9.2), arg «%s»\n%s", ctx->arg ? ctx->arg : "", txt);
            fclose(f);
        }
        rc = w->errores_gxdec ? 1 : 0;
        if (w->tex_auto_mal) rc = 1; /* RKO (04/12/26 10:02) — T9.13a (B): la autoprueba de gxtex */
    }
fin:
    if (w->paq_listo) gxpaq_cerrar(&w->paq), gxestado_cerrar(&w->es_paq); /* RKO (27/11/26 23:15) — T9.9a (A) */
    if (w->tex_listo) gxtex_cache_cerrar(&w->texc), gxestado_cerrar(&w->es_tex); /* RKO (28/11/26 02:22) — T9.9b (A) */
    gxtrad_cerrar(&w->tr);
    dff_repro_cerrar(&w->rp);
    dff_cerrar(&w->d);
    free(w->red), free(w->filas), free(w->c.dl), free(dlc), dlc = NULL;
    free(w->juego_buf), w->juego_buf = NULL; /* RKO (04/12/26 14:00) — T9.13b-1 (B) */
    free(w->c.tev_tot.e), free(w->c.tev_fr.e), free(w->c.pip_tot.e), free(w->c.vfmt_tot.e), free(w->c.tex_tot.e), free(w->c.tex_fr.e);
    return rc;
}
