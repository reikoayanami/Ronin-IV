/* RKO (07/11/26 08:12) — T7.19 (B): pruebas del estado de GX serializable (port/src/gfx/estado_gx.h; docs/f7/imagen.md §3.6), en C y sin datos
 * del juego ni aurora (todos los presets).
 *  1) El formato: tamaño, cabecera, BE fijo campo a campo (no depende del host), ida y vuelta, y los rechazos (magia, versión,
 *     tamaños, suma, corto).
 *  2) Bit a bit con FIFO sintética de varios frames (un «juego» que pone su estado de GX una vez y no lo reenvía: TLUT cargadas en un
 *     frame y usadas después, matrices que cambian a ratos, la máscara BP pendiente entre dos frames, LOAD_INDX, DL, copias, LOD
 *     corregido, VCD que cambia y vuelve) y con FIFO al azar (gxtrad_prueba.h). Para cada frame N de guardado:
 *       seguida:     un traductor, frames 0..M-1; la salida de los frames > N es la referencia;
 *       restaurada:  estado del frame N → bytes → bytes → traductor NUEVO → estado_gx_restaurar → frames N+1..M-1;
 *       resimulada:  lo mismo, pero N+1..N+K con gxtrad_analizar (sin salida), estado_gx_restaurar con el estado al que se llega y
 *                    los frames N+K+1..M-1 dibujados.
 *     La salida a aurora de esos frames tiene que ser IGUAL byte a byte, con los ids de textura y TLUT renumerados por orden de
 *     aparición (los ids los da el traductor por orden de primer uso: en un traductor nuevo son otros números para las mismas claves;
 *     la versión es el hash del contenido y no se toca). Además, el estado de aurora al empezar el frame N+1 (un modelo del
 *     procesador de órdenes de aurora: BP, CP, XF de lo que aurora guarda y las ranuras de TLUT) tiene que ser el mismo en la seguida
 *     tras los frames 0..N que en la restaurada tras la reemisión.
 *  3) El modo análisis: un traductor que solo analiza todos los frames deja, frame a frame, el mismo estado (estado_gx_tomar) y el mismo
 *     hash de la FIFO que el que dibuja.
 * Imprime el tamaño del estado y los tiempos de guardar, cargar + restaurar y analizar (informativos: no fallan). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#include "estado_gx.h"
#include "gxtrad_prueba.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint8_t* ram;
static GxMemView vista;

/* ---- sumidero: acumula la salida ---- */
typedef struct Salida {
    uint8_t* b;
    uint32_t n, cap;
} Salida;
static void sumidero(void* ud, const void* datos, uint32_t len) {
    Salida* s = (Salida*)ud;
    if (s->n + len > s->cap) {
        s->cap = (s->n + len) * 2u + 4096u;
        s->b = (uint8_t*)realloc(s->b, s->cap);
    }
    memcpy(s->b + s->n, datos, len);
    s->n += len;
}

static uint32_t rd32(const uint8_t* p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }
static uint64_t rd64(const uint8_t* p) { return ((uint64_t)rd32(p) << 32) | rd32(p + 4); }
static void wr32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;
}

/* ---- modelo del procesador de órdenes de aurora (lib/gx/command_processor.cpp y regs.cpp de 8e356df): lo que aurora guarda ---- */
typedef struct Modelo {
    GxRegFile r; /* BP (bpRegCache), CP y XF en el dialecto de aurora */
    uint64_t arr_p[16];
    uint32_t arr_tam[16];
    struct {
        uint64_t p;
        uint32_t fmt, n, ver, load0;
        uint8_t usada;
    } tlut[GXTRAD_NTLUT];
    uint32_t dibujos;
} Modelo;

/* zonas de XF que aurora guarda (copy_xf_data / handle_xf); las demás son huecos o la identidad que aurora sintetiza */
static int xf_guardada(uint32_t a) {
    return a < 0xF0u || (a >= 0x400u && a < 0x45Au) || (a >= 0x500u && a < 0x5F0u) || (a >= 0x600u && a < 0x680u) ||
           (a >= 0x1000u && a < 0x1000u + GXDEC_XF_REG);
}
static void xf_poner(Modelo* m, uint32_t a, uint32_t w) {
    if (!xf_guardada(a)) return;
    if (a < GXDEC_XF_MEM) m->r.xf_mem[a] = w;
    else m->r.xf_reg[a - 0x1000u] = w;
}

/* Ids renumerados por orden de aparición (clase 0 texturas, 1 TLUT) */
typedef struct Renum {
    uint32_t de[2][4096], n[2];
} Renum;
static uint32_t renum(Renum* rn, unsigned clase, uint32_t id) {
    uint32_t i;
    if (id == 0) return 0;
    for (i = 0; i < rn->n[clase]; i++)
        if (rn->de[clase][i] == id) return i + 1u;
    if (rn->n[clase] < 4096u) rn->de[clase][rn->n[clase]++] = id;
    return rn->n[clase];
}

