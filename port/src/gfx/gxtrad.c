/* RKO (23/10/26 17:15) — T7.5: gxtrad, el traductor de la FIFO de hardware al dialecto de aurora (contrato en gxtrad.h;
 * docs/f7/imagen.md §1.3 y §3.4). C99 puro: sin x86 ni intrínsecos, BE escrito a mano con desplazamientos.
 *
 * Cada formato de orden de aurora está comprobado en su fuente (8e356df), no supuesto:
 *  - lib/gx/command_processor.cpp process(): el opcode se mira con & 0xF8 (GX_OPCODE_MASK), así que 0x44 (métricas) cae en
 *    CALL_DL y aurora se saltaría 8 bytes: no sale. Un CALL_DL dentro de la FIFO de aurora se ignora: va en línea.
 *    XF: cuenta = ((cabecera >> 16) & 0xFFFF) + 1 (el hardware y gxdec usan 4 bits): la cabecera sale con los 4 bits.
 *    LOAD_INDX: u16 índice, u16 (n−1) << 12 | dir, del array GX_POS_MTX_ARRAY + k con su data/size/stride (assert si no cabe).
 *    Dibujo 0x80-0xBF: prim = op & 0xF8; 0x88 (QUADS2) no es un GXPrimitive de aurora (prepare_idx_buffer: FATAL «unsupported
 *    primitive type») → sale como 0x80. TRIFAN/TRISTRIP con n < 3 reservan ((n − 3) · 3 + 3) · 2 bytes en u32 (con n < 3 da la
 *    vuelta) → no salen; QUADS con n no múltiplo de 4 indexa vértices que no existen → se recorta, como el hardware, que no
 *    dibuja un primitivo incompleto.
 *    handle_aurora: u16 subcódigo; LOAD_ARRAYBASE|i (i = 0-15 → atributo GX_VA_POS + i): u64, u32, u8 (le == 1);
 *    LOAD_TEXOBJ: u8 mapa, u64, u32 ancho, u32 alto, u32 formato, u32 tlut, u8 mipmap (≠ 0), u32 id, u32 versión;
 *    LOAD_TLUT: u8 ranura (< 20), u64, u32 formato, u16 entradas, u32 id, u32 versión; LOAD_COPY_SRC: 4 × s32;
 *    LOAD_COPY_DST: u32, u32, u32 formato, u8 mipmap; LOAD_COPY_DEST: u64.
 *  - lib/gx/regs.cpp: handle_bp aplica la máscara 0xFE a la escritura siguiente pero no a otra 0xFE (Dolphin y gxdec sí);
 *    CP 0xA0-0xAF da «CP_REG_ARRAYBASE_ID is not supported»; VAT_A pone NBT3 con el bit 31 aunque falte el 9 (gxdec: NBT3 solo
 *    con NBT); comp_type_size es FATAL con formatos de componente 5-7 y de color 6-7; copy_xf_data solo admite matrices enteras
 *    (posición y PT: 12 palabras alineadas; textura: 8 o 12; normal: 9) y luces sin cruzar de una a otra, y handle_xf solo el
 *    viewport (0x101A, 6) y la proyección (0x1020, 7) enteros; bp_efb_copy: el bit 14 es «display copy is not implemented»;
 *    bp_tlut_load: 0x65 = ranura (10 bits) | (entradas − 1) << 10 (el dialecto de aurora, GXLoadTlut de GXTexture.cpp).
 *  - lib/gfx/texture.hpp GXTexObj_: niveles = mipmap ? (u32)(max_lod de mode1 / 16) + 1 : 1; lib/gx/texture.cpp
 *    texture_source_size: teselas de 8×8 (I4, C4, CMPR), 8×4 (I8, IA4, C8) y 4×4 (IA8, RGB565, RGB5A3, C14X2: 32 bytes;
 *    RGBA8: 64) por nivel, con ancho y alto >> nivel (mínimo 1). Con eso se comprueba la vista y se hace el hash.
 *  - Copias (libs/dolphin/src/gx/GXFrameBuf.c del SDK casado, al revés): BP 0x49 = izq | arriba << 10; 0x4A = (ancho − 1) |
 *    (alto − 1) << 10; 0x4B = física >> 5; 0x52: bit 3 y bits 4-6 = formato de PE, bit 9 = mipmap (caja 2×2), bit 11 = borrar,
 *    bit 14 = pantalla, bits 15-16 = 3 en los formatos de intensidad (I4, I8, IA4, IA8, YUVA8); copia de Z si PE (BP 0x43) está
 *    en Z24. aurora (GXFrameBuffer.cpp) recibe el GXTexFmt de GXSetTexCopyDst y el ancho y alto de destino.
 * RKO (27/11/26 16:50) — T9.8 (A): lo que no es de aurora (el hash y la tabla de ids, los tamaños de textura y de array, el mapa de TLUT, la
 * descripción de las copias, las perspectivas, la clase de cada dibujo del 16:9 y sus valores, las uv de la copia de pantalla, el
 * análisis sin dibujar) se fue a gxestado.c tal cual, con sus comentarios. Aquí queda el emisor: el visitante de gxestado_frame
 * recibe cada orden ya aplicada al estado (GxEstOrden) y saca sus bytes en el dialecto de aurora, en el mismo orden de siempre.
 * RKO (27/11/26 19:03) — T9.8 (A2): por pasos (gxestado_frame_empezar, gxestado_orden en traducir(), gxestado_frame_acabar), no con gxestado_frame:
 * el mismo estado y los mismos bytes, sin la segunda llamada indirecta por orden (el coste vuelve a ser el de antes del corte). */
#include "gxtrad.h"

#include <stdlib.h>
#include <string.h>

/* RKO (23/10/26 17:50) — T7.5 (R2): + mode0 y mode1 en la clave de las texturas (ver emitir_texobj). La clave (gxestado_id): clase (1 textura,
 * 2 TLUT), física, formato, ancho / entradas, alto, tlut | niveles << 8, mode0, mode1 (las TLUT, 0 y 0) */
#define NCLAVE GXESTADO_NCLAVE

static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* ---- salida con búfer ---- */
static void vaciar(GxTrad* t) {
    if (t->n_buf != 0 && t->sumidero != NULL) t->sumidero(t->ud, t->buf, t->n_buf);
    t->n_buf = 0;
}

/* RKO (27/11/26 19:03) — T9.8 (A2): sal() en dos: lo que cabe en el búfer, en línea (sal, s8-s64, aurora, sal_bp y sal_cp, static inline: con el
 * emisor como visitante de gxdec, GCC dejaba de integrarlos); el resto (vaciar y los vértices largos), fuera (sal_lleno) */
static void sal_lleno(GxTrad* t, const void* p, uint32_t n) {
    vaciar(t);
    if (n > (uint32_t)sizeof t->buf) { /* vértices largos: directos al sumidero */
        if (t->sumidero != NULL) t->sumidero(t->ud, p, n);
        return;
    }
    memcpy(t->buf + t->n_buf, p, n);
    t->n_buf += n;
}
static inline void sal(GxTrad* t, const void* p, uint32_t n) {
    if (n > (uint32_t)sizeof t->buf - t->n_buf) {
        sal_lleno(t, p, n);
        return;
    }
    memcpy(t->buf + t->n_buf, p, n);
    t->n_buf += n;
}

