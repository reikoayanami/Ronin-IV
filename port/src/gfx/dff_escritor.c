/* RKO (24/10/26 19:28) — T7.10 (A2): escritor de .dff desde la FIFO del port (contrato en dff_escritor.h; formato en dff.h).
 *
 * C99 puro: los campos del fichero se escriben byte a byte en little-endian (como los deja Dolphin en x86-64) y la FIFO y los
 * datos de las actualizaciones van tal cual (BE, de la consola). Semántica = la del grabador de Dolphin, comprobada en su código
 * (GPL-2.0+, master leído el 24/10/26: sus .dff son los del 2609 y el 2606 los lee; no se copia): Core/FifoPlayer/FifoRecorder.cpp (UseMemory,
 * FifoRecordAnalyzer, EndFrame, RecordInitialVideoMemory), FifoDataFile.cpp (Save), VideoCommon/BPStructs.cpp (copias del EFB y
 * cargas de TLUT/precargas), TextureCacheBase.cpp (texturas y copias), TextureInfo.cpp (tamaño con mipmaps), CPMemory.cpp
 * (FillCPMemoryArray, máscaras de CP), OpcodeDecoding.cpp (las DL en línea).
 *  - UseMemory (aquí usar()): una copia de la RAM (la «sombra») a cero al empezar a grabar; si [dir, dir + tam) difiere de la
 *    sombra, se copia ENTERO (no solo lo que cambia) y se apunta una actualización con la posición = bytes ya escritos de la FIFO
 *    del frame, es decir, la de la orden que se está analizando (el grabador analiza la orden antes de añadirla). La dirección se
 *    apunta tal cual y la RAM se lee en (dir & 0x01FFFFFF), como GetRamMask.
 *  - Vértices (ProcessVertexComponent): por atributo indexado, en el orden POS, NRM, CLR0-1, TEX0-7, el índice máximo de los
 *    vértices del dibujo SIN contar 0xFF/0xFFFF (saltan el vértice) y el rango [base, base + paso · máx + tamaño en directo del
 *    elemento): desde el índice 0, no desde el mínimo. NBT3: tres rangos, con los índices de N, T y B y desplazamientos de 0, 1
 *    y 2 elementos (3 componentes). Base & 0x03FFFFFF y paso & 0xFF (LoadCPReg). También con 0 vértices (máx 0: un elemento).
 *  - XF indexado (OnIndexedLoad): [base + paso · índice, + 4 · n) del array 12-15.
 *  - TLUT (BP 0x65): [(BP 0x64 << 5) & 0x01FFFFFF, + líneas · 32), tipo TMEM, en la posición del BP 0x65; además se copia a la
 *    TMEM sombra en (campo << 9). Precarga (BP 0x63 ≠ 0, GXPreLoadEntireTexture; el juego no la usa): como BPStructs, también
 *    las de RGBA8 (líneas pares e impares).
 *  - Texturas (TextureCacheBase::GetTexture con TextureInfo::FromStage): los mapas que usa el dibujo (las etapas de TEV activas,
 *    0..numtevstages, con su orden habilitado, y los de las etapas indirectas activas), dirección image_base << 5, tamaño del
 *    nivel 0 con ancho y alto redondeados al bloque y los mipmaps si el filtro de mip ≠ 0 (niveles (max_lod + 15) / 16,
 *    recortados al de 1×1; solo los que caben en MEM1), nada si viene de la TMEM (cache_manually_managed), si el formato de la
 *    paleta no vale o si el nivel 0 no cabe.
 *  - Copias del EFB (BP 0x52, también la del XFB): no se graban; sus filas (bytes_per_row cada dest_stride, ResolveFramebuffer-
 *    CopyData) se copian a la sombra («dynamicUpdate»), así que una textura que lee una copia no se graba mientras la CPU no la
 *    cambie y el reproductor ve lo que rehaga la copia. Es lo que importa en el port, que no tiene la copia en su RAM.
 *  - Cabecera como Save: versión 6 (o 5), versión mínima del lector 1, MEM1 24 MiB, MEM2 64 MiB, id del juego (solo la 6),
 *    BP 256, CP 256, XF 4096 y regs de XF 88 palabras, TMEM 1 MiB entera; CP como FillCPMemoryArray (solo MATINDEX, VCD, VAT y
 *    los 16 arrays; base & 0x03FFFFFF, paso & 0xFF) y BP 0xFE = la máscara pendiente (Dolphin la repone a 0xFFFFFF tras cada BP;
 *    gxdec guarda el último valor escrito y lleva la pendiente aparte).
 * Dónde se separa a propósito (dicho también en el informe de T7.10):
 *  - Las texturas se miran en CADA dibujo que las usa y su actualización va en la posición del dibujo. Dolphin las graba
 *    cuando su caché de texturas las (re)carga: al vaciar el lote, en la orden de estado siguiente, y solo si la TMEM se
 *    invalidó o el hash muestreado cambió. Aquí sale lo mismo o más, y antes: el dibujo ya tiene su textura en la RAM.
 *  - Sin textura en los dibujos de 0 vértices (Dolphin no vacía el lote por ellos); los arrays sí, como el analizador.
 *  - fifoStart/fifoEnd: el contrato no los pasa. El FifoPlayer los usa de verdad (SetupFifo: el anillo de la FIFO en la RAM
 *    emulada, que va escribiendo al reproducir), así que tienen que ser una zona que nada de la grabación lea. Por defecto, la
 *    FIFO de GX del juego en la consola (0x012035A0-0x01283580, 512 KiB: la de las grabaciones del usuario en build/t76/), que el
 *    port no escribe; si alguna lectura de la grabación (actualización, rango comparado o copia del EFB, a 32 bytes) la toca, la
 *    primera ventana de 512 KiB libre desde arriba de MEM1, alineada a 32 KiB.
 *  - Un rango que se sale de MEM1 no se graba (Dolphin leería más allá de su RAM de 24 MiB).
 *  - Con dl_en_linea = 0, el CALL_DL se escribe tal cual y la DL va como actualización de tipo VÉRTICES (no hay tipo de DL en
 *    Dolphin) en la posición del CALL_DL, igual que todas las de las órdenes de dentro de la DL.
 * RKO (06/11/26 11:04) — T7.17 (B): copias del EFB hechas ANTES del rango. La RAM del port nunca tiene una copia (no hay GPU),
 * así que una textura que lee dentro del rango una copia hecha antes no tiene nada que grabar: dffview y el FIFO Player la leen
 * de la RAM (casi siempre a cero). Es lo que pasaba en el vuelo de cámara de 1v1 Fight (SG4JDA, copias 7547-7590): el juego
 * copia la pantalla en la copia 7538 a 0x010B1D80 (320×240 RGB565) y la funde encima hasta la 7590; el .dff salía más oscuro
 * que el directo (que tiene la copia en aurora). Dos piezas: (1) el escritor apunta cada copia a textura (destino, frame y un
 * hash de la RAM de su destino en ese momento) también en los frames que no graba, y cuenta en DffwEstad las lecturas de una
 * copia anterior al primer frame grabado que la CPU no ha reescrito (si el hash de la RAM cambia, es una textura normal);
 * (2) grabar = DFFW_PROLOGO (dff_escritor.h): frames previos fundidos en el primero del fichero, con su copia de pantalla
 * convertida en copia a textura con borrado. Con el prólogo de la copia que se lee, el .dff es autosuficiente.
 * Escritura a medida: la cabecera se rellena con ceros al abrir; en el primer frame grabado (o al cerrar, si no hay ninguno)
 * va el estado (BP, CP, XF, regs de XF, TMEM); por frame, los datos de sus actualizaciones según salen, después su FIFO (con
 * las DL en línea: un frame en memoria) y su tabla de actualizaciones; al cerrar, la lista de frames y la cabecera. */