/* Recorre la salida con las reglas de aurora y la aplica al modelo; con rn, renumera los ids EN b. 0 si se consume entera. */
static int recorrer(Modelo* m, uint8_t* b, uint32_t n, Renum* rn) {
    uint32_t pos = 0;
    while (pos < n) {
        uint8_t op = b[pos];
        uint32_t resto = n - pos;
        switch (op & 0xF8) {
        case 0x00:
            if (op != 0) return -1;
            pos += 1;
            break;
        case 0x08:
            if (op != 0x08 || resto < 6 || (b[pos + 1] >= 0xA0 && b[pos + 1] <= 0xAF)) return -2;
            m->r.cp[b[pos + 1]] = rd32(b + pos + 2);
            pos += 6;
            break;
        case 0x10: {
            uint32_t h, cnt, i;
            if (op != 0x10 || resto < 5) return -4;
            h = rd32(b + pos + 1);
            cnt = ((h >> 16) & 0xFFFFu) + 1u;
            if (cnt > 16 || resto < 5 + 4 * cnt) return -5;
            for (i = 0; i < cnt; i++) xf_poner(m, (h & 0xFFFFu) + i, rd32(b + pos + 5 + 4 * i));
            pos += 5 + 4 * cnt;
            break;
        }
        case 0x20: case 0x28: case 0x30: case 0x38: { /* LOAD_INDX: del array 12-15 que aurora tiene (puntero del host) */
            uint32_t w, k = 12u + ((op - 0x20u) >> 3), idx, cnt, dir, paso, i;
            if (resto < 5) return -7;
            w = rd32(b + pos + 1);
            idx = w >> 16, cnt = ((w >> 12) & 0xFu) + 1u, dir = w & 0xFFFu, paso = m->r.cp[0xB0 + k] & 0xFFu;
            if (m->arr_p[k] == 0 || (uint64_t)idx * paso + 4u * cnt > m->arr_tam[k]) return -8;
            for (i = 0; i < cnt; i++) xf_poner(m, dir + i, rd32((const uint8_t*)(uintptr_t)m->arr_p[k] + idx * paso + 4u * i));
            pos += 5;
            break;
        }
        case 0x40: return -9;
        case 0x48: pos += 1; break;
        case 0x50: {
            uint32_t sub, tam;
            if (resto < 3) return -10;
            sub = ((uint32_t)b[pos + 1] << 8) | b[pos + 2];
            if (sub >= 0x10 && sub <= 0x1F) tam = 13;
            else if (sub == 0x30) tam = 34;
            else if (sub == 0x31) tam = 23;
            else if (sub == 0x35) tam = 16;
            else if (sub == 0x36) tam = 13;
            else if (sub == 0x37) tam = 8;
            else return -11;
            if (resto < 3 + tam) return -12;
            if (sub >= 0x10 && sub <= 0x1F) {
                m->arr_p[sub & 15u] = rd64(b + pos + 3);
                m->arr_tam[sub & 15u] = rd32(b + pos + 11);
            } else if (sub == 0x30) {
                if (b[pos + 3] >= 8) return -14;
                if (rn) wr32(b + pos + 29, renum(rn, 0, rd32(b + pos + 29)));
            } else if (sub == 0x31) {
                unsigned s = b[pos + 3];
                if (s >= GXTRAD_NTLUT) return -13;
                m->tlut[s].p = rd64(b + pos + 4);
                m->tlut[s].fmt = rd32(b + pos + 12);
                m->tlut[s].n = ((uint32_t)b[pos + 16] << 8) | b[pos + 17];
                m->tlut[s].ver = rd32(b + pos + 22);
                m->tlut[s].usada = 1;
                if (rn) wr32(b + pos + 18, renum(rn, 1, rd32(b + pos + 18)));
            }
            pos += 3 + tam;
            break;
        }
        case 0x60: {
            uint32_t reg, v;
            if (op != 0x61 || resto < 5) return -15;
            reg = b[pos + 1], v = rd32(b + pos + 1) & 0xFFFFFFu;
            if (reg == 0xFE) return -16;
            if (reg == 0x52 && (v & (1u << 14))) return -17;
            m->r.bp[reg] = v;
            if (reg == 0x65 && (v & 0x3FFu) < GXTRAD_NTLUT) { /* bp_tlut_load */
                m->tlut[v & 0x3FFu].load0 = m->r.bp[0x64];
                m->tlut[v & 0x3FFu].n = ((v >> 10) & 0x3FFu) + 1u;
            }
            pos += 5;
            break;
        }
        default: {
            uint32_t nv, vsz;
            if (op < 0x80 || resto < 3) return -18;
            nv = ((uint32_t)b[pos + 1] << 8) | b[pos + 2];
            vsz = gxdec_vtx(&m->r, op & 7, NULL);
            if ((uint64_t)nv * vsz > resto - 3) return -21;
            pos += 3 + nv * vsz;
            m->dibujos++;
            break;
        }
        }
    }
    return 0;
}