static inline void s8(GxTrad* t, uint32_t v) {
    uint8_t b = (uint8_t)v;
    sal(t, &b, 1);
}
static inline void s16(GxTrad* t, uint32_t v) {
    uint8_t b[2];
    b[0] = (uint8_t)(v >> 8), b[1] = (uint8_t)v;
    sal(t, b, 2);
}
static inline void s32(GxTrad* t, uint32_t v) {
    uint8_t b[4];
    b[0] = (uint8_t)(v >> 24), b[1] = (uint8_t)(v >> 16), b[2] = (uint8_t)(v >> 8), b[3] = (uint8_t)v;
    sal(t, b, 4);
}
static inline void s64(GxTrad* t, uint64_t v) {
    s32(t, (uint32_t)(v >> 32));
    s32(t, (uint32_t)v);
}
static inline void aurora(GxTrad* t, uint32_t sub) {
    s8(t, GXTRAD_OP_AURORA);
    s16(t, sub);
}
/* RKO (23/10/26 18:47) — T7.6: BP 0x59 (desplazamiento de la caja del scissor) en el dialecto de aurora. El hardware (SDK
 * GXSetScissorBoxOffset y Dolphin) guarda h = (desp + 342) >> 1 en cada campo de 10 bits y RESTA 2·h a las coordenadas del
 * scissor (que llevan + 342); aurora (lib/gx/regs.cpp bp_scissor, y su GXSetScissorBoxOffset con kViewOffset = -342) lee cada
 * campo como un entero CON SIGNO de 9 bits y SUMA el doble. Sale -h en cada campo, para que aurora sume -2·h. Sin esto, el
 * 0x02ACAB del SDK (desp 0) movía el scissor 684 píxeles y aurora no dibujaba nada (spike dffview: pantalla negra). */
/* RKO (05/11/26 17:52) — T7.14 (B): y el BP 0x41 (cmode0) con una operación lógica que aurora no tiene. aurora (lib/gx/gx.cpp,
 * to_blend_state) solo hace CLEAR, COPY y NOOP con GX_BM_LOGIC; con cualquier otra, FATAL y aborta (el combate de demostración de
 * G4NJDA usa la 11, REVOR, hacia la copia 1044: el juego en directo se caía). WebGPU no tiene operaciones lógicas, así que se
 * aproximan con mezcla (gxestado_logicop_aprox): mezcla activa (bit 0), lógica apagada (bit 1), resta (bit 11) y factores (bits
 * 8-10 origen, 5-7 destino; mismos códigos GX_BL_* que el hardware); si la tabla dice mezcla 0, COPY. Solo cambia lo que sale hacia
 * aurora: el registro de gxdec y la FIFO del juego no se tocan. Con la resta, aurora usa siempre One/One (GX_BM_SUBTRACT).
 * RKO (02/12/26 22:35) — T9.10c (A): la tabla de T7.14 (la de Dolphin, GPL) se ha REESCRITO desde la semántica de GX (decisión del usuario,
 * opción b; el porqué de cada fila en gxestado.c). En el corpus ningún dibujo usa operaciones lógicas (el flujo sigue igual); la 11 de la
 * demo de G4NJDA sale ahora como COPY en vez de mezcla ONE/INVDSTALPHA: la misma imagen con el EFB RGB8, otros bytes. */
/* RKO (27/11/26 16:50) — T9.8 (A): la tabla de la aproximación (mezcla, resta, factor de origen, factor de destino) es de gxestado
 * (gxestado_logicop_aprox: vale para cualquier backend sin operaciones lógicas); qué operaciones tiene aurora, de aquí. */
static uint32_t cmode0_aurora(uint32_t v) {
    uint32_t op = (v >> 12) & 0xFu;
    const uint8_t* a;

    if ((v & 1u) || !(v & 2u) || (v & (1u << 11))) return v; /* mezcla o resta (ganan a la lógica, como en aurora) o sin lógica */
    if (op == 0 || op == 3 || op == 5) return v;              /* CLEAR, COPY y NOOP: aurora los tiene */
    a = gxestado_logicop_aprox(op);
    if (!a[0]) return (v & ~0xF002u) | (1u << 1) | (3u << 12); /* COPY */
    return (v & ~((1u << 1) | (1u << 11) | (7u << 8) | (7u << 5))) | 1u | ((uint32_t)a[1] << 11) | ((uint32_t)a[2] << 8) |
           ((uint32_t)a[3] << 5);
}
static uint32_t bp_aurora(uint32_t reg, uint32_t v) {
    if (reg == 0x59) {
        uint32_t hx = v & 0x3FFu, hy = (v >> 10) & 0x3FFu;
        return (v & ~0xFFFFFu) | ((0u - hx) & 0x3FFu) | (((0u - hy) & 0x3FFu) << 10);
    }
    if (reg == 0x41) return cmode0_aurora(v); /* T7.14 (B) */
    return v;
}
static inline void sal_bp(GxTrad* t, uint32_t reg, uint32_t v) {
    s8(t, 0x61);
    s32(t, (reg << 24) | (bp_aurora(reg, v) & 0xFFFFFFu));
}
static inline void sal_cp(GxTrad* t, uint32_t reg, uint32_t v) {
    s8(t, 0x08);
    s8(t, reg);
    s32(t, v);
}
static uint64_t puntero(const uint8_t* p) { return (uint64_t)(uintptr_t)p; }

/* ---- hash del contenido (versión) y tabla de ids: en gxestado (gxestado_hash, gxestado_id, gxestado_version) ---- */
uint32_t gxtrad_hash(const uint8_t* p, uint32_t n) { return gxestado_hash(p, n); }

/* ---- arrays ---- */
/* LOAD_ARRAYBASE|a con la base física de CP 0xA0+a y al menos «necesita» bytes (recortado a la vista); solo crece en el frame */
/* RKO (05/11/26 19:00) — T7.14 (B): el tamaño que sale se redondea a la potencia de 2 siguiente (mínimo 64 bytes; sin pasar del
 * final de la vista). aurora 8e356df vuelve a copiar el array ENTERO a su búfer de «storage» del frame cada vez que cambian su
 * dirección o su tamaño (command_processor.cpp, LOAD_ARRAYBASE → cachedRange = {}; push_gx_draw → push_storage), y ese búfer es
 * de tamaño fijo (8 MiB, resources.hpp): si no cabe, ByteBuffer::resize hace abort() sin mensaje. El juego dibuja mallas en
 * cientos de tiras seguidas con índices crecientes sobre el mismo array, y con el tamaño exacto (índice máximo + 1) cada tira lo
 * hacía crecer un poco: combate a 4 de SCON4 (sg4_modo_4p_2cpu, copia 3040), 3691 LOAD_ARRAYBASE y 33 MB copiados de 4 arrays
 * que suman 41 KB; sg4_modo_1p_score (copia 21436), 14,9 MB. Con potencias de 2, un array cambia de tamaño como mucho log2 veces
 * por frame y se copia menos del doble de lo que el frame usa de él. Leer de más no cambia nada: es RAM de consola dentro de la
 * vista (aurora solo la copia) y el sombreador solo lee los índices del dibujo. */