#include "dff_escritor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERSION_MIN_LECTOR 1u /* MIN_LOADER_VERSION de Dolphin (con la RAM de serie) */
#define MEM2_SERIE 0x04000000u
#define FIFO_INI 0x012035A0u  /* CPBase/CPEnd de la FIFO de GX del juego en la consola (build/t76/titulo.dff) */
#define FIFO_FIN 0x01283580u
#define FIFO_TAM 0x80000u     /* 512 KiB: CPEnd = base + tam − 32 */
#define SINC_N (DFF_RAM_TAM >> 5) /* bloques de 32 bytes de MEM1 (mapas de sincronía y de uso) */

typedef struct ActW {
    uint32_t pos, dir, tam;
    uint8_t tipo;
    uint64_t desp;
} ActW;

/* RKO (06/11/26 11:04) — T7.17 (B): una copia del EFB a textura vista (grabada o no) */
#define COPIAS_N 32u
typedef struct CopiaW {
    uint32_t ini, fin;        /* [ini, fin) en la física (& 0x01FFFFFF), recortado a MEM1 */
    uint32_t frame;           /* frames_vistos − 1 del frame de la copia */
    uint32_t visto;           /* frames_vistos del último hash comprobado (uno por frame) */
    uint64_t hash;            /* de la RAM del destino al final del frame de la copia */
    int vale;                 /* 0: la CPU reescribió el destino (ya no es la copia) o la entrada está libre */
} CopiaW;

typedef struct FrameW {
    uint64_t fifo_desp, act_desp;
    uint32_t fifo_tam, n_act;
} FrameW;

struct DffEscritor {
    FILE* fp;
    uint64_t desp;            /* tamaño del fichero escrito (todo se añade al final salvo la cabecera) */
    DffwOpciones op;
    char juego[8];
    GxDec dec;                /* registro persistente desde el arranque */
    uint8_t* sombra;          /* la copia de la RAM del grabador (MEM1), a cero hasta el primer frame grabado */
    uint32_t* sinc;           /* bloques de 32 bytes con sombra = RAM en el frame en curso (la RAM no cambia dentro de un frame) */
    uint8_t* tmem;            /* TMEM sombra desde el arranque (como s_tex_mem de Dolphin) */
    uint32_t* uso;            /* bloques de 32 bytes que lee la grabación (para elegir la zona de la FIFO) */
    uint64_t bp_desp, cp_desp, xf_desp, xfr_desp, tmem_desp;
    int estado;               /* 1: el estado inicial ya está en el fichero */
    int grabando;             /* frame en curso grabado */
    const uint8_t* ram;       /* RAM del frame en curso (física 0) */
    uint32_t ram_tam;         /* min(tamaño de la vista, MEM1) */
    uint8_t* out;             /* la FIFO del frame en curso, ya con las DL en línea */
    uint32_t out_n, out_cap;
    ActW* act;
    uint32_t n_act, cap_act;
    uint8_t call[9];          /* dl_en_linea = 0: el CALL_DL en curso, que se escribe al acabar su DL */
    int en_dl;
    FrameW* frames;
    uint32_t n_frames, cap_frames;
    uint32_t fuera;           /* rangos que se salen de MEM1 (no se graban) */
    /* RKO (06/11/26 11:04) — T7.17 (B): prólogo y copias anteriores al rango */
    int prologo;              /* frame en curso grabado con DFFW_PROLOGO */
    int abierto;              /* hay un frame del fichero empezado por un prólogo (FIFO y actualizaciones en out/act) */
    uint32_t primer;          /* frames_vistos − 1 del primer frame grabado (prólogo incluido); UINT32_MAX hasta entonces */
    CopiaW copias[COPIAS_N];
    int err;                  /* error pegajoso de E/S o de memoria (DFFW_ERR_*), 0 si no hay */
    DffwEstad est;
    char error[192];
};

/* ---- little-endian ---- */
static void le32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24);
}
static void le64(uint8_t* p, uint64_t v) { le32(p, (uint32_t)v), le32(p + 4, (uint32_t)(v >> 32)); }
static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }

static void fallo_es(DffEscritor* w, const char* que) {
    if (w->err == 0) {
        w->err = DFFW_ERR_ES;
        snprintf(w->error, sizeof w->error, "dffw: error de escritura (%s, desp %llu)", que, (unsigned long long)w->desp);
    }
}
static void fallo_mem(DffEscritor* w, const char* que) {
    if (w->err == 0) {
        w->err = DFFW_ERR_SIN_MEMORIA;
        snprintf(w->error, sizeof w->error, "dffw: sin memoria (%s)", que);
    }
}