/* Lo que aurora tiene al empezar un frame y pesa en él: BP salvo los disparadores (que no se reemiten: los usa la orden que los
 * escribe) y los mode1 (gxtrad los vuelve a emitir, corregidos, antes de cada LOAD_TEXOBJ: en todos los mapas vistos en el primer
 * dibujo de cada frame), CP, XF guardada y las ranuras de TLUT usadas (sin el id). Los arrays, no: se reemiten en el primer dibujo. */
static int bp_cuenta(unsigned reg) {
    if ((reg >= 0x44 && reg <= 0x48) || reg == 0x52 || (reg >= 0x60 && reg <= 0x67 && reg != 0x64) || reg == 0xFE) return 0;
    if ((reg >= 0x84 && reg <= 0x87) || (reg >= 0xA4 && reg <= 0xA7)) return 0;
    return 1;
}
static int modelo_igual(const Modelo* a, const Modelo* b, const char* nombre) {
    unsigned i;
    for (i = 0; i < 256; i++)
        if (bp_cuenta(i) && a->r.bp[i] != b->r.bp[i]) {
            fprintf(stderr, "  %s: BP %02x %06x frente a %06x\n", nombre, i, a->r.bp[i], b->r.bp[i]);
            return 0;
        }
    for (i = 0; i < 256; i++)
        if (a->r.cp[i] != b->r.cp[i]) {
            fprintf(stderr, "  %s: CP %02x %08x frente a %08x\n", nombre, i, a->r.cp[i], b->r.cp[i]);
            return 0;
        }
    for (i = 0; i < GXDEC_XF_MEM; i++)
        if (a->r.xf_mem[i] != b->r.xf_mem[i]) {
            fprintf(stderr, "  %s: XF %03x %08x frente a %08x\n", nombre, i, a->r.xf_mem[i], b->r.xf_mem[i]);
            return 0;
        }
    for (i = 0; i < GXDEC_XF_REG; i++)
        if (a->r.xf_reg[i] != b->r.xf_reg[i]) {
            /* el origen del viewport con el viewport sin poner (ancho y alto 0 en los dos): restaurar lo emite con el −2,0 de
             * xf_aurora y la seguida no lo ha escrito nunca. Con ancho y alto 0 aurora no dibuja nada en ninguno de los dos, y el
             * juego siempre lo pone (GXInit escribe todos los registros): solo pasa en el fuzz */
            if ((i == 0x1D || i == 0x1E) && a->r.xf_reg[0x1A] == 0 && a->r.xf_reg[0x1B] == 0 && b->r.xf_reg[0x1A] == 0 &&
                b->r.xf_reg[0x1B] == 0)
                continue;
            fprintf(stderr, "  %s: XF %04x %08x frente a %08x\n", nombre, 0x1000u + i, a->r.xf_reg[i], b->r.xf_reg[i]);
            return 0;
        }
    for (i = 0; i < GXTRAD_NTLUT; i++)
        if (a->tlut[i].usada != b->tlut[i].usada || a->tlut[i].p != b->tlut[i].p || a->tlut[i].fmt != b->tlut[i].fmt ||
            a->tlut[i].n != b->tlut[i].n || a->tlut[i].ver != b->tlut[i].ver || a->tlut[i].load0 != b->tlut[i].load0) {
            fprintf(stderr, "  %s: TLUT %u distinta\n", nombre, i);
            return 0;
        }
    return 1;
}

/* ---- el «juego» sintético: frame k (la RAM que el juego tiene en el frame k solo depende de k) ---- */
#define J_FRAMES 14u
#define J_POS2 0x1200u  /* POS directo (frame 9) */
#define J_TEXC4 0x5100u /* C4 8×8 (32 bytes) en el mapa 1, misma paleta que el mapa 5 con otro formato */
#define J_TLUT2 0x6200u /* TLUT de la ranura 17 (256 entradas) */
#define J_TEXC2 0x5200u /* C8 8×4 con la ranura 17, en el mapa 2 */