static uint64_t redondear_array(uint64_t n) {
    uint64_t p = 64;
    while (p < n) p <<= 1;
    return p;
}
/* RKO (27/11/26 16:50) — T9.8 (A): «necesita» lo calcula gxestado (GxEstOrden.array_nec e indx_nec: el elemento como en directo, NBT3 con los 9
 * componentes de NBT; tam_elem pasó allí) */
static void asegurar_array(GxTrad* t, const GxRegFile* r, unsigned a, uint64_t necesita) {
    const GxMemView* m = &t->es.dec.mem;
    uint32_t base = r->cp[0xA0 + a] & 0x3FFFFFFFu, paso = r->cp[0xB0 + a] & 0xFFu, tam;
    if (m->base == NULL || base > m->size) return; /* gxdec ya ha comprobado lo que se lee: no pasa */
    /* RKO (27/11/26 19:03) — T9.8 (A2): ya emitido en el frame con al menos «necesita»: lo de abajo no saldría (el tam emitido es una potencia de
     * 2 ≥ necesita, o el final de la vista, o el exacto: el redondeado de ahora no lo pasa), sin redondear */
    if (t->arr[a].frame == t->es.frame && t->arr[a].base == base && t->arr[a].paso == paso && t->arr[a].tam >= necesita) return;
    if (!t->arrays_exactos) necesita = redondear_array(necesita); /* T7.14 (B) */
    if (necesita > (uint64_t)(m->size - base)) necesita = m->size - base;
    tam = (uint32_t)necesita;
    if (t->arr[a].frame == t->es.frame && t->arr[a].base == base && t->arr[a].paso == paso) {
        if (t->arr[a].tam >= tam) return;
    }
    t->arr[a].frame = t->es.frame;
    t->arr[a].base = base;
    t->arr[a].paso = paso;
    t->arr[a].tam = tam;
    aurora(t, GXTRAD_LOAD_ARRAYBASE | a);
    s64(t, puntero(m->base + base));
    s32(t, tam);
    s8(t, 0); /* le = 0: los arrays de consola son BE */
    t->st.arrays++;
    t->st.bytes_arrays += tam; /* T7.14 (B) */
}

/* ---- TLUT y texturas ---- */
int gxtrad_ranura_tlut(uint32_t tmem) { return gxestado_ranura_tlut(tmem); }

static void emitir_tlut(GxTrad* t, unsigned s) {
    uint32_t fis = t->es.tlut[s].dir, n = t->es.tlut[s].entradas, fmt = t->es.tlut[s].fmt, id = 0, ver = 0;
    const uint8_t* p = n != 0 ? gxdec_host(&t->es.dec.mem, fis, 2u * n) : NULL;
    if (p != NULL) {
        uint32_t clave[NCLAVE] = {0};
        GxEstId* e;
        clave[0] = 2, clave[1] = fis, clave[2] = fmt, clave[3] = n;
        e = gxestado_id(&t->es, clave);
        if (e != NULL) id = e->id, ver = gxestado_version(&t->es, e, p, 2u * n);
    }
    aurora(t, GXTRAD_LOAD_TLUT);
    s8(t, s);
    s64(t, puntero(p)); /* NULL: aurora no resuelve la paleta (tlut.data == nullptr) */
    s32(t, fmt);
    s16(t, n);
    s32(t, id);
    s32(t, ver);
    t->st.tlut++;
}

/* RKO (27/11/26 16:50) — T9.8 (A): los bytes de una textura como texture_source_size de aurora son las teselas del hardware: gxestado_tam_textura
 * (0 = formato que aurora no sabe leer); el primer BP de cada mapa, gxestado_bp_mapa */
/* RKO (28/11/26 02:10) — T9.9b (A): lo que es del hardware (filtro con mips, max_lod recortado al nivel de 1×1, niveles, los bytes en la vista y
 * «los mips no caben») sale de gxestado_tex_desc; aquí queda lo que es de aurora/WebGPU: el BP de mode1 corregido con min_lod ≤ max_lod y
 * lo que se emite. Los bytes que salen, los mismos (red de flujo de T9.8). */
static void emitir_texobj(GxTrad* t, const GxRegFile* r, unsigned m) {
    GxEstTex d;
    uint32_t b, mode0, mode1, w, h, fmt, fis, mip, niveles, ranura = 0, id = 0, ver = 0;
    uint64_t tam;
    const uint8_t* p;

    gxestado_tex_desc(&t->es, r, m, &d);
    b = d.bp, mode0 = d.mode0, mode1 = d.mode1, w = d.ancho, h = d.alto, fmt = d.fmt, fis = d.fis;
    /* RKO (23/10/26 17:50) — T7.5 (R2): mode1 que WebGPU acepta. aurora saca de mode1 los niveles (max_lod + 1) y los límites
     * del muestreador (lodMinClamp = min_lod, lodMaxClamp = max_lod), y WebGPU rechaza más niveles que 1 + log2(máx(ancho,
     * alto)) y lodMinClamp > lodMaxClamp: un error de WebGPU es FATAL en aurora (webgpu/gpu.cpp). El hardware no tiene
     * niveles más allá del de 1×1, así que max_lod se recorta a ese nivel (gxestado_tex_desc) y min_lod a max_lod (esto, solo
     * por WebGPU); el BP corregido sale justo antes de LOAD_TEXOBJ (el registro de gxdec no cambia; si el juego reescribe
     * mode1, se corrige otra vez aquí). */
    if (d.filtro_mip) {
        uint32_t mx = d.max_lod, mn = mode1 & 0xFFu, m1;
        if (mn > mx) mn = mx;
        m1 = (mode1 & 0xFF0000u) | (mx << 8) | mn;
        if (m1 != mode1) {
            sal_bp(t, b + 4, m1);
            t->st.lod_corregidos++;
            mode1 = m1;
        }
    }
    mip = d.mip, niveles = d.niveles, tam = d.tam, p = d.p;
    if (d.fuera) t->st.tex_fuera++;
    { /* C4, C8, C14X2: la TLUT de BP 0x98.. (gxestado_tex_tlut: la ranura y su formato, el de la textura) */
        int reemitir, rs = gxestado_tex_tlut(&t->es, r, m, &reemitir);
        if (rs >= 0) ranura = (uint32_t)rs;
        /* el formato de la paleta va en la textura (hardware) y en la carga (aurora): se reemite con el bueno */
        if (reemitir) emitir_tlut(t, (unsigned)rs);
    }
    if (p != NULL) {
        uint32_t clave[NCLAVE];
        GxEstId* e;
        clave[0] = 1, clave[1] = fis, clave[2] = fmt, clave[3] = w, clave[4] = h, clave[5] = ranura | (niveles << 8);
        /* RKO (23/10/26 17:50) — T7.5 (R2): el muestreador va en la id. aurora no vuelve a enlazar una textura con la misma
         * id y versión (lib/gx/texture.cpp resolve_sampled_textures) y el muestreador (wrap, filtros, LOD) sale del GXTexObj_
         * guardado al enlazar (lib/gfx/texture.cpp TextureBind::get_descriptor): con la id de antes, la misma imagen con
         * otro mode0/mode1 (otro material de HSD) se dibujaría con el muestreador del primero. */
        clave[6] = mode0, clave[7] = mode1;
        e = gxestado_id(&t->es, clave);
        if (e != NULL) id = e->id, ver = gxestado_version(&t->es, e, p, (uint32_t)tam);
    }
    aurora(t, GXTRAD_LOAD_TEXOBJ);
    s8(t, m);
    s64(t, puntero(p)); /* NULL: aurora no la muestrea (has_data) */
    s32(t, w);
    s32(t, h);
    s32(t, fmt);
    s32(t, ranura);
    s8(t, mip);
    s32(t, id);
    s32(t, ver);
    t->st.texobj++;
}