/* añade n bytes al fichero (se para en el primer error) */
static void escribir(DffEscritor* w, const void* p, size_t n, const char* que) {
    if (w->err != 0 || n == 0) return;
    if (fwrite(p, 1, n, w->fp) != n) {
        fallo_es(w, que);
        return;
    }
    w->desp += n;
}
static void escribir_u32s(DffEscritor* w, const uint32_t* v, uint32_t n, const char* que) {
    uint8_t b[256];
    uint32_t i = 0;
    while (i < n) {
        uint32_t k = n - i < 64u ? n - i : 64u, j;
        for (j = 0; j < k; j++) le32(b + 4u * j, v[i + j]);
        escribir(w, b, 4u * (size_t)k, que);
        i += k;
    }
}

/* ---- la FIFO del frame en curso ---- */
static void anadir(DffEscritor* w, const uint8_t* p, uint32_t n) {
    if (w->err != 0) return;
    if (w->out_cap - w->out_n < n) {
        uint32_t cap = w->out_cap ? w->out_cap : 65536u;
        uint8_t* nb;
        while (cap - w->out_n < n) {
            if (cap > 0x7FFFFFFFu) {
                fallo_mem(w, "FIFO de un frame de más de 2 GiB");
                return;
            }
            cap *= 2u;
        }
        nb = (uint8_t*)realloc(w->out, cap);
        if (nb == NULL) {
            fallo_mem(w, "FIFO del frame");
            return;
        }
        w->out = nb, w->out_cap = cap;
    }
    memcpy(w->out + w->out_n, p, n);
    w->out_n += n;
}

/* ---- mapas de bits ---- */
static int bits_todos(const uint32_t* m, uint32_t a, uint32_t b) {
    while (a < b && (a & 31u)) {
        if (!((m[a >> 5] >> (a & 31u)) & 1u)) return 0;
        a++;
    }
    while (a + 32u <= b) {
        if (m[a >> 5] != 0xFFFFFFFFu) return 0;
        a += 32u;
    }
    while (a < b) {
        if (!((m[a >> 5] >> (a & 31u)) & 1u)) return 0;
        a++;
    }
    return 1;
}
static int bits_ninguno(const uint32_t* m, uint32_t a, uint32_t b) {
    while (a < b && (a & 31u)) {
        if ((m[a >> 5] >> (a & 31u)) & 1u) return 0;
        a++;
    }
    while (a + 32u <= b) {
        if (m[a >> 5] != 0) return 0;
        a += 32u;
    }
    while (a < b) {
        if ((m[a >> 5] >> (a & 31u)) & 1u) return 0;
        a++;
    }
    return 1;
}
static void bits_poner(uint32_t* m, uint32_t a, uint32_t b) {
    while (a < b && (a & 31u)) m[a >> 5] |= 1u << (a & 31u), a++;
    while (a + 32u <= b) m[a >> 5] = 0xFFFFFFFFu, a += 32u;
    while (a < b) m[a >> 5] |= 1u << (a & 31u), a++;
}

/* ---- UseMemory ---- */
static int indice_tipo(uint8_t tipo) {
    return tipo == DFF_ACT_TEXTURA ? 0 : tipo == DFF_ACT_XF ? 1 : tipo == DFF_ACT_VERTICES ? 2 : 3;
}

/* [dir, dir + tam) de la RAM del frame (en dir & 0x01FFFFFF): si difiere de la sombra, la copia y apunta la actualización
 * entera en la posición actual de la FIFO; dinamica = 1 (copias del EFB) solo copia a la sombra */
static void usar(DffEscritor* w, uint32_t dir, uint32_t tam, uint8_t tipo, int dinamica) {
    uint32_t f = dir & 0x01FFFFFFu, b0, b1;
    const uint8_t* ram;
    uint8_t* sm;
    int igual;
    ActW* a;
    if (tam == 0 || w->err != 0) return;
    if ((dir & 0x10000000u) || f >= w->ram_tam || tam > w->ram_tam - f) {
        w->fuera++;
        return;
    }
    bits_poner(w->uso, f >> 5, (f + tam + 31u) >> 5);
    ram = w->ram + f;
    sm = w->sombra + f;
    b0 = (f + 31u) >> 5;  /* bloques de 32 bytes enteros dentro del rango */
    b1 = (f + tam) >> 5;
    if (b0 < b1 && bits_todos(w->sinc, b0, b1))
        igual = memcmp(sm, ram, (b0 << 5) - f) == 0 && memcmp(w->sombra + (b1 << 5), w->ram + (b1 << 5), f + tam - (b1 << 5)) == 0;
    else
        igual = memcmp(sm, ram, tam) == 0;
    if (!igual) memcpy(sm, ram, tam);
    if (b0 < b1) bits_poner(w->sinc, b0, b1);
    if (igual || dinamica) return;

    if (w->n_act == w->cap_act) {
        uint32_t cap = w->cap_act ? w->cap_act * 2u : 256u;
        ActW* na = (ActW*)realloc(w->act, (size_t)cap * sizeof *na);
        if (na == NULL) {
            fallo_mem(w, "actualizaciones");
            return;
        }
        w->act = na, w->cap_act = cap;
    }
    a = &w->act[w->n_act++];
    a->pos = w->out_n;
    a->dir = dir;
    a->tam = tam;
    a->tipo = tipo;
    a->desp = w->desp;
    escribir(w, ram, tam, "datos de una actualización");
    w->est.n_act++;
    w->est.act_por_tipo[indice_tipo(tipo)]++;
    w->est.bytes_act += tam;
}

/* ---- vértices ---- */
static const uint8_t TAM_COMP[8] = {1, 1, 2, 2, 4, 4, 4, 4};  /* como gxdec: los formatos 5-7, como f32 */
static const uint8_t TAM_COLOR[8] = {2, 3, 4, 2, 3, 4, 4, 4};

/* tamaño en directo de un elemento del array del atributo i (GetSize con VertexComponentFormat::Direct) */
static uint32_t tam_directo(unsigned i, unsigned cnt, unsigned fmt) {
    if (i == GXDEC_ATTR_POS) return (cnt ? 3u : 2u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_NRM) return (cnt ? 9u : 3u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) return TAM_COLOR[fmt & 7u];
    return (cnt ? 2u : 1u) * TAM_COMP[fmt & 7u];
}