static void j_ram(uint8_t* r, uint32_t k) {
    uint32_t i;
    for (i = 0; i < 16u * 6u; i += 2) { /* 16 posiciones s16 XYZ que se mueven */
        uint32_t v = (i * 7u + k * 3u) & 0xFFFFu;
        r[PR_POS + i] = (uint8_t)(v >> 8), r[PR_POS + i + 1] = (uint8_t)v;
    }
    for (i = 0; i < 448u; i++) r[PR_TEX + i] = (uint8_t)(i * 13u + k / 2u); /* la textura cambia cada 2 frames (con sus mips) */
    for (i = 0; i < 16u; i++) r[PR_CLR + i] = (uint8_t)(0x40u + i + k);
    for (i = 0; i < 4u * 48u; i += 4) pr_ram32(r, PR_MTX + i, 0x3F800000u + i * 0x100u + k);
}

static void j_frame(PrFifo* f, uint8_t* r, uint32_t k) {
    uint32_t i, w[16];
    PrFifo dl;
    f->n = 0;
    j_ram(r, k);
    if (k == 3) pr_bp(f, 0x41, 0x0004A3u); /* la máscara que dejó pendiente el frame 2: solo cambia el byte bajo */
    if (k == 0) {
        pr_cp(f, 0x50, (3u << 9) | (2u << 13)); /* POS idx16, CLR0 idx8 */
        pr_cp(f, 0x60, 1u);                     /* TEX0 directo */
        pr_cp(f, 0x70, 1u | (3u << 1) | (1u << 13) | (5u << 14) | (1u << 21) | (4u << 22));
        pr_cp(f, 0x71, 0u);
        pr_cp(f, 0xA0, 0x80000000u | PR_POS), pr_cp(f, 0xB0, 6);
        pr_cp(f, 0xA2, PR_CLR), pr_cp(f, 0xB2, 4);
        pr_cp(f, 0xAC, PR_MTX), pr_cp(f, 0xBC, 48);
        /* mapa 0 RGBA8 8×8; mapa 5 C8 8×4 con la TLUT de la ranura 3 (IA8); mapa 1 C4 con la misma ranura en RGB565 */
        pr_bp(f, 0x80, (4u << 5) | 0x10u), pr_bp(f, 0x84, 0), pr_bp(f, 0x88, 7u | (7u << 10) | (6u << 20));
        pr_bp(f, 0x94, PR_TEX >> 5);
        pr_bp(f, 0x64, PR_TLUT >> 5), pr_bp(f, 0x65, (0x200u + 16u * 3u) | (16u << 10));
        pr_bp(f, 0xA1, (4u << 5)), pr_bp(f, 0xA5, 0), pr_bp(f, 0xA9, 7u | (3u << 10) | (9u << 20));
        pr_bp(f, 0xB5, PR_TEXC >> 5), pr_bp(f, 0xB9, (0x200u + 16u * 3u) | (0u << 10));
        pr_bp(f, 0x81, 0), pr_bp(f, 0x85, 0), pr_bp(f, 0x89, 7u | (7u << 10) | (8u << 20));
        pr_bp(f, 0x95, J_TEXC4 >> 5), pr_bp(f, 0x99, (0x200u + 16u * 3u) | (1u << 10));
        /* proyección, viewport, matrices, luz, TEV, scissor, genmode */
        for (i = 0; i < 7; i++) w[i] = 0x3F000000u + i;
        pr_xf(f, 0x1020, 7, w);
        for (i = 0; i < 6; i++) w[i] = 0x43A00000u + i * 0x10000u;
        pr_xf(f, 0x101A, 6, w);
        pr_xf(f, 0x000, 12, NULL), pr_xf(f, 0x00C, 12, NULL), pr_xf(f, 0x078, 8, NULL), pr_xf(f, 0x400, 9, NULL);
        pr_xf(f, 0x600, 16, NULL), pr_xf(f, 0x500, 12, NULL), pr_xf(f, 0x1008, 2, NULL), pr_xf(f, 0x1040, 2, NULL);
        pr_bp(f, 0x00, (1u << 4) | (1u << 10)), pr_bp(f, 0x28, 0x0003C0u), pr_bp(f, 0xC0, 0x08FAFFu), pr_bp(f, 0xC1, 0x08FFF0u);
        pr_bp(f, 0x20, 342u | (342u << 12)), pr_bp(f, 0x21, (342u + 479u) | ((342u + 639u) << 12)), pr_bp(f, 0x59, 0x02ACABu);
        pr_bp(f, 0x40, 0x17u), pr_bp(f, 0x41, 0x0004BCu), pr_bp(f, 0x42, 0x000040u), pr_bp(f, 0x43, 0);
        pr_bp(f, 0x4F, 0x00FF20u), pr_bp(f, 0x50, 0x004080u);
    }
    if (k == 4) { /* TLUT nueva en la ranura grande 17 y el mapa 2 con ella (RGB5A3) */
        pr_bp(f, 0x64, J_TLUT2 >> 5), pr_bp(f, 0x65, (0x300u + 64u) | (16u << 10));
        pr_bp(f, 0x82, 0), pr_bp(f, 0x86, 0), pr_bp(f, 0x8A, 7u | (3u << 10) | (9u << 20));
        pr_bp(f, 0x96, J_TEXC2 >> 5), pr_bp(f, 0x9A, (0x300u + 64u) | (2u << 10));
    }
    if (k == 7) pr_bp(f, 0x80, (6u << 5) | 0x10u), pr_bp(f, 0x84, 0xFF20u); /* LIN_MIP_LIN y max_lod de más: se corrige */
    if (k % 3u == 0) { /* matriz 0 nueva cada 3 frames */
        for (i = 0; i < 12; i++) w[i] = 0x3F800000u + k * 0x1000u + i;
        pr_xf(f, 0x000, 12, w);
    }
    if (k % 3u == 1) pr_indx(f, 0, k % 4u, 12, 0x0C); /* matriz 1 desde la RAM */
    if (k == 5) pr_xf(f, 0x101C, 2, NULL);           /* un trozo del viewport: gxtrad lo reemite entero */
    if (k == 11) pr_bp(f, 0x00, (1u << 4) | (2u << 10)), pr_bp(f, 0xC2, 0x08F8FFu), pr_bp(f, 0x28, 0x03C3C0u);
    if (k == 9) pr_cp(f, 0x50, 1u << 9), pr_cp(f, 0xA0, J_POS2); /* POS directo un frame (la base que no sirve, sin uso) */
    if (k == 10) pr_cp(f, 0x50, (3u << 9) | (2u << 13)), pr_cp(f, 0xA0, 0x80000000u | PR_POS);
    /* dibujos: triángulos indexados (VAT 0) o directos (VAT 0 en el frame 9) y una tira directa con VAT 1 */
    if (k == 9) {
        pr_dib(f, 0x90, 0, 3);
        for (i = 0; i < 3; i++) pr16(f, i), pr16(f, i + k), pr16(f, 7), pr32(f, 0x3F000000u), pr32(f, 0x3E800000u);
    } else {
        pr_dib(f, 0x90, 0, 6);
        for (i = 0; i < 6; i++) pr16(f, (i * 5u + k) % 16u), pr8(f, i % 4u), pr32(f, 0x3F000000u + i), pr32(f, 0x3E800000u);
    }
    pr_cp(f, 0x50, 1u << 9), pr_cp(f, 0x60, 0);
    pr_dib(f, 0x98, 1, 4), pr32(f, 0x01020304u + k), pr32(f, 0x05060708u);
    pr_cp(f, 0x50, k == 9 ? 1u << 9 : (3u << 9) | (2u << 13)), pr_cp(f, 0x60, 1u);
    /* DL en la RAM */
    dl.n = 0;
    pr_bp(&dl, 0x42, 0x000040u);
    pr_dib(&dl, 0xB8, 1, 2), pr32(&dl, 0x51525354u);
    while (dl.n % 32u) pr8(&dl, 0);
    memcpy(r + PR_DL, dl.b, dl.n);
    pr_cp(f, 0x50, 1u << 9), pr_cp(f, 0x60, 0);
    pr_calldl(f, 0x80000000u | PR_DL, dl.n);
    pr_cp(f, 0x50, k == 9 ? 1u << 9 : (3u << 9) | (2u << 13)), pr_cp(f, 0x60, 1u);
    /* copia a textura y copia de pantalla */
    pr_bp(f, 0x49, 0), pr_bp(f, 0x4A, 63u | (31u << 10)), pr_bp(f, 0x4D, 8), pr_bp(f, 0x4B, PR_COPIA >> 5);
    pr_bp(f, 0x52, (6u << 4) | (2u << 15) | (1u << 9) | (1u << 11));
    pr_bp(f, 0x52, (1u << 14) | (1u << 11));
    if (k == 2) pr_bp(f, 0xFE, 0x0000FFu); /* máscara pendiente al cerrar el frame (va en el estado: bp_mascara) */
}

