/* RKO (23/10/26 18:16) — T7.6: lector de .dff de Dolphin y reproductor (contrato y formato en dff.h).
 *
 * C99 puro: los campos del fichero se leen byte a byte en el orden del host que grabó (d->le) y la FIFO y los datos de las
 * actualizaciones se dejan en BE. Toda comprobación de «desplazamiento + tamaño cabe en el fichero» se hace en 64 bits y sin
 * sumar antes de comparar (un desplazamiento de 2^63 no da la vuelta). */
#include "dff.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NINGUNO 0xFFFFFFFFu

const char* dff_error_nombre(int rc) {
    switch (rc) {
    case DFF_OK: return "ok";
    case DFF_ERR_ES: return "no se pudo leer el fichero";
    case DFF_ERR_FIRMA: return "no es un .dff (firma)";
    case DFF_ERR_VERSION: return "versión no admitida";
    case DFF_ERR_CORTO: return "fichero cortado";
    case DFF_ERR_FUERA: return "bloque fuera del fichero";
    case DFF_ERR_WII: return "grabación de Wii";
    case DFF_ERR_RAM: return "MEM1 distinta de 24 MiB";
    case DFF_ERR_SIN_MEMORIA: return "sin memoria";
    case DFF_ERR_ARG: return "argumento no válido";
    default: return "?";
    }
}