/* un componente indexado de un dibujo (ProcessVertexComponent): índice en desp con isz bytes, elemento de comp bytes y
 * desplazamiento extra (NBT3) */
static void componente(DffEscritor* w, const GxRegFile* r, const GxCmd* c, unsigned array, uint32_t desp, uint32_t isz,
                       uint32_t comp, uint32_t extra) {
    uint32_t mx = 0, k, nada = isz == 1u ? 0xFFu : 0xFFFFu;
    for (k = 0; k < c->nvtx; k++) {
        const uint8_t* q = c->vtx + (size_t)k * c->vsz + desp;
        uint32_t idx = isz == 1u ? q[0] : be16(q);
        if (idx != nada && idx > mx) mx = idx;
    }
    usar(w, (r->cp[0xA0 + array] & 0x03FFFFFFu) + extra, (r->cp[0xB0 + array] & 0xFFu) * mx + comp, DFF_ACT_VERTICES, 0);
}

/* ---- RKO (06/11/26 11:04) — T7.17 (B): copias del EFB anteriores al rango ---- */
static uint64_t hash_ram(const DffEscritor* w, uint32_t ini, uint32_t fin) { /* FNV-1a de 64 bits */
    uint64_t h = 0xCBF29CE484222325ull;
    uint32_t i;
    for (i = ini; i < fin; i++) h = (h ^ w->ram[i]) * 0x100000001B3ull;
    return h;
}

/* una lectura de textura [f, f + tam) en un frame grabado: ¿cae en una copia hecha antes del primer frame grabado? */
static void mirar_copias(DffEscritor* w, uint32_t f, uint32_t tam) {
    uint32_t i;
    for (i = 0; i < COPIAS_N; i++) {
        CopiaW* k = &w->copias[i];
        if (!k->vale || k->frame >= w->primer || k->fin <= f || k->ini >= f + tam) continue;
        if (k->visto != w->est.frames_vistos) {
            k->visto = w->est.frames_vistos;
            if (hash_ram(w, k->ini, k->fin) != k->hash) { /* la CPU escribió ahí: es una textura de la RAM, no la copia */
                k->vale = 0;
                continue;
            }
        }
        w->est.lect_copia_previa++;
        w->est.lect_copia_prologo += w->prologo != 0; /* RKO (06/11/26 11:27) — T7.17 (B) */
        if (w->primer - k->frame > w->est.copia_previa_dist) w->est.copia_previa_dist = w->primer - k->frame;
    }
}

/* ---- texturas ---- */
static const uint8_t TEX_NIB[16] = {1, 2, 2, 4, 4, 4, 8, 1, 1, 2, 4, 1, 1, 1, 1, 4}; /* GetTexelSizeInNibbles (inválidos: 1) */
static const uint8_t TEX_BW[16] = {8, 8, 8, 4, 4, 4, 4, 8, 8, 8, 4, 8, 8, 8, 8, 16};
static const uint8_t TEX_BH[16] = {8, 4, 4, 4, 4, 4, 4, 4, 8, 4, 4, 4, 4, 4, 8, 1};

static uint32_t redondear(uint32_t v, uint32_t a) { return (v + a - 1u) / a * a; }
static uint32_t tam_nivel(uint32_t fmt, uint32_t ancho, uint32_t alto) {
    return redondear(ancho, TEX_BW[fmt]) * redondear(alto, TEX_BH[fmt]) * TEX_NIB[fmt] / 2u;
}
static uint32_t log2_ent(uint32_t v) {
    uint32_t n = 0;
    while (v >>= 1) n++;
    return n;
}

/* el mapa m (0-7), como TextureInfo::FromStage + GetFullLevelSize */
static void textura(DffEscritor* w, const GxRegFile* r, unsigned m) {
    uint32_t b = m < 4u ? 0x80u + m : 0xA0u + (m - 4u);
    uint32_t mode0 = r->bp[b], mode1 = r->bp[b + 4u], img0 = r->bp[b + 8u], img1 = r->bp[b + 0xCu], img3 = r->bp[b + 0x14u];
    uint32_t tlut = r->bp[b + 0x18u], fmt = (img0 >> 20) & 0xFu, ancho = (img0 & 0x3FFu) + 1u, alto = ((img0 >> 10) & 0x3FFu) + 1u;
    uint32_t dir = (img3 & 0xFFFFFFu) << 5, f = dir & 0x3FFFFFFFu, resto, tam, total;
    if ((img1 >> 21) & 1u) return;                                    /* cache_manually_managed: de la TMEM */
    if ((fmt == 0x8u || fmt == 0x9u || fmt == 0xAu) && ((tlut >> 10) & 3u) > 2u) return; /* formato de paleta no válido */
    tam = tam_nivel(fmt, ancho, alto);
    if (f >= w->ram_tam || tam > w->ram_tam - f) return;              /* IsDataValid */
    total = tam;
    resto = w->ram_tam - f - tam;
    if ((mode0 >> 5) & 3u) {                                          /* mipmap_filter ≠ None */
        uint32_t crudo = (((mode1 >> 8) & 0xFFu) + 0xFu) / 0x10u, lim = log2_ent(ancho > alto ? ancho : alto) + 1u, l;
        if (crudo + 1u < lim) lim = crudo + 1u;
        for (l = 1; l < lim; l++) {
            uint32_t mw = ancho >> l, mh = alto >> l, t;
            t = tam_nivel(fmt, mw ? mw : 1u, mh ? mh : 1u);
            if (t > resto) break;                                     /* los que no caben no cuentan (ni los siguientes) */
            total += t, resto -= t;
        }
    }
    mirar_copias(w, f, total);
    usar(w, dir, total, DFF_ACT_TEXTURA, 0);
}