/* frames del fuzz: FIFO al azar con semilla por frame, sobre la RAM de patrón */
static void z_frame(PrFifo* f, uint8_t* r, uint32_t k) {
    uint64_t s = UINT64_C(0x9E3779B97F4A7C15) * (k + 1u);
    pr_ram_llenar(r);
    pr_fifo_azar(f, &s, 120);
}

typedef void (*FrameFn)(PrFifo* f, uint8_t* r, uint32_t k);

static PrFifo fifos[J_FRAMES];

/* Compara la salida de a desde a0 con la de b desde b0, tras renumerar los ids en copias. Cada flujo se recorre entero con el modelo
 * (lo de antes del corte, sin renumerar: el VCD y los VAT que valen al empezar la ventana vienen de ahí) y la ventana, renumerada. */
static int salidas_iguales(const Salida* a, uint32_t a0, const Salida* b, uint32_t b0, const char* nombre) {
    static Modelo ma, mb;
    static Renum ra, rb;
    uint32_t na = a->n - a0, nb = b->n - b0, i;
    uint8_t *ca = (uint8_t*)malloc(a->n + 1u), *cb = (uint8_t*)malloc(b->n + 1u);
    int ok;
    memcpy(ca, a->b, a->n), memcpy(cb, b->b, b->n);
    memset(&ra, 0, sizeof ra), memset(&rb, 0, sizeof rb), memset(&ma, 0, sizeof ma), memset(&mb, 0, sizeof mb);
    ok = recorrer(&ma, ca, a0, NULL) == 0 && recorrer(&ma, ca + a0, na, &ra) == 0;
    ok = recorrer(&mb, cb, b0, NULL) == 0 && recorrer(&mb, cb + b0, nb, &rb) == 0 && ok;
    if (!ok) fprintf(stderr, "  %s: una salida no se recorre con las reglas de aurora\n", nombre);
    for (i = 0; i < na && i < nb && ca[a0 + i] == cb[b0 + i]; i++) {}
    if (na != nb || i != na) {
        fprintf(stderr, "  %s: la salida difiere en el byte %u (%u frente a %u bytes)\n", nombre, i, na, nb);
        ok = 0;
    }
    free(ca), free(cb);
    return ok;
}