static void emitir_texturas(GxTrad* t, const GxRegFile* r) {
    unsigned m, pend = gxestado_tex_pendientes(&t->es);
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) emitir_texobj(t, r, m);
}

/* ---- XF ---- */
/* 1 si aurora hace con esta escritura lo mismo que el hardware (copy_xf_data / handle_xf) */
static int xf_admite(uint32_t dir, uint32_t n) {
    uint32_t fin = dir + n;
    if (fin <= 0x78u) return dir % 12u == 0 && n == 12;
    if (dir >= 0x78u && fin <= 0xF0u) return (dir - 0x78u) % 12u == 0 && (n == 8 || n == 12);
    if (dir >= 0xF0u && fin <= 0x400u) return 1; /* identidad (aurora la sintetiza) y huecos: no cambia nada */
    if (dir >= 0x400u && fin <= 0x45Au) return (dir - 0x400u) % 9u == 0 && n == 9;
    if (dir >= 0x45Au && fin <= 0x500u) return 1;
    if (dir >= 0x500u && fin <= 0x5F0u) return (dir - 0x500u) % 12u == 0 && n == 12;
    if (dir >= 0x5F0u && fin <= 0x600u) return 1;
    if (dir >= 0x600u && fin <= 0x680u) return (dir - 0x600u) % 16u + n <= 16u;
    if (dir >= 0x680u && fin <= 0x1000u) return 1;
    if (dir >= 0x1000u) {
        /* viewport 0x101A-0x101F y proyección 0x1020-0x1026: o enteros o nada */
        if (dir < 0x1020u && fin > 0x101Au && (dir > 0x101Au || fin < 0x1020u)) return 0;
        if (dir < 0x1027u && fin > 0x1020u && (dir > 0x1020u || fin < 0x1027u)) return 0;
        return 1;
    }
    return 0; /* cruza de una zona a otra */
}

/* RKO (27/11/26 16:50) — T9.8 (A): la palabra de XF del registro, gxestado_xf_palabra */

/* RKO (24/10/26 19:50) — T7.10 (B): el origen del viewport (XF 0x101D x, 0x101E y) en el dialecto de aurora. El hardware le suma 342
 * (SDK casado, libs/dolphin/src/gx/GXTransform.c __GXSetViewport: ox = 342 + left + wd/2, oy = 342 + top + ht/2; Dolphin igual)
 * y aurora, fijada en 8e356df, le resta 340 al leerlo (lib/gx/regs.cpp xf_load_viewport: left = ox − 340 − width/2, top =
 * oy − 340 − height/2; su GXSetViewport, lib/dolphin/gx/GXTransform.cpp, suma 340 y le cuadra a ella sola). Sin esto todo salía
 * 2 píxeles a la derecha y abajo (dffview frente al FIFO Player de Dolphin: el mejor desplazamiento era +2,+2 en los 8 frames
 * medidos) y la pasada de sombra del combate (quad de 256×256 con scissor (0,0)-(255,255) y copia a textura) dejaba sin
 * rellenar las 2 primeras filas y columnas: el suelo muestreaba ese borde negro con CLAMP (la «cuña negra» de imagen.md §11).
 * Sale el valor menos 2,0 en f32 (exacto: el origen es 342 + enteros o medios); los demás registros, tal cual. El scissor
 * (BP 0x20/0x21, + 342) y el BP 0x59 sí van con 342 en aurora (bp_scissor y bp_aurora más arriba). */
#define GXTRAD_VP_DESFASE 2.0f
static uint32_t xf_aurora(uint32_t a, uint32_t w) {
    float f;
    if (a != 0x101Du && a != 0x101Eu) return w;
    memcpy(&f, &w, 4);
    f -= GXTRAD_VP_DESFASE;
    memcpy(&w, &f, 4);
    return w;
}
/* 1 si [dir, dir + n) incluye el origen del viewport */
static int xf_toca_origen(uint32_t dir, uint32_t n) { return dir <= 0x101Eu && dir + n > 0x101Du; }

static void sal_xf_reg(GxTrad* t, const GxRegFile* r, uint32_t dir, uint32_t n) {
    uint32_t i;
    s8(t, 0x10);
    s32(t, ((n - 1u) << 16) | dir);
    for (i = 0; i < n; i++) s32(t, xf_aurora(dir + i, gxestado_xf_palabra(r, dir + i)));
}

static uint32_t minu(uint32_t a, uint32_t b) { return a < b ? a : b; }

/* reemite [dir, dir + n) (ya aplicado al registro) en bloques que aurora admite, con los valores del registro */
static void xf_trocear(GxTrad* t, const GxRegFile* r, uint32_t dir, uint32_t n) {
    uint32_t a = dir, fin = dir + n, b, e;
    while (a < fin) {
        if (a < 0xF0u) { /* matrices de posición y de textura: bloques de 12 */
            b = a - a % 12u;
            sal_xf_reg(t, r, b, 12);
            a = b + 12u;
        } else if (a < 0x100u) {
            e = minu(fin, 0x100u);
            sal_xf_reg(t, r, a, e - a);
            a = e;
        } else if (a < 0x400u) {
            a = minu(fin, 0x400u);
        } else if (a < 0x45Au) { /* normales: bloques de 9 */
            b = 0x400u + (a - 0x400u) / 9u * 9u;
            sal_xf_reg(t, r, b, 9);
            a = b + 9u;
        } else if (a < 0x500u) {
            a = minu(fin, 0x500u);
        } else if (a < 0x5F0u) { /* matrices PT: bloques de 12 */
            b = 0x500u + (a - 0x500u) / 12u * 12u;
            sal_xf_reg(t, r, b, 12);
            a = b + 12u;
        } else if (a < 0x600u) {
            e = minu(fin, 0x600u);
            sal_xf_reg(t, r, a, e - a);
            a = e;
        } else if (a < 0x680u) { /* luces: sin cruzar de una a otra */
            e = minu(fin, (a & ~0xFu) + 16u);
            sal_xf_reg(t, r, a, e - a);
            a = e;
        } else if (a < 0x1000u) {
            a = minu(fin, 0x1000u);
        } else if (a < 0x101Au) {
            e = minu(minu(fin, 0x101Au), a + 16u); /* XF lleva como mucho 16 palabras */
            sal_xf_reg(t, r, a, e - a);
            a = e;
        } else if (a < 0x1020u) {
            sal_xf_reg(t, r, 0x101Au, 6);
            a = 0x1020u;
        } else if (a < 0x1027u) {
            sal_xf_reg(t, r, 0x1020u, 7);
            a = 0x1027u;
        } else if (a < 0x1000u + GXDEC_XF_REG) {
            e = minu(minu(fin, 0x1000u + GXDEC_XF_REG), a + 16u);
            sal_xf_reg(t, r, a, e - a);
            a = e;
        } else {
            a = fin;
        }
    }
    t->st.xf_reescritas++;
}