/* los mapas que usa un dibujo (VertexManagerBase::UsedTextures), en orden */
static void texturas(DffEscritor* w, const GxRegFile* r) {
    uint32_t gen = r->bp[0x00], ntev = ((gen >> 10) & 0xFu) + 1u, nind = (gen >> 16) & 7u, usadas = 0, i;
    for (i = 0; i < ntev; i++) {
        uint32_t o = r->bp[0x28u + i / 2u] >> ((i & 1u) ? 12 : 0);
        if (o & 0x40u) usadas |= 1u << (o & 7u);
    }
    if (nind > 0)
        for (i = 0; i < ntev; i++) {
            uint32_t ind = r->bp[0x10u + i], bt = ind & 3u;
            if ((((ind >> 7) & 3u) != 0 || ((ind >> 9) & 0xFu) != 0) && bt < nind) usadas |= 1u << ((r->bp[0x27] >> (6u * bt)) & 7u);
        }
    for (i = 0; i < 8; i++)
        if (usadas & (1u << i)) textura(w, r, i);
}

static void dibujo(DffEscritor* w, const GxRegFile* r, const GxCmd* c) {
    GxVtxAttr at[GXDEC_NATTR];
    unsigned i;
    gxdec_vtx(r, c->vat, at);
    for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
        const GxVtxAttr* x = &at[i];
        uint32_t isz;
        if (x->tipo < 2) continue;
        isz = x->tipo == 2 ? 1u : 2u;
        if (x->nbt3) {
            uint32_t e = 3u * TAM_COMP[x->fmt & 7u];
            componente(w, r, c, x->array, x->desp, isz, e, 0);
            componente(w, r, c, x->array, x->desp + isz, isz, e, e);
            componente(w, r, c, x->array, x->desp + 2u * isz, isz, e, 2u * e);
        } else {
            componente(w, r, c, x->array, x->desp, isz, tam_directo(i, x->cnt, x->fmt), 0);
        }
    }
    if (c->nvtx > 0) texturas(w, r);
}

/* ---- TMEM: cargas de TLUT y precargas (siempre, también en los frames que no se graban) ---- */
static void a_tmem(DffEscritor* w, uint32_t tdir, uint32_t src, uint32_t n) {
    uint32_t f = src & 0x3FFFFFFFu;
    if (n == 0 || tdir >= DFF_TMEM_TAM || n > DFF_TMEM_TAM - tdir) return;
    if (f >= w->ram_tam || n > w->ram_tam - f) return; /* CopyFromEmu con un rango no válido no copia nada */
    memcpy(w->tmem + tdir, w->ram + f, n);
}

static void bp_tmem(DffEscritor* w, const GxRegFile* r, const GxCmd* c) {
    if (c->reg == 0x65) {
        uint32_t v = r->bp[0x65], tdir = (v & 0x3FFu) << 9, n = ((v >> 10) & 0x7FFu) * 32u;
        uint32_t src = (r->bp[0x64] << 5) & 0x01FFFFFFu;
        a_tmem(w, tdir, src, n);
        if (w->grabando) usar(w, src, n, DFF_ACT_TMEM, 0);
    } else if (c->reg == 0x63 && r->bp[0x63] != 0) {
        uint32_t src = r->bp[0x60] << 5, par = r->bp[0x61] * 32u, cuenta = r->bp[0x63] & 0x7FFFu, leidos = 0, i;
        if (((r->bp[0x63] >> 15) & 3u) != 3u) {
            if (par < DFF_TMEM_TAM) {
                leidos = cuenta * 32u;
                if (leidos > DFF_TMEM_TAM - par) leidos = DFF_TMEM_TAM - par;
                a_tmem(w, par, src, leidos);
            }
        } else { /* RGBA8: AR en el banco par y GB en el impar, línea a línea */
            uint32_t impar = r->bp[0x62] * 32u;
            for (i = 0; i < cuenta; i++) {
                if (par + 32u > DFF_TMEM_TAM || impar + 32u > DFF_TMEM_TAM) break;
                a_tmem(w, par, src + leidos, 32u);
                a_tmem(w, impar, src + leidos + 32u, 32u);
                par += 32u, impar += 32u, leidos += 64u;
            }
        }
        if (w->grabando) usar(w, src, leidos, DFF_ACT_TMEM, 0);
    }
}

/* ---- copias del EFB (BP 0x52): solo la sombra ---- */
static uint32_t formato_copia(uint32_t efmt) { /* TexDecoder_GetEFBCopyBaseFormat */
    static const uint8_t BASE[16] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x1, 0x1, 0x1, 0x1, 0x3, 0x3, 0xD, 0xE, 0xF};
    return BASE[efmt & 0xFu];
}

/* RKO (06/11/26 11:04) — T7.17 (B): la geometría de la copia en la RAM (lo de antes de copia_efb, que ahora la usan copia_efb y
 * apuntar_copia): destino, filas de bloques, bytes por fila y paso; 0 si no escribe nada */
static int geometria_copia(const GxRegFile* r, uint32_t* pdest, uint32_t* pfilas, uint32_t* pfila, uint32_t* ppaso) {
    uint32_t v = r->bp[0x52], xy = r->bp[0x49], wh = r->bp[0x4A], dest = r->bp[0x4B] << 5, paso = r->bp[0x4D] << 5;
    uint32_t izq = xy & 0x3FFu, arr = (xy >> 10) & 0x3FFu, der = izq + (wh & 0x3FFu) + 1u, abj = arr + ((wh >> 10) & 0x3FFu) + 1u;
    uint32_t fmt, mw, mh;
    if (der > 640u || abj > 528u) { /* copia más grande que el EFB: se recorta, o nada si empieza fuera */
        if (izq >= 640u || arr >= 528u) return 0;
        if (der > 640u) der = 640u;
        if (abj > 528u) abj = 528u;
    }
    if (paso == 0) return 0;
    mw = der - izq;
    if (!((v >> 14) & 1u)) { /* a textura */
        uint32_t tpf = (v >> 3) & 0xFu;
        fmt = formato_copia(tpf / 2u + (tpf & 1u) * 8u);
        mh = abj - arr;
        if ((v >> 9) & 1u) mw /= 2u, mh /= 2u; /* half_scale */
    } else {                  /* al XFB: líneas = 1 + alto del registro · escala de Y (en float, como BPStructs) */
        uint32_t ys = r->bp[0x4E] & 0xFFFFFFu;
        float esc, n;
        if ((v >> 10) & 1u) {
            if (ys == 0) return 0;
            esc = 256.0f / (float)ys;
        } else {
            esc = (float)ys / 256.0f;
        }
        n = 1.0f + (float)((wh >> 10) & 0x3FFu) * esc;
        if (!(n >= 0.0f && n < 65536.0f)) return 0;
        mh = (uint32_t)n;
        fmt = 0xFu;
    }
    *pdest = dest, *ppaso = paso;
    *pfilas = redondear(mh, TEX_BH[fmt]) / TEX_BH[fmt];
    *pfila = redondear(mw, TEX_BW[fmt]) / TEX_BW[fmt] * (fmt == 0x6u ? 64u : 32u);
    return 1;
}