static void prueba_bit_a_bit(const char* nombre, FrameFn fn, uint32_t nframes, const uint32_t* ns, unsigned nn,
                             const uint32_t* ks, unsigned nk) {
    static GxTrad seg, an, res;
    static Modelo mseg, mres;
    Salida sseg = {0}, sres = {0};
    uint32_t ini[J_FRAMES + 1], k, frames_ok = 0, casos = 0;
    uint8_t bytes[ESTADO_GX_TAM];
    unsigned in, ik;
    EstadoGx e_seg, e_an;

    /* las FIFO de los frames (la RAM de cada frame se rehace con fn) */
    for (k = 0; k < nframes; k++) fn(&fifos[k], ram, k);
    for (in = 0; in < nn; in++) {
        const uint32_t N = ns[in];
        int rc_seg;
        /* seguida, con el traductor de análisis al lado */
        sseg.n = 0;
        memset(&mseg, 0, sizeof mseg);
        gxtrad_iniciar(&seg, sumidero, &sseg);
        gxtrad_iniciar(&an, NULL, NULL);
        for (k = 0; k < nframes; k++) {
            fn(&fifos[k], ram, k);
            ini[k] = sseg.n;
            rc_seg = gxtrad_frame(&seg, fifos[k].b, fifos[k].n, &vista);
            gxtrad_analizar(&an, fifos[k].b, fifos[k].n, &vista);
            /* el modelo de aurora, frame a frame: un LOAD_INDX lee la RAM del frame, como aurora al procesarlo */
            if (k <= N) CHECK(recorrer(&mseg, sseg.b + ini[k], sseg.n - ini[k], NULL) == 0);
            estado_gx_tomar(&seg.es, &e_seg);
            estado_gx_tomar(&an.es, &e_an);
            if (in == 0) { /* 3) análisis = dibujo, frame a frame (una vez por escenario) */
                CHECK(estado_gx_igual(&e_seg, &e_an));
                CHECK(seg.es.dec.hash == an.es.dec.hash && seg.es.rc == an.es.rc && seg.es.fin_frame == an.es.fin_frame);
                if (estado_gx_igual(&e_seg, &e_an)) frames_ok++;
            }
            if (k == N) {
                uint32_t nb = estado_gx_guardar(&e_seg, bytes, sizeof bytes);
                CHECK(nb == ESTADO_GX_TAM);
            }
            (void)rc_seg;
        }
        ini[nframes] = sseg.n;
        for (ik = 0; ik < nk; ik++) {
            const uint32_t K = ks[ik];
            EstadoGx e;
            char nom[96];
            if (N + K + 1u >= nframes) continue;
            casos++;
            snprintf(nom, sizeof nom, "%s N=%u K=%u", nombre, N, K);
            /* restaurada (K = 0) o resimulada: traductor nuevo y estado desde los bytes */
            sres.n = 0;
            gxtrad_iniciar(&res, sumidero, &sres);
            fn(&fifos[N], ram, N); /* la RAM del frame N (la del juego restaurado) */
            if (K == 0) {
                CHECK(estado_gx_cargar(&e, bytes, sizeof bytes) == ESTADO_GX_OK);
                estado_gx_restaurar(&res, &e, &vista);
                memset(&mres, 0, sizeof mres);
                CHECK(recorrer(&mres, sres.b, sres.n, NULL) == 0);
                if (!modelo_igual(&mseg, &mres, nom)) CHECK(!"estado de aurora al empezar N+1");
            } else {
                EstadoGx e2;
                CHECK(estado_gx_cargar(&e, bytes, sizeof bytes) == ESTADO_GX_OK);
                estado_gx_poner(&res.es, &e);
                for (k = N + 1u; k <= N + K; k++) {
                    fn(&fifos[k], ram, k);
                    gxtrad_analizar(&res, fifos[k].b, fifos[k].n, &vista);
                }
                CHECK(sres.n == 0); /* el análisis no saca nada */
                estado_gx_tomar(&res.es, &e2);
                estado_gx_restaurar(&res, &e2, &vista);
            }
            {
                const uint32_t r0 = sres.n;
                for (k = N + K + 1u; k < nframes; k++) {
                    fn(&fifos[k], ram, k);
                    gxtrad_frame(&res, fifos[k].b, fifos[k].n, &vista);
                }
                if (!salidas_iguales(&sseg, ini[N + K + 1u], &sres, r0, nom)) CHECK(!"salida de los frames tras restaurar");
                estado_gx_tomar(&res.es, &e);
                CHECK(estado_gx_igual(&e, &e_seg)); /* y el estado del último frame */
            }
            gxtrad_cerrar(&res);
        }
        gxtrad_cerrar(&seg);
        gxtrad_cerrar(&an);
    }
    printf("%s: %u frames; análisis = dibujo en %u/%u; %u casos de restaurar/resimular\n", nombre, nframes, frames_ok, nframes,
           casos);
    free(sseg.b), free(sres.b);
}