/* ---- CP: formatos de VAT que aurora no admite → el de su mismo tamaño (como Dolphin) ---- */
static uint32_t fmt_comp(uint32_t v, unsigned bit) {
    return ((v >> bit) & 7u) >= 5u ? (v & ~(7u << bit)) | (4u << bit) : v; /* 5-7 → f32 (4 bytes) */
}
static uint32_t fmt_color(uint32_t v, unsigned bit) {
    return ((v >> bit) & 7u) >= 6u ? (v & ~(7u << bit)) | (5u << bit) : v; /* 6-7 → RGBA8 (4 bytes) */
}
static uint32_t cp_aurora(uint32_t reg, uint32_t v) {
    if (reg >= 0x70u && reg <= 0x77u) {
        if ((v >> 31) && !((v >> 9) & 1u)) v &= 0x7FFFFFFFu; /* NBT3 sin NBT: el hardware no lo usa */
        v = fmt_comp(v, 1), v = fmt_comp(v, 10), v = fmt_color(v, 14), v = fmt_color(v, 18), v = fmt_comp(v, 22);
    } else if (reg >= 0x80u && reg <= 0x87u) {
        v = fmt_comp(v, 1), v = fmt_comp(v, 10), v = fmt_comp(v, 19), v = fmt_comp(v, 28);
    } else if (reg >= 0x90u && reg <= 0x97u) {
        v = fmt_comp(v, 6), v = fmt_comp(v, 15), v = fmt_comp(v, 24);
    }
    return v;
}

/* RKO (06/11/26 10:57) — T7.17 (A): censo de las copias del EFB, solo si se compila con -DGXTRAD_CENSO (apagado en todos los
 * presets: no cambia nada). Con SCON4_GXTRAD_CENSO=FICHERO, al salir añade a FICHERO una tabla agregada: cada copia a textura
 * (BP 0x52 y los registros que la gobiernan: origen, tamaño, paso, destino, formato de píxel de PE, filtro vertical 0x53/0x54,
 * muestras de antialias 0x01, color y Z de borrado), cada copia de pantalla (lo mismo, con la escala vertical 0x4E en vez del
 * destino) y cada dibujo que LEE un destino de copia (desplazamiento dentro de la copia, formato, tamaño, mode0/mode1, si la
 * lee una etapa del TEV, una indirecta o la textura Z, el texgen —proyectada o no— y el IND_CMD de la etapa). Herramienta de
 * diagnóstico del censo de T7.17; el juego no se entera. */
#ifdef GXTRAD_CENSO
#include <stdio.h>
#define CENSO_K 12u
#define CENSO_N 4096u
#define CENSO_DEST 64u
typedef struct {
    uint32_t k[CENSO_K];
    uint64_t n;
    uint32_t f0, f1;
} CensoFila;
static CensoFila censo_t[CENSO_N];
static unsigned censo_n, censo_lleno;
static uint32_t censo_frames, censo_reg;
static struct {
    uint32_t dir, tam, fmt;
} censo_dest[CENSO_DEST];
static unsigned censo_nd;

static void censo_volcar(void) {
    const char* f = getenv("SCON4_GXTRAD_CENSO");
    FILE* o;
    unsigned i, j;
    if (f == NULL || (o = fopen(f, "a")) == NULL) return;
    fprintf(o, "# frames %u filas %u perdidas %u\n", censo_frames, censo_n, censo_lleno);
    for (i = 0; i < censo_n; i++) {
        fprintf(o, "%u", censo_t[i].k[0]);
        for (j = 1; j < CENSO_K; j++) fprintf(o, " %06x", censo_t[i].k[j]);
        fprintf(o, " n=%llu f=%u-%u\n", (unsigned long long)censo_t[i].n, censo_t[i].f0, censo_t[i].f1);
    }
    fclose(o);
}

static void censo_anotar(const uint32_t* k, uint32_t frame) {
    unsigned i;
    if (!censo_reg) {
        censo_reg = 1;
        atexit(censo_volcar);
    }
    for (i = 0; i < censo_n; i++)
        if (memcmp(censo_t[i].k, k, sizeof censo_t[i].k) == 0) {
            censo_t[i].n++;
            censo_t[i].f1 = frame;
            return;
        }
    if (censo_n == CENSO_N) {
        censo_lleno++;
        return;
    }
    memcpy(censo_t[censo_n].k, k, sizeof censo_t[censo_n].k);
    censo_t[censo_n].n = 1;
    censo_t[censo_n].f0 = censo_t[censo_n].f1 = frame;
    censo_n++;
}

/* copia (pantalla = 1 si es la de pantalla) */
static void censo_copia(const GxRegFile* r, uint32_t cpv, uint32_t frame, int pantalla) {
    uint32_t k[CENSO_K] = {0};
    k[0] = pantalla ? 2u : 1u;
    k[1] = cpv, k[2] = r->bp[0x49], k[3] = r->bp[0x4A], k[4] = r->bp[0x4D];
    k[5] = pantalla ? r->bp[0x4E] : (r->bp[0x4B] & 0x1FFFFFu) << 5;
    k[6] = r->bp[0x43], k[7] = r->bp[0x53], k[8] = r->bp[0x54], k[9] = r->bp[0x01];
    k[10] = (r->bp[0x4F] & 0xFFFFu) << 8 | (r->bp[0x50] & 0xFFu), k[11] = r->bp[0x51];
    censo_anotar(k, frame);
    if (!pantalla) { /* destino: tamaño en la RAM con el formato base de la copia (teselas del hardware) */
        static const uint8_t BASE[16] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x3, 0x0, 0x1, 0x1, 0x3, 0x3, 0x6, 0x6, 0x6};
        uint32_t f = (((cpv >> 3) & 1u) << 3) | ((cpv >> 4) & 7u), s1 = r->bp[0x4A];
        uint32_t w = (s1 & 0x3FFu) + 1u, h = ((s1 >> 10) & 0x3FFu) + 1u, dir = (r->bp[0x4B] & 0x1FFFFFu) << 5, i;
        if ((cpv >> 9) & 1u) w = w / 2u ? w / 2u : 1u, h = h / 2u ? h / 2u : 1u;
        for (i = 0; i < censo_nd && censo_dest[i].dir != dir; i++) {}
        if (i == censo_nd) {
            if (censo_nd < CENSO_DEST) censo_nd++;
            else i = (frame % CENSO_DEST);
        }
        censo_dest[i].dir = dir;
        censo_dest[i].fmt = f;
        censo_dest[i].tam = (uint32_t)gxestado_tam_textura(BASE[f], w, h, 1);
    }
}