static void copia_efb(DffEscritor* w, const GxRegFile* r) {
    uint32_t dest, filas, fila, paso, i;
    if (!geometria_copia(r, &dest, &filas, &fila, &paso)) return;
    for (i = 0; i < filas; i++) usar(w, dest + i * paso, fila, DFF_ACT_TEXTURA, 1);
}

/* RKO (06/11/26 11:04) — T7.17 (B): cada copia a textura, grabada o no: destino, frame y hash de la RAM del destino (la misma
 * entrada si repite destino; si no, una libre o la más antigua) */
static void apuntar_copia(DffEscritor* w, const GxRegFile* r) {
    uint32_t dest, filas, fila, paso, ini, fin, i, j = COPIAS_N;
    uint64_t tam;
    CopiaW* k;
    if (((r->bp[0x52] >> 14) & 1u) || !geometria_copia(r, &dest, &filas, &fila, &paso) || filas == 0) return;
    ini = dest & 0x01FFFFFFu;
    if (ini >= w->ram_tam) return;
    tam = (uint64_t)(filas - 1u) * paso + fila;
    fin = tam > w->ram_tam - ini ? w->ram_tam : ini + (uint32_t)tam;
    for (i = 0; i < COPIAS_N; i++) {
        if (w->copias[i].vale && w->copias[i].ini == ini) {
            j = i;
            break;
        }
        if (j == COPIAS_N || (w->copias[j].vale && (!w->copias[i].vale || w->copias[i].frame < w->copias[j].frame))) j = i;
    }
    k = &w->copias[j];
    k->ini = ini, k->fin = fin, k->frame = w->est.frames_vistos - 1u, k->visto = w->est.frames_vistos, k->vale = 1;
    k->hash = hash_ram(w, ini, fin);
}

/* ---- el visitante de gxdec ---- */
static int visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    DffEscritor* w = (DffEscritor*)ud;
    const uint8_t* bytes = c->bytes;
    uint8_t conv[5];
    if (c->tipo == GXDEC_BP && (c->reg == 0x65 || c->reg == 0x63)) bp_tmem(w, r, c);
    if (c->tipo == GXDEC_BP && c->reg == 0x52) apuntar_copia(w, r); /* RKO (06/11/26 11:04) — T7.17 (B) */
    if (!w->grabando) return 0;
    switch (c->tipo) {
    case GXDEC_CALL_DL:
        if (w->op.dl_en_linea) return 0; /* como el grabador: no se escribe el CALL_DL sino su contenido */
        memcpy(w->call, c->bytes, 9);
        w->en_dl = 1;
        usar(w, c->dl_dir, c->dl_tam, DFF_ACT_VERTICES, 0);
        return 0;
    case GXDEC_FIN_DL:
        if (!w->op.dl_en_linea) {
            anadir(w, w->call, 9);
            w->en_dl = 0;
        }
        return 0;
    case GXDEC_XF_INDX:
        usar(w, (r->cp[0xAC + c->indx] & 0x03FFFFFFu) + (r->cp[0xBC + c->indx] & 0xFFu) * c->indice, 4u * c->xf_n, DFF_ACT_XF, 0);
        break;
    case GXDEC_DIBUJO:
        dibujo(w, r, c);
        break;
    case GXDEC_BP:
        if (c->reg == 0x52) {
            uint32_t v = r->bp[0x52];
            copia_efb(w, r);
            /* RKO (06/11/26 11:04) — T7.17 (B): en un prólogo, la copia de pantalla pasa a copia a textura (dff_escritor.h,
             * DFFW_PROLOGO): pinza (bits 0-1) y borrado (bit 11) como estaban, RGB565 (bits 4-6 = 4, bit 16 como GXCopyTex),
             * sin gamma, sin escala vertical ni campos; rectángulo, destino y paso, los de GXCopyDisp */
            if (w->prologo && ((v >> 14) & 1u) && c->len == 5u) {
                v = (v & 0x003u) | (v & (1u << 11)) | (4u << 4) | (1u << 16) | DFF_BP52_PROLOGO; /* marca: dff.h */
                conv[0] = c->bytes[0], conv[1] = c->bytes[1];
                conv[2] = (uint8_t)(v >> 16), conv[3] = (uint8_t)(v >> 8), conv[4] = (uint8_t)v;
                bytes = conv;
            }
        }
        break;
    default:
        break;
    }
    if (c->prof == 0 || w->op.dl_en_linea) anadir(w, bytes, c->len);
    return 0;
}