/* ---- 1) el formato ---- */
static void prueba_formato(void) {
    static EstadoGx e, f;
    static uint8_t b[ESTADO_GX_TAM + 8];
    uint32_t i, x = 0x2468ACE1u;
    memset(&e, 0, sizeof e);
    for (i = 0; i < 256; i++) e.r.bp[i] = (x = x * 1664525u + 1013904223u) & 0xFFFFFFu, e.r.cp[i] = x ^ 0x5A5A5A5Au;
    for (i = 0; i < GXDEC_XF_MEM; i++) e.r.xf_mem[i] = (x = x * 1664525u + 1013904223u);
    for (i = 0; i < GXDEC_XF_REG; i++) e.r.xf_reg[i] = (x = x * 1664525u + 1013904223u);
    e.r.bp_mascara = 0x00FF00u;
    for (i = 0; i < GXTRAD_NTLUT; i++) e.tlut[i].dir = i * 0x200u, e.tlut[i].entradas = 16u * i, e.tlut[i].fmt = i % 3u, e.tlut[i].cargada = (uint8_t)(i & 1u);
    e.tex_vista = 0xA5;
    CHECK(ESTADO_GX_TAM == 9400u);
    CHECK(estado_gx_guardar(&e, b, ESTADO_GX_TAM - 1u) == 0);
    CHECK(estado_gx_guardar(&e, b, sizeof b) == ESTADO_GX_TAM);
    /* BE fijo, sin depender del host: cabecera y unos cuantos campos en su sitio */
    CHECK(memcmp(b, "GXES\0\1\0\x10", 8) == 0);
    CHECK(rd32(b + 8) == 9400u);
    CHECK(rd32(b + 16) == e.r.bp[0] && rd32(b + 16 + 4 * 255) == e.r.bp[255]);
    CHECK(rd32(b + 16 + 4 * 256) == 0x00FF00u);
    CHECK(rd32(b + 16 + 4 * 257) == e.r.cp[0]);
    CHECK(rd32(b + 16 + 4 * (513 + GXDEC_XF_MEM)) == e.r.xf_reg[0]);
    CHECK(rd32(b + 16 + 4 * (513 + GXDEC_XF_MEM + GXDEC_XF_REG + 4 * 3)) == 0x600u);     /* tlut[3].dir */
    CHECK(rd32(b + 16 + 4 * (513 + GXDEC_XF_MEM + GXDEC_XF_REG + 4 * 3 + 3)) == 1u);    /* tlut[3].cargada */
    CHECK(rd32(b + ESTADO_GX_TAM - 4) == 0xA5u);
    memset(&f, 0x55, sizeof f);
    CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_OK && estado_gx_igual(&e, &f));
    /* rechazos (y f no cambia) */
    {
        EstadoGx g = f;
        b[0] ^= 1;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_ERR_MAGIA);
        b[0] ^= 1;
        b[5] = 2;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_ERR_VERSION);
        b[5] = 1;
        b[11] ^= 4;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_ERR_TAM);
        b[11] ^= 4;
        b[7] = 20;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_ERR_TAM);
        b[7] = 16;
        b[5000] ^= 0x80;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_ERR_SUMA);
        b[5000] ^= 0x80;
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM - 1u) == ESTADO_GX_ERR_CORTO);
        CHECK(estado_gx_cargar(&f, b, 10) == ESTADO_GX_ERR_CORTO);
        CHECK(estado_gx_igual(&f, &g));
        CHECK(estado_gx_cargar(&f, b, ESTADO_GX_TAM) == ESTADO_GX_OK);
    }
    printf("formato: versión %u, %u bytes (cabecera %u + %u palabras BE)\n", ESTADO_GX_VERSION, ESTADO_GX_TAM, ESTADO_GX_CABECERA,
           ESTADO_GX_PALABRAS);
}