/* ---- campos en el orden del host que grabó ---- */
static uint32_t rd32(int le, const uint8_t* p) {
    if (le) return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static uint64_t rd64(int le, const uint8_t* p) {
    uint64_t a = rd32(le, p), b = rd32(le, p + 4);
    return le ? (b << 32) | a : (a << 32) | b;
}

/* 1 si [desp, desp + n) cabe en un fichero de tam bytes */
static int cabe(size_t tam, uint64_t desp, uint64_t n) { return desp <= (uint64_t)tam && n <= (uint64_t)tam - desp; }

static int fallo(Dff* d, int rc, const char* que, uint64_t desp, uint64_t n) {
    char det[192];
    snprintf(det, sizeof det, "%s: %s (desp %llu, %llu bytes, fichero de %llu)", dff_error_nombre(rc), que,
             (unsigned long long)desp, (unsigned long long)n, (unsigned long long)d->tam);
    free(d->datos);
    free(d->frames);
    free(d->acts);
    memset(d, 0, sizeof *d);
    memcpy(d->error, det, sizeof det);
    return rc;
}

/* n palabras u32 del orden del host desde desp (ya comprobado) */
static void leer_u32(const Dff* d, uint64_t desp, uint32_t n, uint32_t* out) {
    uint32_t i;
    for (i = 0; i < n; i++) out[i] = rd32(d->le, d->datos + desp + 4u * (uint64_t)i);
}

/* bloque de registros: lee min(n, max) palabras, el resto a cero */
static int bloque(Dff* d, const char* que, uint64_t desp, uint32_t n, uint32_t max, uint32_t* out) {
    uint32_t k = n < max ? n : max;
    memset(out, 0, (size_t)max * 4u);
    if (!cabe(d->tam, desp, 4u * (uint64_t)k)) return fallo(d, DFF_ERR_FUERA, que, desp, 4u * (uint64_t)k);
    leer_u32(d, desp, k, out);
    return DFF_OK;
}

/* orden estable por pos (mezcla de abajo arriba); tmp del mismo tamaño */
static void ordenar(DffAct* a, DffAct* tmp, uint32_t n) {
    uint32_t ancho, i;
    for (ancho = 1; ancho < n; ancho *= 2u) {
        for (i = 0; i < n; i += 2u * ancho) {
            uint32_t m = i + ancho < n ? i + ancho : n, f = i + 2u * ancho < n ? i + 2u * ancho : n, x = i, y = m, k = i;
            while (x < m && y < f) tmp[k++] = a[y].pos < a[x].pos ? a[y++] : a[x++];
            while (x < m) tmp[k++] = a[x++];
            while (y < f) tmp[k++] = a[y++];
        }
        memcpy(a, tmp, (size_t)n * sizeof *a);
        if (ancho > n / 2u) break;
    }
}

static int analizar(Dff* d) {
    const uint8_t* c = d->datos;
    DffCabecera* h = &d->cab;
    uint32_t f, total = 0, k;
    int rc;

    if (d->tam < DFF_TAM_CABECERA) {
        if (d->tam >= 4 && rd32(1, c) != DFF_FIRMA && rd32(0, c) != DFF_FIRMA) return fallo(d, DFF_ERR_FIRMA, "cabecera", 0, 4);
        return fallo(d, DFF_ERR_CORTO, "cabecera", 0, DFF_TAM_CABECERA);
    }
    if (rd32(1, c) == DFF_FIRMA)
        d->le = 1;
    else if (rd32(0, c) == DFF_FIRMA)
        d->le = 0;
    else
        return fallo(d, DFF_ERR_FIRMA, "cabecera", 0, 4);

    h->firma = DFF_FIRMA;
    h->version = rd32(d->le, c + 4);
    h->version_min = rd32(d->le, c + 8);
    h->bp_desp = rd64(d->le, c + 12);
    h->bp_n = rd32(d->le, c + 20);
    h->cp_desp = rd64(d->le, c + 24);
    h->cp_n = rd32(d->le, c + 32);
    h->xf_desp = rd64(d->le, c + 36);
    h->xf_n = rd32(d->le, c + 44);
    h->xf_reg_desp = rd64(d->le, c + 48);
    h->xf_reg_n = rd32(d->le, c + 56);
    h->frames_desp = rd64(d->le, c + 60);
    h->n_frames = rd32(d->le, c + 68);
    h->banderas = rd32(d->le, c + 72);
    h->tmem_desp = rd64(d->le, c + 76);
    h->tmem_tam = rd32(d->le, c + 84);
    if (h->version == 0 || h->version_min > DFF_VERSION) {
        char que[64];
        snprintf(que, sizeof que, "versión %lu, pide un lector de la %lu (este: %u)", (unsigned long)h->version,
                 (unsigned long)h->version_min, DFF_VERSION);
        return fallo(d, DFF_ERR_VERSION, que, 4, 8);
    }
    if (h->version >= 5) {
        h->mem1 = rd32(d->le, c + 88);
        h->mem2 = rd32(d->le, c + 92);
    } else {
        h->mem1 = DFF_RAM_TAM;
        h->mem2 = 0x04000000u;
    }
    if (h->version >= 6) {
        memcpy(h->juego, c + 96, 8);
        h->juego[8] = '\0';
    }
    if (h->banderas & DFF_BANDERA_WII) return fallo(d, DFF_ERR_WII, "banderas", 72, 4);
    if (h->mem1 != DFF_RAM_TAM) return fallo(d, DFF_ERR_RAM, "MEM1", 88, 4);
    d->efb_roto = h->version < 2;

    if ((rc = bloque(d, "memoria BP", h->bp_desp, h->bp_n, DFF_BP_N, d->bp)) != DFF_OK) return rc;
    if ((rc = bloque(d, "memoria CP", h->cp_desp, h->cp_n, DFF_CP_N, d->cp)) != DFF_OK) return rc;
    if ((rc = bloque(d, "memoria XF", h->xf_desp, h->xf_n, DFF_XF_MEM_N, d->xf_mem)) != DFF_OK) return rc;
    if ((rc = bloque(d, "registros XF", h->xf_reg_desp, h->xf_reg_n, DFF_XF_REG_N, d->xf_reg)) != DFF_OK) return rc;
    if (h->version >= 4) {
        /* RKO (23/10/26 18:49) — T7.6 (R): como FifoDataFile::Load, siempre 1 MiB desde el desplazamiento (ReadArray de la TMEM
         * entera; el tamaño de la cabecera no limita la lectura). Antes se leían min(tam, 1 MiB) */
        uint32_t n = DFF_TMEM_TAM;
        if (!cabe(d->tam, h->tmem_desp, n)) return fallo(d, DFF_ERR_FUERA, "TMEM", h->tmem_desp, n);
        d->tmem = c + h->tmem_desp;
        d->tmem_tam = n;
    }

    /* lista de frames y, en una primera pasada, cuántas actualizaciones hay */
    if (!cabe(d->tam, h->frames_desp, (uint64_t)h->n_frames * DFF_TAM_FRAME))
        return fallo(d, DFF_ERR_FUERA, "lista de frames", h->frames_desp, (uint64_t)h->n_frames * DFF_TAM_FRAME);
    d->n_frames = h->n_frames;
    if (d->n_frames > 0) {
        d->frames = (DffFrame*)calloc(d->n_frames, sizeof *d->frames);
        if (d->frames == NULL) return fallo(d, DFF_ERR_SIN_MEMORIA, "frames", 0, 0);
    }
    for (f = 0; f < d->n_frames; f++) {
        const uint8_t* fi = c + h->frames_desp + (uint64_t)f * DFF_TAM_FRAME;
        DffFrame* fr = &d->frames[f];
        uint64_t fdesp = rd64(d->le, fi), adesp = rd64(d->le, fi + 20);
        fr->fifo_tam = rd32(d->le, fi + 8);
        fr->fifo_ini = rd32(d->le, fi + 12);
        fr->fifo_fin = rd32(d->le, fi + 16);
        fr->n_act = rd32(d->le, fi + 28);
        if (!cabe(d->tam, fdesp, fr->fifo_tam)) return fallo(d, DFF_ERR_FUERA, "FIFO de un frame", fdesp, fr->fifo_tam);
        fr->fifo = c + fdesp;
        if (!cabe(d->tam, adesp, (uint64_t)fr->n_act * DFF_TAM_ACT))
            return fallo(d, DFF_ERR_FUERA, "actualizaciones de un frame", adesp, (uint64_t)fr->n_act * DFF_TAM_ACT);
        if ((uint64_t)total + fr->n_act > 0xFFFFFFFFu) return fallo(d, DFF_ERR_FUERA, "demasiadas actualizaciones", adesp, 0);
        total += fr->n_act;
        d->bytes_fifo += fr->fifo_tam;
    }

    /* segunda pasada: las actualizaciones */
    d->n_acts = total;
    if (total > 0) {
        DffAct* tmp;
        uint32_t base = 0;
        d->acts = (DffAct*)calloc(total, sizeof *d->acts);
        tmp = (DffAct*)malloc((size_t)total * sizeof *tmp);
        if (d->acts == NULL || tmp == NULL) {
            free(tmp);
            return fallo(d, DFF_ERR_SIN_MEMORIA, "actualizaciones", 0, 0);
        }
        for (f = 0; f < d->n_frames; f++) {
            const uint8_t* fi = c + h->frames_desp + (uint64_t)f * DFF_TAM_FRAME;
            DffFrame* fr = &d->frames[f];
            uint64_t adesp = rd64(d->le, fi + 20);
            uint32_t desorden = 0;
            fr->act = d->acts + base;
            for (k = 0; k < fr->n_act; k++) {
                const uint8_t* a = c + adesp + (uint64_t)k * DFF_TAM_ACT;
                DffAct* x = &fr->act[k];
                uint64_t ddesp = rd64(d->le, a + 8);
                x->pos = rd32(d->le, a);
                x->dir = rd32(d->le, a + 4);
                x->tam = rd32(d->le, a + 16);
                x->tipo = a[20];
                if (!cabe(d->tam, ddesp, x->tam)) {
                    free(tmp);
                    return fallo(d, DFF_ERR_FUERA, "datos de una actualización", ddesp, x->tam);
                }
                x->datos = c + ddesp;
                if (k > 0 && x->pos < fr->act[k - 1].pos) desorden++;
                d->bytes_act += x->tam;
            }
            if (desorden > 0) ordenar(fr->act, tmp, fr->n_act);
            d->desordenadas += desorden;
            for (k = 0; k < fr->n_act; k++)
                if (fr->act[k].pos >= fr->fifo_tam) fr->n_tarde++;
            base += fr->n_act;
        }
        free(tmp);
    }
    d->error[0] = '\0';
    return DFF_OK;
}

int dff_leer(Dff* d, const uint8_t* datos, size_t tam) {
    memset(d, 0, sizeof *d);
    d->datos = (uint8_t*)malloc(tam ? tam : 1u);
    if (d->datos == NULL) return fallo(d, DFF_ERR_SIN_MEMORIA, "copia del fichero", 0, tam);
    if (tam) memcpy(d->datos, datos, tam);
    d->tam = tam;
    return analizar(d);
}

int dff_abrir(Dff* d, const char* ruta) {
    FILE* fp;
    size_t cap = 0, k;
    memset(d, 0, sizeof *d);
    fp = fopen(ruta, "rb");
    if (fp == NULL) {
        snprintf(d->error, sizeof d->error, "%s: no se puede abrir %s", dff_error_nombre(DFF_ERR_ES), ruta);
        return DFF_ERR_ES;
    }
    for (;;) {
        if (d->tam == cap) {
            uint8_t* nb;
            cap = cap ? cap * 2u : (size_t)1 << 20;
            nb = (uint8_t*)realloc(d->datos, cap);
            if (nb == NULL) {
                fclose(fp);
                return fallo(d, DFF_ERR_SIN_MEMORIA, "lectura", 0, cap);
            }
            d->datos = nb;
        }
        k = fread(d->datos + d->tam, 1, cap - d->tam, fp);
        d->tam += k;
        if (k == 0) break;
    }
    if (ferror(fp)) {
        fclose(fp);
        return fallo(d, DFF_ERR_ES, ruta, 0, d->tam);
    }
    fclose(fp);
    return analizar(d);
}

void dff_cerrar(Dff* d) {
    free(d->datos);
    free(d->frames);
    free(d->acts);
    memset(d, 0, sizeof *d);
}

/* ---- estado inicial ---- */
void dff_estado_regfile(const Dff* d, GxRegFile* r) {
    unsigned i;
    memset(r, 0, sizeof *r);
    for (i = 0; i < 256; i++) r->bp[i] = d->bp[i] & 0xFFFFFFu;
    r->bp_mascara = 0xFFFFFFu;
    memcpy(r->cp, d->cp, sizeof r->cp);
    memcpy(r->xf_mem, d->xf_mem, sizeof r->xf_mem); /* GXDEC_XF_MEM (0x680) ≤ DFF_XF_MEM_N */
    memcpy(r->xf_reg, d->xf_reg, sizeof r->xf_reg);
}

int dff_bp_disparador(unsigned reg) {
    /* SETDRAWDONE, PE_TOKEN, PE_TOKEN_INT, TRIGGER_EFB_COPY, PRELOAD_MODE, LOADTLUT1, PERF1 (ShouldLoadBP del FifoPlayer) */
    return reg == 0x45 || reg == 0x47 || reg == 0x48 || reg == 0x52 || reg == 0x63 || reg == 0x65 || reg == 0x67;
}

int dff_xf_desconocido(unsigned dir) {
    return dir == 0x1007u || (dir >= 0x1013u && dir <= 0x1017u) || (dir >= 0x1027u && dir <= 0x103Eu) ||
           (dir >= 0x1048u && dir <= 0x104Fu);
}

void dff_tlut_region(unsigned s, uint32_t* campo, uint32_t* lineas) {
    /* GXInit del SDK: GX_TLUT0-15 en TMEM 0xC0000 + 0x2000·i (256 entradas), GX_BIGTLUT0-3 en 0xE0000 + 0x8000·j (1024); el
     * campo de BP 0x65 es (tmem − 0x80000) >> 9 y una línea son 16 entradas (32 bytes) */
    if (s < 16u) {
        *campo = 0x200u + 16u * s;
        *lineas = 16u;
    } else {
        *campo = 0x300u + 64u * (s - 16u);
        *lineas = 64u;
    }
}

typedef struct Esc {
    uint8_t* out;
    uint32_t cap, n;
} Esc;
static void e8(Esc* e, uint32_t v) {
    if (e->out != NULL && e->n < e->cap) e->out[e->n] = (uint8_t)v;
    e->n++;
}
static void e32(Esc* e, uint32_t v) { e8(e, v >> 24), e8(e, v >> 16), e8(e, v >> 8), e8(e, v); }
static void ebp(Esc* e, uint32_t reg, uint32_t v) { e8(e, 0x61), e32(e, (reg << 24) | (v & 0xFFFFFFu)); }
static void ecp(Esc* e, uint32_t reg, uint32_t v) { e8(e, 0x08), e8(e, reg), e32(e, v); }
static void exf(Esc* e, const Dff* d, uint32_t dir, uint32_t n) {
    uint32_t i;
    e8(e, 0x10);
    e32(e, ((n - 1u) << 16) | dir);
    for (i = 0; i < n; i++) e32(e, dir >= 0x1000u ? d->xf_reg[dir - 0x1000u + i] : d->xf_mem[dir + i]);
}
/* [a, b) de memoria de XF en bloques de «paso» palabras (el último puede ser menor) */
static void exf_bloques(Esc* e, const Dff* d, uint32_t a, uint32_t b, uint32_t paso) {
    while (a < b) {
        uint32_t n = b - a < paso ? b - a : paso;
        exf(e, d, a, n);
        a += n;
    }
}

uint32_t dff_estado_fifo(const Dff* d, unsigned opciones, uint8_t* out, uint32_t cap) {
    Esc e;
    unsigned i;
    uint32_t a;
    e.out = out;
    e.cap = cap;
    e.n = 0;

    /* BP, en orden (como LoadRegisters); el primero, dos veces: la primera escritura se la puede comer una máscara pendiente */
    ebp(&e, 0x00, d->bp[0x00]);
    for (i = 0; i < 256; i++)
        if (!dff_bp_disparador(i)) ebp(&e, i, d->bp[i]);

    /* CP (FillCPMemoryArray: MATINDEX, VCD, VAT y los 16 arrays) */
    ecp(&e, 0x30, d->cp[0x30]);
    ecp(&e, 0x40, d->cp[0x40]);
    ecp(&e, 0x50, d->cp[0x50]);
    ecp(&e, 0x60, d->cp[0x60]);
    for (i = 0; i < 8; i++) {
        ecp(&e, 0x70 + i, d->cp[0x70 + i]);
        ecp(&e, 0x80 + i, d->cp[0x80 + i]);
        ecp(&e, 0x90 + i, d->cp[0x90 + i]);
    }
    for (i = 0; i < 16; i++) {
        ecp(&e, 0xA0 + i, d->cp[0xA0 + i]);
        ecp(&e, 0xB0 + i, d->cp[0xB0 + i]);
    }

    /* memoria de XF 0x000-0x67F (Dolphin manda 0x000-0xFFF de 16 en 16; aquí por bloques enteros, que gxtrad no trocea) */
    exf_bloques(&e, d, 0x000u, 0x0F0u, 12u); /* matrices de posición (0x00-0x77) y de textura (0x78-0xEF) */
    exf_bloques(&e, d, 0x0F0u, 0x400u, 16u);
    exf_bloques(&e, d, 0x400u, 0x45Au, 9u);  /* normales */
    exf_bloques(&e, d, 0x45Au, 0x500u, 16u);
    exf_bloques(&e, d, 0x500u, 0x5F0u, 12u); /* matrices de después de la transformación */
    exf_bloques(&e, d, 0x5F0u, 0x600u, 16u);
    exf_bloques(&e, d, 0x600u, 0x680u, 16u); /* luces */

    /* registros de XF, salvo los desconocidos; viewport (0x101A, 6) y proyección (0x1020, 7) enteros */
    for (a = 0x1000u; a < 0x1000u + DFF_XF_REG_N;) {
        uint32_t b = a;
        if (dff_xf_desconocido(a)) {
            a++;
            continue;
        }
        if (a == 0x101Au || a == 0x1020u) {
            b = a == 0x101Au ? 0x1020u : 0x1027u;
        } else {
            while (b < 0x1000u + DFF_XF_REG_N && !dff_xf_desconocido(b) && b != 0x101Au && b != 0x1020u && b - a < 16u) b++;
        }
        exf(&e, d, a, b - a);
        a = b;
    }

    if (opciones & DFF_ESTADO_BORRAR_EFB) {
        /* ClearEfb: origen (0, 0), tamaño 640×528, paso 0x140, destino 0 y una copia con borrado (formato RGBA8, gamma 1.0,
         * progresivo, sin XFB); luego se reponen los grabados (el color y la Z de borrado son los de BP 0x4F-0x51) */
        ebp(&e, 0x49, d->bp[0x49] & ~0xFFFFFu);
        ebp(&e, 0x4A, (d->bp[0x4A] & ~0xFFFFFu) | 639u | (527u << 10));
        ebp(&e, 0x4D, 0x140u);
        ebp(&e, 0x4B, 0u);
        ebp(&e, 0x52, (d->bp[0x52] & 0xFE0000u) | (12u << 3) | (1u << 11));
        ebp(&e, 0x49, d->bp[0x49]);
        ebp(&e, 0x4A, d->bp[0x4A]);
        ebp(&e, 0x4D, d->bp[0x4D]);
        ebp(&e, 0x4B, d->bp[0x4B]);
    }

    if ((opciones & DFF_ESTADO_TLUT) && d->tmem != NULL) {
        unsigned s;
        for (s = 0; s < 20u; s++) {
            uint32_t campo, lineas, off, n, j;
            int vacia = 1;
            dff_tlut_region(s, &campo, &lineas);
            off = campo << 9;
            n = lineas * 32u;
            if (off > d->tmem_tam || n > d->tmem_tam - off) continue;
            for (j = 0; j < n && vacia; j++) vacia = d->tmem[off + j] == 0;
            if (vacia) continue;
            ebp(&e, 0x64, (DFF_RAM_TMEM + off) >> 5);
            ebp(&e, 0x65, campo | (lineas << 10));
        }
        ebp(&e, 0x64, d->bp[0x64]);
    }
    return e.n;
}

/* ---- reproductor ---- */
/* RKO (23/10/26 18:49) — T7.6 (R): una actualización que cruza el final de MEM1 se recorta (Dolphin la escribe entera en su RAM de
 * 32 MiB; lo que pasa de 24 MiB no lo ve gxdec) y cuenta en aplicadas y en fuera; antes se saltaba entera */
static void aplicar(DffRepro* r, const DffAct* a) {
    uint32_t f = a->dir & 0x01FFFFFFu, n = a->tam;
    if ((a->dir & 0x10000000u) || f > DFF_RAM_TAM || (f == DFF_RAM_TAM && n > 0)) {
        r->fuera++;
        return;
    }
    if (n > DFF_RAM_TAM - f) {
        n = DFF_RAM_TAM - f;
        r->fuera++;
    }
    if (n) memcpy(r->ram + f, a->datos, n);
    r->aplicadas++;
    r->bytes += n;
}

/* RKO (23/10/26 18:51) — T7.6: con texturas_antes, las de textura del frame en curso ya están aplicadas (dff_repro_frame) */
static int ya_aplicada(const DffRepro* r, const DffAct* a) { return r->texturas_antes && a->tipo == DFF_ACT_TEXTURA; }

/* lo que le queda al frame en curso desde la número k, sin las de textura ya aplicadas */
static void aplicar_resto_en_curso(DffRepro* r, uint32_t f, uint32_t k) {
    const DffFrame* fr = &r->dff->frames[f];
    for (; k < fr->n_act; k++)
        if (fr->act[k].pos < fr->fifo_tam && !ya_aplicada(r, &fr->act[k])) aplicar(r, &fr->act[k]);
}

/* RKO (23/10/26 18:54) — T7.6 (R): un frame entero en el mismo orden que a trozos (con texturas_antes, primero sus texturas y
 * luego el resto por posición), para que seguir, saltar y frame_entero dejen la misma RAM aunque se solapen */
static void aplicar_frame(DffRepro* r, uint32_t f) {
    const DffFrame* fr = &r->dff->frames[f];
    uint32_t k;
    if (r->texturas_antes)
        for (k = 0; k < fr->n_act; k++)
            if (fr->act[k].tipo == DFF_ACT_TEXTURA && fr->act[k].pos < fr->fifo_tam) aplicar(r, &fr->act[k]);
    aplicar_resto_en_curso(r, f, 0);
}

/* limpiar = 0 solo recién salida de calloc (ya a cero: así no se tocan las 24 MiB hasta que hace falta) */
static void ram_inicial(DffRepro* r, int limpiar) {
    if (limpiar) memset(r->ram, 0, DFF_RAM_TAM + (r->con_tmem ? DFF_TMEM_TAM : 0u));
    if (r->con_tmem && r->dff->tmem != NULL) memcpy(r->ram + DFF_RAM_TMEM, r->dff->tmem, r->dff->tmem_tam);
    r->hechos = 0;
}

int dff_repro_iniciar(DffRepro* r, const Dff* d, int con_tmem) {
    size_t tam = (size_t)DFF_RAM_TAM + (con_tmem ? DFF_TMEM_TAM : 0u);
    memset(r, 0, sizeof *r);
    r->frame = NINGUNO;
    if (d == NULL) return DFF_ERR_ARG;
    r->ram = (uint8_t*)calloc(tam, 1);
    if (r->ram == NULL) return DFF_ERR_SIN_MEMORIA;
    r->dff = d;
    r->con_tmem = con_tmem != 0;
    r->mem.base = r->ram;
    r->mem.size = (uint32_t)tam;
    ram_inicial(r, 0);
    return DFF_OK;
}

void dff_repro_cerrar(DffRepro* r) {
    free(r->ram);
    memset(r, 0, sizeof *r);
    r->frame = NINGUNO;
}

int dff_repro_frame(DffRepro* r, uint32_t f) {
    if (r->ram == NULL || r->dff == NULL || f >= r->dff->n_frames) return DFF_ERR_ARG;
    if (r->frame != NINGUNO) { /* terminar el frame en curso */
        aplicar_resto_en_curso(r, r->frame, r->sig);
        r->hechos = r->frame + 1u;
        r->frame = NINGUNO;
    }
    if (r->hechos > f) ram_inicial(r, 1);
    while (r->hechos < f) {
        aplicar_frame(r, r->hechos); /* RKO (23/10/26 18:54) — T7.6 (R): antes aplicar_resto, solo por posición */
        r->hechos++;
    }
    r->frame = f;
    r->pos = 0;
    r->sig = 0;
    if (r->texturas_antes) { /* RKO (23/10/26 18:51) — T7.6: las de textura, ya (ver texturas_antes en dff.h) */
        const DffFrame* fr = &r->dff->frames[f];
        uint32_t k;
        for (k = 0; k < fr->n_act; k++)
            if (fr->act[k].tipo == DFF_ACT_TEXTURA && fr->act[k].pos < fr->fifo_tam) aplicar(r, &fr->act[k]);
    }
    return DFF_OK;
}

int dff_repro_trozo(DffRepro* r, const uint8_t** fifo, uint32_t* len) {
    const DffFrame* fr;
    uint32_t fin;
    if (r->ram == NULL || r->frame == NINGUNO) return 0;
    fr = &r->dff->frames[r->frame];
    if (r->pos >= fr->fifo_tam) return 0;
    /* RKO (23/10/26 18:51) — T7.6: las de textura ya aplicadas (texturas_antes) ni se repiten ni parten trozos */
    while (r->sig < fr->n_act && (fr->act[r->sig].pos <= r->pos || ya_aplicada(r, &fr->act[r->sig]))) {
        if (!ya_aplicada(r, &fr->act[r->sig])) aplicar(r, &fr->act[r->sig]);
        r->sig++;
    }
    fin = r->sig < fr->n_act && fr->act[r->sig].pos < fr->fifo_tam ? fr->act[r->sig].pos : fr->fifo_tam;
    *fifo = fr->fifo + r->pos;
    *len = fin - r->pos;
    r->pos = fin;
    return 1;
}

/* RKO (06/11/26 11:26) — T7.17 (B) */
int dff_repro_hasta(DffRepro* r, uint32_t pos) {
    const DffFrame* fr;
    if (r->ram == NULL || r->frame == NINGUNO) return DFF_ERR_ARG;
    fr = &r->dff->frames[r->frame];
    if (pos > fr->fifo_tam) pos = fr->fifo_tam;
    while (r->sig < fr->n_act && fr->act[r->sig].pos < pos) {
        if (!ya_aplicada(r, &fr->act[r->sig])) aplicar(r, &fr->act[r->sig]);
        r->sig++;
    }
    if (pos > r->pos) r->pos = pos;
    return DFF_OK;
}

int dff_repro_frame_entero(DffRepro* r, uint32_t f, const uint8_t** fifo, uint32_t* len) {
    const DffFrame* fr;
    int rc = dff_repro_frame(r, f);
    if (rc != DFF_OK) return rc;
    fr = &r->dff->frames[f];
    /* RKO (23/10/26 18:54) — T7.6 (R): las texturas ya las aplicó dff_repro_frame (texturas_antes); antes se aplicaban otra vez
     * (contaban dos veces en aplicadas y quedaban por posición, encima de lo demás) */
    aplicar_resto_en_curso(r, f, 0);
    r->sig = fr->n_act;
    r->pos = fr->fifo_tam;
    *fifo = fr->fifo;
    *len = fr->fifo_tam;
    return DFF_OK;
}
