/* RKO (07/11/26 08:09) — T7.19 (B): el estado de GX serializable (contrato y formato en estado_gx.h; docs/f7/imagen.md §3.6). C99 puro: el BE
 * se escribe a mano con desplazamientos, sin depender del orden de bytes ni del relleno de los structs del host. */
#include "estado_gx.h"

#include <string.h>

static void pon32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;
}
static uint32_t lee32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
/* FNV-1a de 32 bits */
static uint32_t suma(const uint8_t* p, uint32_t n) {
    uint32_t h = 0x811c9dc5u, i;
    for (i = 0; i < n; i++) {
        h ^= p[i];
        h *= 0x01000193u;
    }
    return h;
}

/* RKO (27/11/26 16:50) — T9.8 (A): sobre el estado de gxestado (antes, sobre el traductor; los mismos campos) */
void estado_gx_tomar(const GxEstado* es, EstadoGx* e) {
    memset(e, 0, sizeof *e);
    e->r = es->dec.r;
    memcpy(e->tlut, es->tlut, sizeof e->tlut);
    e->tex_vista = es->tex_vista;
}

void estado_gx_poner(GxEstado* es, const EstadoGx* e) { gxestado_poner(es, &e->r, e->tlut, e->tex_vista); }

void estado_gx_restaurar(GxTrad* t, const EstadoGx* e, const GxMemView* mem) {
    gxtrad_restaurar_todo(t, &e->r, e->tlut, e->tex_vista, mem);
}

/* la carga, palabra a palabra, en el orden del formato: con de != NULL lee de «de» en e; si no, escribe e en «a» */
static void carga(EstadoGx* e, uint8_t* a, const uint8_t* de) {
    const int leer = de != NULL;
    uint32_t i, k = 0;
#define CAMPO(x)                                   \
    do {                                           \
        if (leer)                                  \
            (x) = lee32(de + 4u * k);              \
        else                                       \
            pon32(a + 4u * k, (uint32_t)(x));      \
        k++;                                       \
    } while (0)
    for (i = 0; i < 256; i++) CAMPO(e->r.bp[i]);
    CAMPO(e->r.bp_mascara);
    for (i = 0; i < 256; i++) CAMPO(e->r.cp[i]);
    for (i = 0; i < GXDEC_XF_MEM; i++) CAMPO(e->r.xf_mem[i]);
    for (i = 0; i < GXDEC_XF_REG; i++) CAMPO(e->r.xf_reg[i]);
    for (i = 0; i < GXESTADO_NTLUT; i++) {
        uint32_t c = e->tlut[i].cargada;
        CAMPO(e->tlut[i].dir);
        CAMPO(e->tlut[i].entradas);
        CAMPO(e->tlut[i].fmt);
        CAMPO(c);
        if (leer) e->tlut[i].cargada = (uint8_t)(c != 0);
    }
    {
        uint32_t v = e->tex_vista;
        CAMPO(v);
        if (leer) e->tex_vista = (uint8_t)v;
    }
#undef CAMPO
}

uint32_t estado_gx_guardar(const EstadoGx* e, uint8_t* out, uint32_t cap) {
    EstadoGx c = *e;
    if (cap < ESTADO_GX_TAM) return 0;
    out[0] = 'G', out[1] = 'X', out[2] = 'E', out[3] = 'S';
    out[4] = (uint8_t)(ESTADO_GX_VERSION >> 8), out[5] = (uint8_t)ESTADO_GX_VERSION;
    out[6] = 0, out[7] = (uint8_t)ESTADO_GX_CABECERA;
    pon32(out + 8, ESTADO_GX_TAM);
    carga(&c, out + ESTADO_GX_CABECERA, NULL);
    pon32(out + 12, suma(out + ESTADO_GX_CABECERA, ESTADO_GX_TAM - ESTADO_GX_CABECERA));
    return ESTADO_GX_TAM;
}

int estado_gx_cargar(EstadoGx* e, const uint8_t* in, uint32_t n) {
    EstadoGx c;
    uint32_t total;
    if (n < ESTADO_GX_CABECERA) return ESTADO_GX_ERR_CORTO;
    if (in[0] != 'G' || in[1] != 'X' || in[2] != 'E' || in[3] != 'S') return ESTADO_GX_ERR_MAGIA;
    if ((((uint32_t)in[4] << 8) | in[5]) != ESTADO_GX_VERSION) return ESTADO_GX_ERR_VERSION;
    total = lee32(in + 8);
    if ((((uint32_t)in[6] << 8) | in[7]) != ESTADO_GX_CABECERA || total != ESTADO_GX_TAM) return ESTADO_GX_ERR_TAM;
    if (n < total) return ESTADO_GX_ERR_CORTO;
    if (suma(in + ESTADO_GX_CABECERA, total - ESTADO_GX_CABECERA) != lee32(in + 12)) return ESTADO_GX_ERR_SUMA;
    memset(&c, 0, sizeof c);
    carga(&c, NULL, in + ESTADO_GX_CABECERA);
    *e = c;
    return ESTADO_GX_OK;
}

int estado_gx_igual(const EstadoGx* a, const EstadoGx* b) {
    unsigned i;
    if (memcmp(&a->r, &b->r, sizeof a->r) != 0 || a->tex_vista != b->tex_vista) return 0; /* GxRegFile: solo u32, sin relleno */
    for (i = 0; i < GXESTADO_NTLUT; i++)
        if (a->tlut[i].dir != b->tlut[i].dir || a->tlut[i].entradas != b->tlut[i].entradas || a->tlut[i].fmt != b->tlut[i].fmt ||
            a->tlut[i].cargada != b->tlut[i].cargada)
            return 0;
    return 1;
}