/* ---- estado inicial (RecordInitialVideoMemory) ---- */
static void escribir_estado(DffEscritor* w) {
    const GxRegFile* r = &w->dec.r;
    uint32_t* xf = (uint32_t*)calloc(DFF_XF_MEM_N, sizeof *xf);
    uint32_t bp[DFF_BP_N], cp[DFF_CP_N], i;
    if (xf == NULL) {
        fallo_mem(w, "estado de XF");
        return;
    }
    for (i = 0; i < DFF_BP_N; i++) bp[i] = r->bp[i] & 0xFFFFFFu;
    bp[0xFE] = r->bp_mascara & 0xFFFFFFu; /* el registro de máscara de Dolphin: la pendiente */
    memset(cp, 0, sizeof cp);             /* FillCPMemoryArray */
    cp[0x30] = r->cp[0x30], cp[0x40] = r->cp[0x40], cp[0x50] = r->cp[0x50], cp[0x60] = r->cp[0x60];
    for (i = 0; i < 8; i++) cp[0x70 + i] = r->cp[0x70 + i], cp[0x80 + i] = r->cp[0x80 + i], cp[0x90 + i] = r->cp[0x90 + i];
    for (i = 0; i < 16; i++) cp[0xA0 + i] = r->cp[0xA0 + i] & 0x03FFFFFFu, cp[0xB0 + i] = r->cp[0xB0 + i] & 0xFFu;
    memcpy(xf, r->xf_mem, sizeof r->xf_mem); /* 0x680-0xFFF: gxdec no los guarda (a cero) */
    w->bp_desp = w->desp, escribir_u32s(w, bp, DFF_BP_N, "BP");
    w->cp_desp = w->desp, escribir_u32s(w, cp, DFF_CP_N, "CP");
    w->xf_desp = w->desp, escribir_u32s(w, xf, DFF_XF_MEM_N, "XF");
    w->xfr_desp = w->desp, escribir_u32s(w, r->xf_reg, DFF_XF_REG_N, "registros de XF");
    w->tmem_desp = w->desp;
    if (w->op.con_tmem) {
        escribir(w, w->tmem, DFF_TMEM_TAM, "TMEM");
    } else { /* Dolphin lee siempre 1 MiB: TMEM a cero */
        static const uint8_t cero[4096];
        for (i = 0; i < DFF_TMEM_TAM / sizeof cero; i++) escribir(w, cero, sizeof cero, "TMEM");
    }
    free(xf);
    w->estado = 1;
}

/* ---- API ---- */
void dffw_opciones_defecto(DffwOpciones* op) {
    op->version = 0;
    op->juego = NULL;
    op->dl_en_linea = 1;
    op->con_tmem = 1;
}

static void liberar(DffEscritor* w) {
    free(w->sombra);
    free(w->sinc);
    free(w->uso);
    free(w->tmem);
    free(w->out);
    free(w->act);
    free(w->frames);
    free(w);
}

DffEscritor* dffw_abrir(const char* ruta, const DffwOpciones* op, char* err, size_t errcap) {
    DffwOpciones def;
    DffEscritor* w;
    uint8_t cab[DFF_TAM_CABECERA];
    if (op == NULL) dffw_opciones_defecto(&def), op = &def;
    if (ruta == NULL || (op->version != 0 && op->version != 5 && op->version != 6)) {
        if (err && errcap) snprintf(err, errcap, "dffw: argumento no válido (ruta %s, versión %lu; se admiten 5 y 6)",
                                    ruta ? "dada" : "NULL", (unsigned long)op->version);
        return NULL;
    }
    w = (DffEscritor*)calloc(1, sizeof *w);
    if (w != NULL) {
        w->sombra = (uint8_t*)calloc(DFF_RAM_TAM, 1);
        w->sinc = (uint32_t*)calloc(SINC_N / 32u, sizeof *w->sinc);
        w->uso = (uint32_t*)calloc(SINC_N / 32u, sizeof *w->uso);
        w->tmem = (uint8_t*)calloc(DFF_TMEM_TAM, 1);
    }
    if (w == NULL || w->sombra == NULL || w->sinc == NULL || w->uso == NULL || w->tmem == NULL) {
        if (w != NULL) liberar(w);
        if (err && errcap) snprintf(err, errcap, "dffw: sin memoria (sombra de 24 MiB y TMEM)");
        return NULL;
    }
    w->op = *op;
    w->primer = UINT32_MAX; /* RKO (06/11/26 11:04) — T7.17 (B) */
    if (w->op.version == 0) w->op.version = DFFW_VERSION_POR_DEFECTO;
    if (op->juego != NULL) { /* como Save (strncpy): relleno con ceros, sin '\0' si ocupa 8 */
        size_t i;
        for (i = 0; i < sizeof w->juego && op->juego[i] != '\0'; i++) w->juego[i] = op->juego[i];
    }
    w->op.juego = NULL;
    gxdec_iniciar(&w->dec, NULL);
    w->fp = fopen(ruta, "wb");
    if (w->fp == NULL) {
        if (err && errcap) snprintf(err, errcap, "dffw: no se puede crear %s", ruta);
        liberar(w);
        return NULL;
    }
    memset(cab, 0, sizeof cab);
    escribir(w, cab, sizeof cab, "cabecera");
    if (w->err != 0) {
        if (err && errcap) snprintf(err, errcap, "%s", w->error);
        fclose(w->fp);
        liberar(w);
        return NULL;
    }
    return w;
}

/* el frame del fichero en curso: su FIFO y su tabla de actualizaciones (los datos ya están escritos). RKO (06/11/26 11:05) —
 * T7.17 (B): aparte de dffw_frame, que también cierra al final el que haya dejado abierto un prólogo */
static void cerrar_frame(DffEscritor* w) {
    uint32_t k;
    w->abierto = 0;
    if (w->n_frames == w->cap_frames && w->err == 0) {
        uint32_t cap = w->cap_frames ? w->cap_frames * 2u : 64u;
        FrameW* nf = (FrameW*)realloc(w->frames, (size_t)cap * sizeof *nf);
        if (nf == NULL)
            fallo_mem(w, "lista de frames");
        else
            w->frames = nf, w->cap_frames = cap;
    }
    if (w->err == 0) {
        FrameW* fr = &w->frames[w->n_frames];
        fr->fifo_desp = w->desp;
        fr->fifo_tam = w->out_n;
        escribir(w, w->out, w->out_n, "FIFO de un frame");
        fr->act_desp = w->desp;
        fr->n_act = w->n_act;
        for (k = 0; k < w->n_act; k++) {
            uint8_t b[DFF_TAM_ACT];
            const ActW* a = &w->act[k];
            memset(b, 0, sizeof b);
            le32(b, a->pos);
            le32(b + 4, a->dir);
            le64(b + 8, a->desp);
            le32(b + 16, a->tam);
            b[20] = a->tipo;
            escribir(w, b, sizeof b, "tabla de actualizaciones");
        }
        if (w->err == 0) {
            w->n_frames++;
            w->est.frames_grabados++;
            w->est.bytes_fifo += w->out_n;
        }
    }
}