/* un mapa leído por un dibujo; uso: 1 etapa del TEV, 2 etapa indirecta, 4 textura Z */
static void censo_lectura(const GxRegFile* r, unsigned m, unsigned uso, uint32_t coord, uint32_t etapa, uint32_t frame) {
    uint32_t b = m < 4 ? 0x80u + m : 0xA0u + (m - 4u), img0 = r->bp[b + 8], dir = (r->bp[b + 0x14] & 0x1FFFFFu) << 5, i;
    uint32_t w = (img0 & 0x3FFu) + 1u, h = ((img0 >> 10) & 0x3FFu) + 1u, fmt = (img0 >> 20) & 0xFu;
    uint64_t tam = gxestado_tam_textura(fmt, w, h, 1);
    for (i = 0; i < censo_nd; i++) {
        if (dir < (uint64_t)censo_dest[i].dir + censo_dest[i].tam && dir + tam > censo_dest[i].dir) {
            uint32_t k[CENSO_K] = {0};
            k[0] = 3, k[1] = censo_dest[i].dir, k[2] = dir - censo_dest[i].dir, k[3] = fmt, k[4] = img0;
            k[5] = r->bp[b], k[6] = r->bp[b + 4], k[7] = uso | m << 4 | censo_dest[i].fmt << 8;
            k[8] = coord < 8 ? r->xf_reg[0x40 + coord] : 0xFFFFFFu;
            k[9] = etapa < 16 ? r->bp[0x10 + etapa] : 0xFFFFFFu;
            k[10] = uso == 4 ? r->bp[0xF5] : r->bp[0x27];
            k[11] = r->bp[0x00];
            censo_anotar(k, frame);
        }
    }
}

static void censo_dibujo(const GxRegFile* r, uint32_t frame) {
    uint32_t g = r->bp[0x00], ntev = ((g >> 10) & 15u) + 1u, nind = (g >> 16) & 7u, i, ult = 0xFFu;
    if (censo_nd == 0) return;
    for (i = 0; i < ntev; i++) {
        uint32_t o = r->bp[0x28 + i / 2u] >> (12u * (i & 1u));
        if (o & 0x40u) censo_lectura(r, o & 7u, 1, (o >> 3) & 7u, i, frame), ult = o & 7u;
    }
    for (i = 0; i < nind && i < 4; i++) {
        uint32_t o = r->bp[0x27] >> (6u * i);
        censo_lectura(r, o & 7u, 2, (o >> 3) & 7u, 0xFFu, frame);
    }
    if (((r->bp[0xF5] >> 2) & 3u) != 0 && ult != 0xFFu) censo_lectura(r, ult, 4, 0xFFu, ntev - 1u, frame);
}
#endif

/* ---- copias ---- */
/* RKO (27/11/26 16:50) — T9.8 (A): la copia ya descrita por gxestado (GxEstCopia: el GXTexFmt de GXSetTexCopyDst, fmt_copia, pasó allí, y también la
 * anotación de los destinos de las copias de pantalla, que hace el estado antes de entregar la orden) */
static void emitir_copia(GxTrad* t, const GxEstCopia* o) {
    aurora(t, GXTRAD_LOAD_COPY_SRC);
    s32(t, o->x);
    s32(t, o->y);
    s32(t, o->ancho);
    s32(t, o->alto);
    aurora(t, GXTRAD_LOAD_COPY_DST);
    s32(t, o->dst_ancho); /* con mipmap, la caja de 2×2 deja la mitad */
    s32(t, o->dst_alto);
    s32(t, o->fmt);
    s8(t, o->mip);
    aurora(t, GXTRAD_LOAD_COPY_DEST);
    s64(t, puntero(gxdec_host(&t->es.dec.mem, o->fis, 1))); /* solo es la clave de la copia en aurora */
    t->st.copias++;
}

/* ---- RKO (13/11/26 07:36) — T7.22b (A): el 16:9 sin tocar el juego (contrato en gxtrad.h, gxtrad_ancho) ----
 * RKO (27/11/26 16:50) — T9.8 (A): la técnica, la clase de cada dibujo (ancho_clase, con las reglas v2-v5 y el marcador) y los valores de cada clase
 * están en gxestado.c («16:9»), con sus comentarios; aquí queda lo que aurora tiene ya (emit_*) y su emisión, con el desfase de aurora
 * en el origen del viewport (xf_aurora). */
#define ANCHO_DESCONOCIDA 0xFFu /* emit_*: aurora tiene algo mezclado: reemitir siempre */

/* la proyección, con P0 y P1 × k si clase = ESCENA */
static void ancho_emitir_proy(GxTrad* t, const GxRegFile* r, unsigned clase) {
    uint32_t i, w[7];
    gxestado_ancho_proy(&t->es, r, clase, w);
    s8(t, 0x10);
    s32(t, (6u << 16) | 0x1020u);
    for (i = 0; i < 7u; i++) s32(t, w[i]);
}

/* el viewport, comprimido por k alrededor de x = 320 si clase = HUD (ancho y origen x); con el desfase de aurora (xf_aurora) */
static void ancho_emitir_vp(GxTrad* t, const GxRegFile* r, unsigned clase) {
    uint32_t i, w[6];
    gxestado_ancho_vp(&t->es, r, clase, w);
    s8(t, 0x10);
    s32(t, (5u << 16) | 0x101Au);
    for (i = 0; i < 6u; i++) s32(t, xf_aurora(0x101Au + i, w[i]));
}

/* el scissor (BP 0x20 arriba | izquierda << 12; 0x21 abajo | derecha << 12; inclusivos, + 342; el BP 0x59 resta 2·hx − 342 en x):
 * con clase = HUD, izquierda y derecha comprimidas por k alrededor de x = 320 hacia fuera (floor / ceil: ningún píxel del 4:3 queda
 * fuera) */
static void ancho_emitir_sc(GxTrad* t, const GxRegFile* r, unsigned clase) {
    uint32_t a, b;
    gxestado_ancho_sc(&t->es, r, clase, &a, &b);
    sal_bp(t, 0x20, a);
    sal_bp(t, 0x21, b);
}

/* una escritura de XF en [dir, dir + n) ya ha dejado en aurora el grupo entero con los valores del juego (xf_admite o xf_trocear) */
static void ancho_xf_escrito(GxTrad* t, uint32_t dir, uint32_t n) {
    if (dir <= 0x101Fu && dir + n > 0x101Au) t->emit_vp = 0;
    if (dir <= 0x1026u && dir + n > 0x1020u) t->emit_proy = 0;
}

/* antes de un dibujo: que aurora tenga la proyección, el viewport y el scissor de su clase */
static void ancho_grupos(GxTrad* t, const GxRegFile* r, unsigned clase) {
    const uint8_t p = clase == GXTRAD_CLASE_ESCENA ? GXTRAD_CLASE_ESCENA : 0, v = clase == GXTRAD_CLASE_HUD ? GXTRAD_CLASE_HUD : 0;
    if (t->emit_proy != p) ancho_emitir_proy(t, r, p), t->emit_proy = p, t->st.ancho_reemit++;
    if (t->emit_vp != v) ancho_emitir_vp(t, r, v), t->emit_vp = v, t->st.ancho_reemit++;
    if (t->emit_sc != v) ancho_emitir_sc(t, r, v), t->emit_sc = v, t->st.ancho_reemit++;
}