/* tiempos informativos (clock(): C99), con repeticiones: tomar + guardar, cargar + restaurar (reemitir), analizar y traducir un
 * frame sintético. No fallan: las cifras con datos reales salen de dffview (--estado-*) */
static void tiempos(void) {
    static GxTrad t;
    static uint8_t b[ESTADO_GX_TAM];
    Salida s = {0};
    EstadoGx e;
    const int REP = 2000;
    clock_t c0;
    double g, r, a, d;
    uint32_t nres;
    int i;
    uint32_t k;
    pr_ram_llenar(ram);
    for (k = 0; k < J_FRAMES; k++) j_frame(&fifos[k], ram, k);
    gxtrad_iniciar(&t, sumidero, &s);
    for (k = 0; k < J_FRAMES; k++) gxtrad_frame(&t, fifos[k].b, fifos[k].n, &vista);
    c0 = clock();
    for (i = 0; i < REP; i++) estado_gx_tomar(&t.es, &e), estado_gx_guardar(&e, b, sizeof b);
    g = (double)(clock() - c0) / CLOCKS_PER_SEC / REP;
    c0 = clock();
    for (i = 0; i < REP; i++) s.n = 0, estado_gx_cargar(&e, b, sizeof b), estado_gx_restaurar(&t, &e, &vista);
    r = (double)(clock() - c0) / CLOCKS_PER_SEC / REP;
    nres = s.n;
    c0 = clock();
    for (i = 0; i < REP; i++) gxtrad_analizar(&t, fifos[i % J_FRAMES].b, fifos[i % J_FRAMES].n, &vista);
    a = (double)(clock() - c0) / CLOCKS_PER_SEC / REP;
    c0 = clock();
    for (i = 0; i < REP; i++) s.n = 0, gxtrad_frame(&t, fifos[i % J_FRAMES].b, fifos[i % J_FRAMES].n, &vista);
    d = (double)(clock() - c0) / CLOCKS_PER_SEC / REP;
    printf("tiempos (informativos, frame sintético de ~%u bytes): tomar+guardar %.2f µs; cargar+restaurar %.2f µs (%u bytes a "
           "aurora); analizar %.2f µs; traducir %.2f µs\n",
           fifos[1].n, g * 1e6, r * 1e6, nres, a * 1e6, d * 1e6);
    gxtrad_cerrar(&t);
    free(s.b);
}

int main(void) {
    static const uint32_t ns_j[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10}, ks_j[] = {0, 1, 2, 3};
    static const uint32_t ns_z[] = {0, 2, 4, 7, 9}, ks_z[] = {0, 1, 2};
    (void)pr_fifo_completa, (void)pr_bytes, (void)pr64; /* de gxtrad_prueba.h, que aquí no se usan */
    ram = (uint8_t*)malloc(PR_RAM_TAM);
    vista.base = ram;
    vista.size = PR_RAM_TAM;
    pr_ram_llenar(ram);
    prueba_formato();
    prueba_bit_a_bit("sintética", j_frame, J_FRAMES, ns_j, sizeof ns_j / sizeof ns_j[0], ks_j, sizeof ks_j / sizeof ks_j[0]);
    pr_ram_llenar(ram);
    prueba_bit_a_bit("fuzz", z_frame, 12, ns_z, sizeof ns_z / sizeof ns_z[0], ks_z, sizeof ks_z / sizeof ks_z[0]);
    tiempos();
    free(ram);
    if (fallos) {
        fprintf(stderr, "test_estado_gx: %d fallos\n", fallos);
        return 1;
    }
    printf("test_estado_gx: OK\n");
    return 0;
}