int dffw_frame(DffEscritor* w, const uint8_t* fifo, uint32_t len, const GxMemView* mem, int grabar) {
    int rc;
    if (w == NULL || mem == NULL || mem->base == NULL || (fifo == NULL && len > 0)) return DFFW_ERR_ARG;
    w->dec.mem = *mem;
    w->ram = mem->base;
    w->ram_tam = mem->size < DFF_RAM_TAM ? mem->size : DFF_RAM_TAM;
    w->grabando = grabar != 0 && w->err == 0;
    w->prologo = w->grabando && grabar == DFFW_PROLOGO;
    w->est.frames_vistos++;
    if (w->abierto && !w->grabando && w->err == 0) cerrar_frame(w); /* un prólogo sin frame detrás: sale solo */
    if (w->grabando) {
        if (!w->estado) escribir_estado(w); /* el registro y la TMEM justo antes del primer frame grabado */
        if (w->primer == UINT32_MAX) w->primer = w->est.frames_vistos - 1u;
        memset(w->sinc, 0, (SINC_N / 32u) * sizeof *w->sinc); /* la RAM cambia de un frame a otro, también dentro del prólogo */
        if (!w->abierto) { /* tras un prólogo, el frame sigue donde lo dejó */
            w->out_n = 0;
            w->n_act = 0;
            w->en_dl = 0;
        }
    }
    rc = gxdec_run(&w->dec, fifo, len, visitar, w);
    if (!w->grabando) {
        if (w->err != 0) return w->err;
        if (rc != GXDEC_OK) {
            snprintf(w->error, sizeof w->error, "dffw: gxdec %d en el frame %lu (no grabado; @%lx, prof %u)", rc,
                     (unsigned long)(w->est.frames_vistos - 1u), (unsigned long)w->dec.err_pos, (unsigned)w->dec.err_prof);
            return DFFW_ERR_GXDEC;
        }
        return 0;
    }
    if (rc != GXDEC_OK)
        snprintf(w->error, sizeof w->error, "dffw: gxdec %d en el frame %lu (grabado hasta ahí; @%lx, prof %u)", rc,
                 (unsigned long)(w->est.frames_vistos - 1u), (unsigned long)w->dec.err_pos, (unsigned)w->dec.err_prof);
    if (w->prologo) {
        w->abierto = 1;
        w->est.frames_prologo++;
    } else {
        cerrar_frame(w);
    }
    if (w->err != 0) return w->err;
    return rc != GXDEC_OK ? DFFW_ERR_GXDEC : 0;
}

/* la zona de la FIFO para el FifoPlayer: la del juego si la grabación no lee ningún byte de [ini, fin + 32); si no, la primera
 * ventana libre de 512 KiB desde arriba de MEM1, alineada a 32 KiB. RKO (24/10/26 19:50) — T7.10 (A2): mapa de uso a 32 bytes; con
 * bloques de 32 KiB, el segundo XFB del juego (0x0116D5A0-0x012035A0, que acaba justo donde empieza la FIFO) la daba por usada */
static void zona_fifo(const DffEscritor* w, uint32_t* ini, uint32_t* fin) {
    uint32_t i, n = FIFO_TAM >> 5;
    *ini = FIFO_INI, *fin = FIFO_FIN;
    if (bits_ninguno(w->uso, FIFO_INI >> 5, (FIFO_FIN + 32u) >> 5)) return;
    for (i = (DFF_RAM_TAM - FIFO_TAM) >> 5;; i -= 0x8000u >> 5) {
        if (bits_ninguno(w->uso, i, i + n)) {
            *ini = i << 5;
            *fin = *ini + FIFO_TAM - 32u;
            return;
        }
        if (i == 0) return; /* ninguna libre: la del juego */
    }
}

int dffw_cerrar(DffEscritor* w, DffwEstad* est) {
    uint8_t cab[DFF_TAM_CABECERA];
    uint64_t lista;
    uint32_t f, ini, fin;
    int rc;
    if (w == NULL) return DFFW_ERR_ARG;
    if (!w->estado && w->err == 0) escribir_estado(w); /* sin frames grabados: el estado de ahora */
    if (w->abierto && w->err == 0) cerrar_frame(w);    /* RKO (06/11/26 11:04) — T7.17 (B): un prólogo sin frame detrás */
    zona_fifo(w, &ini, &fin);
    lista = w->desp;
    for (f = 0; f < w->n_frames && w->err == 0; f++) {
        uint8_t b[DFF_TAM_FRAME];
        const FrameW* fr = &w->frames[f];
        memset(b, 0, sizeof b);
        le64(b, fr->fifo_desp);
        le32(b + 8, fr->fifo_tam);
        le32(b + 12, ini);
        le32(b + 16, fin);
        le64(b + 20, fr->act_desp);
        le32(b + 28, fr->n_act);
        escribir(w, b, sizeof b, "lista de frames");
    }
    memset(cab, 0, sizeof cab);
    le32(cab, DFF_FIRMA);
    le32(cab + 4, w->op.version);
    le32(cab + 8, VERSION_MIN_LECTOR);
    le64(cab + 12, w->bp_desp), le32(cab + 20, DFF_BP_N);
    le64(cab + 24, w->cp_desp), le32(cab + 32, DFF_CP_N);
    le64(cab + 36, w->xf_desp), le32(cab + 44, DFF_XF_MEM_N);
    le64(cab + 48, w->xfr_desp), le32(cab + 56, DFF_XF_REG_N);
    le64(cab + 60, lista), le32(cab + 68, w->n_frames);
    le32(cab + 72, 0); /* banderas: GameCube */
    le64(cab + 76, w->tmem_desp), le32(cab + 84, DFF_TMEM_TAM);
    le32(cab + 88, DFF_RAM_TAM);
    le32(cab + 92, MEM2_SERIE);
    if (w->op.version >= 6) memcpy(cab + 96, w->juego, sizeof w->juego);
    if (w->err == 0) {
        if (fseek(w->fp, 0, SEEK_SET) != 0 || fwrite(cab, 1, sizeof cab, w->fp) != sizeof cab) fallo_es(w, "cabecera");
    }
    if (fclose(w->fp) != 0) fallo_es(w, "al cerrar");
    rc = w->err;
    if (est != NULL) *est = w->est;
    liberar(w);
    return rc;
}

const char* dffw_error(const DffEscritor* w) { return w == NULL ? "" : w->error; }