void gxtrad_ancho(GxTrad* t, int activo, float k) {
    if (gxestado_ancho(&t->es, activo, k)) { /* lo emitido con otro k ya no vale */
        if (t->emit_proy) t->emit_proy = ANCHO_DESCONOCIDA;
        if (t->emit_vp) t->emit_vp = ANCHO_DESCONOCIDA;
        if (t->emit_sc) t->emit_sc = ANCHO_DESCONOCIDA;
    }
}

/* RKO (13/11/26 20:50) — T7.24a (A): el marcador (gxtrad.h). Lo emitido a aurora se rehace solo: ancho_grupos compara la clase de cada dibujo */
void gxtrad_marcador(GxTrad* t, int estirado) { gxestado_marcador(&t->es, estirado); }

/* ---- el visitante (RKO (27/11/26 16:50) — T9.8 (A): de gxestado_frame: la orden llega ya aplicada al estado, con lo que el estado sabe de ella) ---- */
static int visitar(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    GxTrad* t = (GxTrad*)ud;
    (void)es;
    switch (c->tipo) {
    case GXDEC_NOP:
    case GXDEC_INVAL_VTX:
        sal(t, c->bytes, c->len);
        break;
    case GXDEC_METRICS: /* no sale: aurora lo leería como CALL_DL */
    case GXDEC_CALL_DL: /* su contenido viene después, en línea */
    case GXDEC_FIN_DL:
        break;
    case GXDEC_CP:
        if (c->reg >= 0xA0 && c->reg <= 0xAF) break; /* la base sale como LOAD_ARRAYBASE en el dibujo */
        {
            uint32_t v = cp_aurora(c->reg, c->valor);
            if (v == c->valor)
                sal(t, c->bytes, c->len);
            else
                sal_cp(t, c->reg, v);
        }
        break;
    case GXDEC_XF:
        ancho_xf_escrito(t, c->xf_dir, c->xf_n); /* RKO (13/11/26 07:36) — T7.22b (A): solo anota (emit_*) */
        if (xf_admite(c->xf_dir, c->xf_n)) {
            if ((be32(c->bytes + 1) >> 20) == 0 && !xf_toca_origen(c->xf_dir, c->xf_n)) {
                sal(t, c->bytes, c->len);
            } else { /* bits de más en la cabecera (aurora los contaría) o el origen del viewport (xf_aurora) */
                uint32_t i;
                s8(t, 0x10);
                s32(t, ((uint32_t)(c->xf_n - 1u) << 16) | c->xf_dir);
                for (i = 0; i < c->xf_n; i++) s32(t, xf_aurora(c->xf_dir + i, be32(c->xf_datos + 4u * i)));
            }
        } else {
            xf_trocear(t, r, c->xf_dir, c->xf_n);
        }
        break;
    case GXDEC_XF_INDX:
        ancho_xf_escrito(t, c->xf_dir, c->xf_n); /* RKO (13/11/26 07:36) — T7.22b (A) */
        if (xf_admite(c->xf_dir, c->xf_n)) {
            asegurar_array(t, r, o->indx_array, o->indx_nec);
            sal(t, c->bytes, c->len);
        } else {
            xf_trocear(t, r, c->xf_dir, c->xf_n);
        }
        break;
    case GXDEC_BP: {
        uint32_t reg = c->reg;
        if (reg == 0xFE) break; /* máscara plegada: sale el valor final del registro siguiente */
        if (reg == 0x52) {
            if (o->copia.pantalla) { /* copia de pantalla: fin de frame (lo cuenta el estado: es.fin_frame) */
#ifdef GXTRAD_CENSO
                censo_copia(r, c->valor, t->es.frame, 1);
#endif
                break;
            }
#ifdef GXTRAD_CENSO
            censo_copia(r, c->valor, t->es.frame, 0);
#endif
            emitir_copia(t, &o->copia);
            sal_bp(t, reg, c->valor);
            break;
        }
        if (reg == 0x65) { /* la ranura ya cargada en el mapa de TLUT del estado (o sin ranura: contada, no sale) */
            const uint32_t n = o->tlut_entradas;
            if (o->tlut_ranura < 0) break;
            sal_bp(t, reg, (uint32_t)o->tlut_ranura | (((n ? n - 1u : 0u) & 0x3FFu) << 10));
            emitir_tlut(t, (unsigned)o->tlut_ranura);
            break;
        }
        /* RKO (13/11/26 07:36) — T7.22b (A): una parte del scissor con el valor del juego y otra quizá comprimida: reemitir en el dibujo */
        if ((reg == 0x20 || reg == 0x21 || reg == 0x59) && t->emit_sc != 0) t->emit_sc = ANCHO_DESCONOCIDA;
        sal_bp(t, reg, c->valor);
        break;
    }
    case GXDEC_DIBUJO: { /* o->ne > 0 (los dibujos sin vértices efectivos los quita el estado) */
        const uint32_t n = c->nvtx, ne = o->ne;
        unsigned i;
        for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++)
            if (o->array_nec[i] != 0) asegurar_array(t, r, o->at[i].array, o->array_nec[i]);
        emitir_texturas(t, r);
#ifdef GXTRAD_CENSO
        censo_dibujo(r, t->es.frame);
#endif
        /* RKO (13/11/26 07:36) — T7.22b (A): la proyección, el viewport y el scissor de la clase (y, al volver a 4:3, los del juego) */
        if (t->es.ancho || t->emit_proy || t->emit_vp || t->emit_sc) ancho_grupos(t, r, o->clase);
        if (ne == n && c->prim != 0x88 && o->uv_vtx == NULL) {
            sal(t, c->bytes, c->len);
        } else {
            if (ne != n) t->st.dibujos_recortados++;
            s8(t, (c->prim == 0x88 ? 0x80u : c->prim) | c->vat);
            s16(t, ne);
            sal(t, o->uv_vtx != NULL ? o->uv_vtx : c->vtx, ne * c->vsz);
        }
        break;
    }
    }
    return 0;
}

/* RKO (27/11/26 19:00) — T9.8 (A2): el visitante de gxdec: el paso de gxestado (la orden al estado) y visitar() en el mismo bucle */
static int traducir(void* ud, const GxRegFile* r, const GxCmd* c) {
    GxTrad* t = (GxTrad*)ud;
    GxEstOrden o;
    if (!gxestado_orden(&t->es, r, c, &o)) return 0;
    (void)visitar(t, &t->es, r, c, &o);
    gxestado_orden_fin(&t->es, r, c); /* las texturas que visitar() no resolvió (no pasa: emitir_texturas las resuelve todas) */
    return 0;
}

/* RKO (27/11/26 16:50) — T9.8 (A): los contadores del estado, a GxTradStats (cabecera de gxtrad.h: la forma de siempre para quien los suma) */
static void copiar_st(GxTrad* t) {
    const GxEstadoStats* e = &t->es.st;
    t->st.dibujos_quitados = e->dibujos_quitados;
    t->st.tlut_sin_ranura = e->tlut_sin_ranura;
    t->st.bytes_hash = e->bytes_hash;
    memcpy(t->st.ancho_dib, e->ancho_dib, sizeof t->st.ancho_dib);
    t->st.ancho_uv = e->ancho_uv;
    t->st.ancho_uv_no = e->ancho_uv_no;
    memcpy(t->st.ancho_uv_por, e->ancho_uv_por, sizeof t->st.ancho_uv_por);
    t->st.ancho_imagen = e->ancho_imagen;
    t->st.ancho_frames_menu = e->ancho_frames_menu;
    t->st.ancho_hud_estirado = e->ancho_hud_estirado;
    t->st.ancho_estirados = e->ancho_estirados;
}

/* ---- API ---- */
void gxtrad_iniciar(GxTrad* t, GxSumidero s, void* ud) {
    memset(t, 0, sizeof *t);
    gxestado_iniciar(&t->es); /* registro a cero y 4:3 (RKO (13/11/26 07:36) — T7.22b (A)) */
    t->sumidero = s;
    t->ud = ud;
}

int gxtrad_frame(GxTrad* t, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    int rc;
#ifdef GXTRAD_CENSO
    censo_frames++;
#endif
    memset(&t->st, 0, sizeof t->st);
    /* RKO (27/11/26 19:00) — T9.8 (A2): gxestado_frame por pasos (gxestado.h): gxdec llama a traducir(), que aplica la orden al estado y emite
     * en el mismo bucle (con gxestado_frame y visitar() como GxEstVisitante, +3,5 % de coste en combate) */
    gxestado_frame_empezar(&t->es, mem); /* frame++, hash, clase del frame del 16:9, mapas vistos a sucios */
    rc = gxdec_run(&t->es.dec, fifo, len, traducir, t);
    gxestado_frame_acabar(&t->es, rc);
    vaciar(t);
    copiar_st(t);
    return rc;
}

/* BP que disparan algo (fin de dibujo, testigos, copias, cargas de TMEM y TLUT, invalidaciones, máscara): no se reemiten */
static int bp_disparador(unsigned reg) {
    return (reg >= 0x44 && reg <= 0x48) || reg == 0x52 || (reg >= 0x60 && reg <= 0x67) || reg == 0xFE;
}

void gxtrad_restaurar(GxTrad* t, const GxRegFile* r) {
    static const uint8_t CP_REGS[] = {0x30, 0x40, 0x50, 0x60};
    unsigned i;
    uint32_t a;
    /* el registro y, para el siguiente dibujo, los mapas vistos (image3 ≠ 0) pendientes: las texturas y los arrays salen entonces */
    gxestado_restaurar_registro(&t->es, r);
    r = &t->es.dec.r; /* (r puede ser el mismo registro) */
    for (i = 0; i < 256; i++)
        if (!bp_disparador(i)) sal_bp(t, i, r->bp[i]);
    for (i = 0; i < sizeof CP_REGS; i++) sal_cp(t, CP_REGS[i], r->cp[CP_REGS[i]]);
    for (i = 0; i < 8; i++) {
        sal_cp(t, 0x70 + i, cp_aurora(0x70 + i, r->cp[0x70 + i]));
        sal_cp(t, 0x80 + i, cp_aurora(0x80 + i, r->cp[0x80 + i]));
        sal_cp(t, 0x90 + i, cp_aurora(0x90 + i, r->cp[0x90 + i]));
    }
    for (i = 0; i < 16; i++) sal_cp(t, 0xB0 + i, r->cp[0xB0 + i]);
    for (a = 0; a < 0xF0u; a += 12u) sal_xf_reg(t, r, a, 12);
    for (a = 0x400u; a < 0x45Au; a += 9u) sal_xf_reg(t, r, a, 9);
    for (a = 0x500u; a < 0x5F0u; a += 12u) sal_xf_reg(t, r, a, 12);
    for (a = 0x600u; a < 0x680u; a += 16u) sal_xf_reg(t, r, a, 16);
    xf_trocear(t, r, 0x1000u, 0x1A);
    sal_xf_reg(t, r, 0x101Au, 6);
    sal_xf_reg(t, r, 0x1020u, 7);
    for (a = 0x1027u; a < 0x1000u + GXDEC_XF_REG; a += 16u) sal_xf_reg(t, r, a, minu(16u, 0x1000u + GXDEC_XF_REG - a));
    t->st.xf_reescritas = 0;
    t->emit_proy = t->emit_vp = t->emit_sc = 0; /* RKO (13/11/26 07:36) — T7.22b (A): aurora tiene ya los del juego */
    for (i = 0; i < 16; i++) t->arr[i].frame = 0;
    vaciar(t);
}

/* ---- RKO (07/11/26 08:08) — T7.19 (B): el modo «análisis sin dibujar» y la restauración con el mapa de TLUT (imagen.md §3.6) ----
 * RKO (27/11/26 16:50) — T9.8 (A): el análisis es de gxestado (gxestado_analizar, con su visitante: lo que el recorrido deja en el estado, y nada más) */
int gxtrad_analizar(GxTrad* t, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    int rc;
    memset(&t->st, 0, sizeof t->st);
    rc = gxestado_analizar(&t->es, fifo, len, mem);
    copiar_st(t);
    return rc;
}

void gxtrad_restaurar_todo(GxTrad* t, const GxRegFile* r, const GxTradTlut tlut[GXTRAD_NTLUT], uint8_t tex_vista,
                           const GxMemView* mem) {
    unsigned s;
    /* un «frame» del traductor: la versión de las paletas se vuelve a hashear y, en el frame siguiente, la de las texturas (la RAM
     * restaurada puede no ser la del último frame traducido; con un traductor recién iniciado, frame 0 dejaría la versión a 0) */
    t->es.frame++;
    gxestado_mem(&t->es, mem);
    gxtrad_restaurar(t, r);
    /* los mapas con image3 escrito alguna vez (gxtrad_restaurar lo aproxima con image3 ≠ 0) y el mapa de TLUT */
    gxestado_poner(&t->es, r, tlut, tex_vista);
    for (s = 0; s < GXTRAD_NTLUT; s++) {
        if (!tlut[s].cargada) continue;
        /* como la carga del juego por visitar(): BP 0x64, BP 0x65 en el dialecto de aurora (fija loadTlut0 y numEntries de la
         * ranura) y LOAD_TLUT */
        sal_bp(t, 0x64, (tlut[s].dir >> 5) & 0x1FFFFFu);
        sal_bp(t, 0x65, s | (((tlut[s].entradas ? tlut[s].entradas - 1u : 0u) & 0x3FFu) << 10));
        emitir_tlut(t, s);
    }
    sal_bp(t, 0x64, t->es.dec.r.bp[0x64]); /* el BP 0x64 que aurora guarda (bpRegCache), el del registro */
    t->st.tlut = 0;
    vaciar(t);
    copiar_st(t);
}

void gxtrad_cerrar(GxTrad* t) { gxestado_cerrar(&t->es); }
