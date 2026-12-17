/* RKO (23/10/26 17:24) — T7.5: pruebas del traductor a aurora (port/src/gfx/gxtrad.h), en C y sin aurora (preset linux-gcc).
 * La FIFO completa de gxtrad_prueba.h, traducida y comparada byte a byte con lo esperado escrito a mano: arrays con su tamaño
 * exacto y el puntero del host, ids de textura estables y versión que cambia con el contenido, ranuras de TLUT, copias, la
 * copia de pantalla quitada, las XF y los VAT reescritos y el resto idéntico. Después: casos sueltos (tamaño que solo crece,
 * paso menor que el elemento, recorte a la vista, textura fuera, TLUT grande y sin ranura, copias de intensidad y de Z, error
 * de gxdec a mitad), gxtrad_restaurar, y un fuzz determinista cuya salida se recorre con las reglas de aurora (cuenta de XF de
 * 16 bits, opcode & 0xF8, tamaños de las subórdenes) y tiene que consumirse entera, sin órdenes que aurora no admita.
 * Con un argumento (carpeta), lo mismo con cada caso del corpus de tools/gxfifo/corpus.py (lo genera tests/gxtrad.cmake). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxtrad.h"
#include "gxtrad_prueba.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint8_t* ram;
static GxMemView vista;
static PrFifo fifo, esp;

/* ---- sumidero: acumula la salida ---- */
static uint8_t* sal_b;
static uint32_t sal_n, sal_cap, sal_llamadas;
static void sumidero(void* ud, const void* datos, uint32_t len) {
    (void)ud;
    if (sal_n + len > sal_cap) {
        sal_cap = (sal_n + len) * 2u;
        sal_b = (uint8_t*)realloc(sal_b, sal_cap);
    }
    memcpy(sal_b + sal_n, datos, len);
    sal_n += len;
    sal_llamadas++;
}

static uint64_t P(uint32_t fis) { return (uint64_t)(uintptr_t)(ram + fis); }

/* ---- lo esperado en el dialecto de aurora ---- */
static void au(PrFifo* f, uint32_t sub) { pr8(f, 0x50), pr16(f, sub); }
static void au_array(PrFifo* f, uint32_t i, uint64_t p, uint32_t tam) { au(f, 0x10 | i), pr64(f, p), pr32(f, tam), pr8(f, 0); }
static void au_tex(PrFifo* f, uint32_t m, uint64_t p, uint32_t w, uint32_t h, uint32_t fmt, uint32_t tlut, uint32_t mip,
                   uint32_t id, uint32_t ver) {
    au(f, 0x30), pr8(f, m), pr64(f, p), pr32(f, w), pr32(f, h), pr32(f, fmt), pr32(f, tlut), pr8(f, mip), pr32(f, id), pr32(f, ver);
}
static void au_tlut(PrFifo* f, uint32_t s, uint64_t p, uint32_t fmt, uint32_t n, uint32_t id, uint32_t ver) {
    au(f, 0x31), pr8(f, s), pr64(f, p), pr32(f, fmt), pr16(f, n), pr32(f, id), pr32(f, ver);
}
static void xf_esp(PrFifo* f, uint32_t dir, uint32_t n, const uint32_t* w) { pr_xf(f, dir, n, w); }

static void comparar(const char* nombre, const PrFifo* e) {
    uint32_t i, n = e->n < sal_n ? e->n : sal_n;
    for (i = 0; i < n && e->b[i] == sal_b[i]; i++) {}
    if (i == n && e->n == sal_n) return;
    fallos++;
    fprintf(stderr, "FALLO %s: la salida difiere en el byte %u (esperado %u bytes, salida %u)\n", nombre, i, e->n, sal_n);
    {
        uint32_t j, ini = i > 16 ? i - 16 : 0;
        fprintf(stderr, "  esperado:");
        for (j = ini; j < e->n && j < i + 24; j++) fprintf(stderr, "%s%02x", j == i ? " [" : " ", e->b[j]);
        fprintf(stderr, "\n  salida:  ");
        for (j = ini; j < sal_n && j < i + 24; j++) fprintf(stderr, "%s%02x", j == i ? " [" : " ", sal_b[j]);
        fprintf(stderr, "\n");
    }
}

static void traducir(GxTrad* t, const PrFifo* f, int rc_esp) {
    int rc;
    sal_n = 0;
    rc = gxtrad_frame(t, f->b, f->n, &vista);
    if (rc != rc_esp) fprintf(stderr, "  rc = %d (esperado %d)\n", rc, rc_esp);
    CHECK(rc == rc_esp);
}

/* ---- la FIFO completa, frame 1 y frame 2 ---- */
static void prueba_completa(void) {
    static const uint32_t w4[4] = {0x3F800000u, 0x40000000u, 0x40400000u, 0x40800000u};
    GxTrad t;
    uint32_t w[16], i, v_tex, v_texc, v_tlut, v_tex2;
    PrFifo dl;

    pr_ram_llenar(ram);
    pr_fifo_completa(&fifo, ram);
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    traducir(&t, &fifo, GXDEC_OK);

    v_tex = gxtrad_hash(ram + PR_TEX, 256);
    v_texc = gxtrad_hash(ram + PR_TEXC, 64); /* C8 8×4 con dos niveles: 32 + 32 */
    v_tlut = gxtrad_hash(ram + PR_TLUT, 512);
    esp.n = 0;
    pr_cp(&esp, 0x50, (3u << 9) | (2u << 13));
    pr_cp(&esp, 0x60, 1u);
    pr_cp(&esp, 0x70, 1u | (3u << 1) | (1u << 13) | (5u << 14) | (1u << 21) | (4u << 22));
    pr_cp(&esp, 0x71, 5u << 14); /* sin el bit 31 (NBT3 sin NBT) y color 7 → 5 */
    pr_cp(&esp, 0xB0, 6);
    pr_cp(&esp, 0xB2, 4);
    pr_bp(&esp, 0x80, (4u << 5) | 0x10u);
    pr_bp(&esp, 0x84, 0);
    pr_bp(&esp, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(&esp, 0x94, PR_TEX >> 5);
    pr_bp(&esp, 0x64, PR_TLUT >> 5);
    pr_bp(&esp, 0x65, 3u | (255u << 10));
    au_tlut(&esp, 3, P(PR_TLUT), 0, 256, 1, v_tlut);
    pr_bp(&esp, 0xA1, (6u << 5) | (32u << 9));
    pr_bp(&esp, 0xA5, 16u << 8);
    pr_bp(&esp, 0xA9, 7u | (3u << 10) | (9u << 20));
    pr_bp(&esp, 0xB5, PR_TEXC >> 5);
    pr_bp(&esp, 0xB9, (0x200u + 16u * 3u) | (2u << 10));
    au_array(&esp, 0, P(PR_POS), 6 * 6);
    au_array(&esp, 2, P(PR_CLR), 4 * 4);
    au_tex(&esp, 0, P(PR_TEX), 8, 8, 6, 0, 0, 1, v_tex);
    au_tlut(&esp, 3, P(PR_TLUT), 2, 256, 2, v_tlut); /* el formato de la paleta llega con la textura */
    au_tex(&esp, 5, P(PR_TEXC), 8, 4, 9, 3, 1, 2, v_texc);
    pr_dib(&esp, 0x90, 0, 3);
    for (i = 0; i < 3; i++) {
        pr16(&esp, i == 1 ? 5 : i), pr8(&esp, i == 2 ? 3 : 1);
        pr32(&esp, 0x3F000000u), pr32(&esp, 0x3E800000u);
    }
    pr_bp(&esp, 0x41, 0xABCDEFu);
    pr_bp(&esp, 0x41, 0xABCD56u); /* máscara plegada */
    memset(w, 0, sizeof w);
    memcpy(w + 3, w4, sizeof w4);
    xf_esp(&esp, 0, 12, w);
    for (i = 0; i < 16; i++) w[i] = 0x3F800000u + i;
    xf_esp(&esp, 0x6C, 12, w);
    memset(w + 4, 0, 8 * sizeof w[0]);
    w[0] = 0x3F80000Cu, w[1] = 0x3F80000Du, w[2] = 0x3F80000Eu, w[3] = 0x3F80000Fu;
    xf_esp(&esp, 0x78, 12, w);
    memset(w, 0, sizeof w);
    w[2] = w4[0], w[3] = 0x00000000u, w[4] = 0xC0000000u; /* RKO (24/10/26 19:52) — T7.10 (B): 0x101D/0x101E (origen) = 2,0 − 2,0 y 0 − 2,0 (xf_aurora en gxtrad.c) */
    xf_esp(&esp, 0x101A, 6, w);
    w[0] = 1, w[1] = 0;
    xf_esp(&esp, 0x1008, 2, w);
    for (i = 0; i < 16; i++) w[i] = 0x3F800000u + i;
    xf_esp(&esp, 0x604, 12, w);
    xf_esp(&esp, 0x610, 2, w + 12);
    pr_cp(&esp, 0xBC, 48);
    au_array(&esp, 12, P(PR_MTX), 2 * 48 + 48);
    pr_indx(&esp, 0, 2, 12, 0x0C);
    memset(w, 0, sizeof w);
    for (i = 0; i < 4; i++) w[3 + i] = 0x3F800000u + 48u + 4u * i;
    xf_esp(&esp, 0, 12, w);
    pr_cp(&esp, 0x50, 1u << 9);
    pr_cp(&esp, 0x60, 0);
    pr_dib(&esp, 0x80, 1, 4), pr32(&esp, 0x01020304u), pr32(&esp, 0x05060708u);
    pr_dib(&esp, 0x80, 1, 4), pr32(&esp, 0x11121314u), pr32(&esp, 0x15161718u);
    pr_dib(&esp, 0x90, 1, 3), pr32(&esp, 0x41424344u), pr16(&esp, 0x4546);
    pr8(&esp, 0x48);
    dl.n = 0;
    pr_bp(&dl, 0x42, 0x000123u);
    pr_dib(&dl, 0xB8, 1, 2), pr32(&dl, 0x51525354u);
    while (dl.n % 32u) pr8(&dl, 0);
    pr_bytes(&esp, dl.b, dl.n);
    pr_bp(&esp, 0x49, 16u | (8u << 10));
    pr_bp(&esp, 0x4A, 63u | (31u << 10));
    pr_bp(&esp, 0x4D, 8);
    pr_bp(&esp, 0x4B, PR_COPIA >> 5);
    au(&esp, 0x35), pr32(&esp, 16), pr32(&esp, 8), pr32(&esp, 64), pr32(&esp, 32);
    au(&esp, 0x36), pr32(&esp, 32), pr32(&esp, 16), pr32(&esp, 6), pr8(&esp, 1);
    au(&esp, 0x37), pr64(&esp, P(PR_COPIA));
    pr_bp(&esp, 0x52, (6u << 4) | (2u << 15) | (1u << 9) | (1u << 11));
    comparar("completa (frame 1)", &esp);

    CHECK(t.es.fin_frame == 1);
    CHECK(t.st.arrays == 3 && t.st.texobj == 2 && t.st.tlut == 2 && t.st.copias == 1);
    CHECK(t.st.xf_reescritas == 5 && t.st.dibujos_recortados == 2 && t.st.dibujos_quitados == 2);
    CHECK(t.st.tlut_sin_ranura == 0 && t.st.tex_fuera == 0);
    CHECK(t.st.bytes_hash == 256 + 64 + 512 + 512);
    CHECK(sal_llamadas >= 1);

    /* frame 2, misma FIFO y misma RAM: mismos ids y versiones; la TLUT ya sale con el formato 2 (id 2) en la carga */
    traducir(&t, &fifo, GXDEC_OK);
    {
        static const uint8_t tex0[] = {0x50, 0x00, 0x30, 0x00};
        uint32_t k, vistos = 0;
        for (k = 0; k + 4 <= sal_n; k++)
            if (memcmp(sal_b + k, tex0, 4) == 0) {
                const uint8_t* q = sal_b + k + 4;
                uint64_t p = 0;
                uint32_t j;
                for (j = 0; j < 8; j++) p = (p << 8) | q[j];
                if (p == P(PR_TEX)) {
                    uint32_t id = ((uint32_t)q[25] << 24) | ((uint32_t)q[26] << 16) | ((uint32_t)q[27] << 8) | q[28];
                    uint32_t ver = ((uint32_t)q[29] << 24) | ((uint32_t)q[30] << 16) | ((uint32_t)q[31] << 8) | q[32];
                    CHECK(id == 1 && ver == v_tex);
                    vistos++;
                }
            }
        CHECK(vistos == 1);
        CHECK(t.st.tlut == 1 && t.st.texobj == 2 && t.st.arrays == 3);
    }
    /* frame 3: cambia el contenido de la textura → misma id, otra versión */
    ram[PR_TEX + 100] ^= 0x5A;
    v_tex2 = gxtrad_hash(ram + PR_TEX, 256);
    CHECK(v_tex2 != v_tex);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    au_tex(&esp, 0, P(PR_TEX), 8, 8, 6, 0, 0, 1, v_tex2);
    CHECK(sal_n >= esp.n);
    {
        uint32_t k, hallado = 0;
        for (k = 0; k + esp.n <= sal_n; k++)
            if (memcmp(sal_b + k, esp.b, esp.n) == 0) hallado = 1;
        CHECK(hallado);
    }
    ram[PR_TEX + 100] ^= 0x5A;
    gxtrad_cerrar(&t);
}

/* ---- casos sueltos ---- */
static void vtx_pos_idx(PrFifo* f, uint32_t paso, uint32_t base) {
    pr_cp(f, 0x50, 3u << 9);            /* POS idx16 */
    pr_cp(f, 0x60, 0);
    pr_cp(f, 0x70, 1u | (3u << 1));     /* XYZ s16: 6 bytes */
    pr_cp(f, 0xA0, base);
    pr_cp(f, 0xB0, paso);
}
static void dib_idx(PrFifo* f, uint32_t i0, uint32_t i1, uint32_t i2) {
    pr_dib(f, 0x90, 0, 3), pr16(f, i0), pr16(f, i1), pr16(f, i2);
}
static void esp_vtx(PrFifo* f, uint32_t paso) {
    pr_cp(f, 0x50, 3u << 9), pr_cp(f, 0x60, 0), pr_cp(f, 0x70, 1u | (3u << 1)), pr_cp(f, 0xB0, paso);
}

/* RKO (05/11/26 19:02) — T7.14 (B): por defecto el tamaño sale redondeado a la potencia de 2 siguiente (mínimo 64, recortado a la
 * vista), así que una malla dibujada en tiras con índices crecientes ya no lo cambia en cada tira (aurora copiaría el array
 * entero cada vez a su storage fijo de 8 MiB y aborta) */
static void prueba_arrays_pot2(void) {
    GxTrad t;
    gxtrad_iniciar(&t, sumidero, NULL);
    fifo.n = 0;
    vtx_pos_idx(&fifo, 6, 0x1000);
    dib_idx(&fifo, 0, 5, 2);  /* 36 → 64 */
    dib_idx(&fifo, 9, 1, 0);  /* 60: cabe */
    dib_idx(&fifo, 10, 1, 0); /* 66 → 128 */
    dib_idx(&fifo, 20, 1, 0); /* 126: cabe */
    pr_cp(&fifo, 0xA0, PR_RAM_TAM - 100);
    dib_idx(&fifo, 12, 0, 0); /* 78 → 128, recortado a 100 */
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    esp_vtx(&esp, 6);
    au_array(&esp, 0, P(0x1000), 64), dib_idx(&esp, 0, 5, 2);
    dib_idx(&esp, 9, 1, 0);
    au_array(&esp, 0, P(0x1000), 128), dib_idx(&esp, 10, 1, 0);
    dib_idx(&esp, 20, 1, 0);
    au_array(&esp, 0, P(PR_RAM_TAM - 100), 100), dib_idx(&esp, 12, 0, 0);
    comparar("arrays: potencias de 2", &esp);
    CHECK(t.st.arrays == 3 && t.st.bytes_arrays == 64 + 128 + 100);
    gxtrad_cerrar(&t);
}

static void prueba_arrays(void) {
    GxTrad t;
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    /* solo crece en el frame; base nueva = tamaño nuevo; el frame siguiente empieza de cero */
    fifo.n = 0;
    vtx_pos_idx(&fifo, 6, 0x1000);
    dib_idx(&fifo, 0, 5, 2);
    dib_idx(&fifo, 3, 1, 0);
    dib_idx(&fifo, 9, 1, 0);
    pr_cp(&fifo, 0xA0, 0x1100);
    dib_idx(&fifo, 1, 0, 0);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    esp_vtx(&esp, 6);
    au_array(&esp, 0, P(0x1000), 36), dib_idx(&esp, 0, 5, 2);
    dib_idx(&esp, 3, 1, 0);
    au_array(&esp, 0, P(0x1000), 60), dib_idx(&esp, 9, 1, 0);
    au_array(&esp, 0, P(0x1100), 12), dib_idx(&esp, 1, 0, 0);
    comparar("arrays: crece, base nueva", &esp);
    fifo.n = 0;
    dib_idx(&fifo, 3, 1, 0);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    au_array(&esp, 0, P(0x1100), 24), dib_idx(&esp, 3, 1, 0);
    comparar("arrays: frame nuevo", &esp);
    /* paso menor que el elemento (6 bytes con paso 2): hasta el final del último elemento */
    fifo.n = 0;
    vtx_pos_idx(&fifo, 2, 0x1000);
    dib_idx(&fifo, 0, 5, 2);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    esp_vtx(&esp, 2);
    au_array(&esp, 0, P(0x1000), 5 * 2 + 6), dib_idx(&esp, 0, 5, 2);
    comparar("arrays: paso < elemento", &esp);
    /* paso mayor que el elemento (6 bytes con paso 10): (máx + 1) · paso, no solo hasta el último elemento */
    fifo.n = 0;
    vtx_pos_idx(&fifo, 10, 0x1000);
    dib_idx(&fifo, 0, 2, 1);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    esp_vtx(&esp, 10);
    au_array(&esp, 0, P(0x1000), 3 * 10), dib_idx(&esp, 0, 2, 1);
    comparar("arrays: paso > elemento", &esp);
    /* (máx + 1) · paso se sale de la vista y lo leído no: recortado al final de la RAM */
    fifo.n = 0;
    vtx_pos_idx(&fifo, 8, PR_RAM_TAM - 14);
    dib_idx(&fifo, 0, 1, 0);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    esp_vtx(&esp, 8);
    au_array(&esp, 0, P(PR_RAM_TAM - 14), 14), dib_idx(&esp, 0, 1, 0);
    comparar("arrays: recorte a la vista", &esp);
    /* error de gxdec a mitad: lo anterior sale y lo que falla no */
    fifo.n = 0;
    pr_bp(&fifo, 0x41, 1);
    vtx_pos_idx(&fifo, 8, PR_RAM_TAM - 14);
    dib_idx(&fifo, 0, 2, 0);
    pr_bp(&fifo, 0x41, 2);
    traducir(&t, &fifo, GXDEC_ERR_MEMORIA);
    esp.n = 0;
    pr_bp(&esp, 0x41, 1);
    esp_vtx(&esp, 8);
    comparar("arrays: error de gxdec", &esp);
    gxtrad_cerrar(&t);
}

static void prueba_texturas_tlut_copias(void) {
    GxTrad t;
    uint32_t v;
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    pr_ram_llenar(ram);
    /* textura fuera de la vista: sin datos (id 0, versión 0); I8 8×8 con mips (3 niveles: 64 + 32 + 32) */
    fifo.n = 0;
    pr_cp(&fifo, 0x50, 1u << 9), pr_cp(&fifo, 0x60, 0), pr_cp(&fifo, 0x71, 0);
    pr_bp(&fifo, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(&fifo, 0x94, (PR_RAM_TAM - 32) >> 5);
    pr_bp(&fifo, 0x81, 6u << 5);
    pr_bp(&fifo, 0x85, 32u << 8);
    pr_bp(&fifo, 0x89, 7u | (7u << 10) | (1u << 20));
    pr_bp(&fifo, 0x95, 0x3000 >> 5);
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    traducir(&t, &fifo, GXDEC_OK);
    v = gxtrad_hash(ram + 0x3000, 128);
    esp.n = 0;
    pr_cp(&esp, 0x50, 1u << 9), pr_cp(&esp, 0x60, 0), pr_cp(&esp, 0x71, 0);
    pr_bp(&esp, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(&esp, 0x94, (PR_RAM_TAM - 32) >> 5);
    pr_bp(&esp, 0x81, 6u << 5);
    pr_bp(&esp, 0x85, 32u << 8);
    pr_bp(&esp, 0x89, 7u | (7u << 10) | (1u << 20));
    pr_bp(&esp, 0x95, 0x3000 >> 5);
    au_tex(&esp, 0, 0, 8, 8, 6, 0, 0, 0, 0);
    au_tex(&esp, 1, P(0x3000), 8, 8, 1, 0, 1, 1, v);
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    comparar("texturas: fuera y con mips", &esp);
    CHECK(t.st.tex_fuera == 1);
    /* ids: otra dirección = otra id; la misma textura en otro mapa = la misma id */
    fifo.n = 0;
    pr_bp(&fifo, 0x96, 0x3000 >> 5); /* mapa 2: image0 a cero (1×1 I4) */
    pr_bp(&fifo, 0x97, 0x3400 >> 5);
    pr_bp(&fifo, 0x83, 6u << 5), pr_bp(&fifo, 0x87, 32u << 8), pr_bp(&fifo, 0x8B, 7u | (7u << 10) | (1u << 20));
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    pr_bp(&esp, 0x96, 0x3000 >> 5);
    pr_bp(&esp, 0x97, 0x3400 >> 5);
    pr_bp(&esp, 0x83, 6u << 5), pr_bp(&esp, 0x87, 32u << 8), pr_bp(&esp, 0x8B, 7u | (7u << 10) | (1u << 20));
    au_tex(&esp, 0, 0, 8, 8, 6, 0, 0, 0, 0);
    au_tex(&esp, 1, P(0x3000), 8, 8, 1, 0, 1, 1, v);
    au_tex(&esp, 2, P(0x3000), 1, 1, 0, 0, 0, 2, gxtrad_hash(ram + 0x3000, 32));
    au_tex(&esp, 3, P(0x3400), 8, 8, 1, 0, 1, 3, gxtrad_hash(ram + 0x3400, 128));
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    comparar("texturas: ids", &esp);
    /* TLUT grande (ranura 18, 1024 entradas) y sin ranura (no sale) */
    fifo.n = 0;
    pr_bp(&fifo, 0x64, 0x2000 >> 5);
    pr_bp(&fifo, 0x65, (0x300u + 128u) | (64u << 10));
    pr_bp(&fifo, 0x65, 0x201u | (16u << 10));
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    pr_bp(&esp, 0x64, 0x2000 >> 5);
    pr_bp(&esp, 0x65, 18u | (1023u << 10));
    au_tlut(&esp, 18, P(0x2000), 0, 1024, 1, gxtrad_hash(ram + 0x2000, 2048));
    comparar("TLUT grande y sin ranura", &esp);
    CHECK(t.st.tlut_sin_ranura == 1);
    CHECK(gxtrad_ranura_tlut(0x200) == 0 && gxtrad_ranura_tlut(0x2F0) == 15 && gxtrad_ranura_tlut(0x300) == 16);
    CHECK(gxtrad_ranura_tlut(0x3C0) == 19 && gxtrad_ranura_tlut(0x1F0) == -1 && gxtrad_ranura_tlut(0x208) == -1);
    /* copias: I8 (intensidad) sin mipmap, y Z24X8 con PE en Z24; fuera de la vista: puntero nulo */
    fifo.n = 0;
    pr_bp(&fifo, 0x49, 0);
    pr_bp(&fifo, 0x4A, 9u | (19u << 10));
    pr_bp(&fifo, 0x4B, PR_COPIA >> 5);
    pr_bp(&fifo, 0x52, (1u << 4) | (3u << 15));
    pr_bp(&fifo, 0x43, 3);
    pr_bp(&fifo, 0x4B, 0x01000000u >> 5);
    pr_bp(&fifo, 0x52, (6u << 4) | (2u << 15));
    traducir(&t, &fifo, GXDEC_OK);
    esp.n = 0;
    pr_bp(&esp, 0x49, 0);
    pr_bp(&esp, 0x4A, 9u | (19u << 10));
    pr_bp(&esp, 0x4B, PR_COPIA >> 5);
    au(&esp, 0x35), pr32(&esp, 0), pr32(&esp, 0), pr32(&esp, 10), pr32(&esp, 20);
    au(&esp, 0x36), pr32(&esp, 10), pr32(&esp, 20), pr32(&esp, 1), pr8(&esp, 0);
    au(&esp, 0x37), pr64(&esp, P(PR_COPIA));
    pr_bp(&esp, 0x52, (1u << 4) | (3u << 15));
    pr_bp(&esp, 0x43, 3);
    pr_bp(&esp, 0x4B, 0x01000000u >> 5);
    au(&esp, 0x35), pr32(&esp, 0), pr32(&esp, 0), pr32(&esp, 10), pr32(&esp, 20);
    au(&esp, 0x36), pr32(&esp, 10), pr32(&esp, 20), pr32(&esp, 0x16), pr8(&esp, 0);
    au(&esp, 0x37), pr64(&esp, 0);
    pr_bp(&esp, 0x52, (6u << 4) | (2u << 15));
    comparar("copias: intensidad y Z", &esp);
    gxtrad_cerrar(&t);
}

/* RKO (23/10/26 17:49) — T7.5 (R2): el muestreador y los niveles de mip.
 * 1) aurora no vuelve a enlazar una textura con la misma id y versión (texture.cpp resolve_sampled_textures: «continue» si
 *    texObjId y texDataVersion son los del enlace), y el muestreador sale del GXTexObj_ guardado en el enlace
 *    (gfx/texture.cpp TextureBind::get_descriptor: wrap, filtros, LOD). Si solo cambian mode0/mode1, la id tiene que cambiar.
 * 2) WebGPU no admite más niveles que 1 + log2(máx(ancho, alto)) ni lodMinClamp > lodMaxClamp, y aurora hace FATAL con
 *    cualquier error de WebGPU (webgpu/gpu.cpp). mip_count de aurora = max_lod de mode1 + 1. */
static void prueba_muestreador_lod(void) {
    GxTrad t;
    uint32_t v8, v4;
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    pr_ram_llenar(ram);
    /* mapa 0: RGBA8 8×8 en 0x3000 sin mips; CLAMP, REPEAT y otra vez CLAMP en tres dibujos del mismo frame */
    fifo.n = 0;
    pr_cp(&fifo, 0x50, 1u << 9), pr_cp(&fifo, 0x60, 0), pr_cp(&fifo, 0x71, 0);
    pr_bp(&fifo, 0x80, 4u << 5);
    pr_bp(&fifo, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(&fifo, 0x94, 0x3000 >> 5);
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    pr_bp(&fifo, 0x80, (4u << 5) | 1u | (1u << 2));
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    pr_bp(&fifo, 0x80, 4u << 5);
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    traducir(&t, &fifo, GXDEC_OK);
    v8 = gxtrad_hash(ram + 0x3000, 256);
    esp.n = 0;
    pr_cp(&esp, 0x50, 1u << 9), pr_cp(&esp, 0x60, 0), pr_cp(&esp, 0x71, 0);
    pr_bp(&esp, 0x80, 4u << 5);
    pr_bp(&esp, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(&esp, 0x94, 0x3000 >> 5);
    au_tex(&esp, 0, P(0x3000), 8, 8, 6, 0, 0, 1, v8);
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    pr_bp(&esp, 0x80, (4u << 5) | 1u | (1u << 2));
    au_tex(&esp, 0, P(0x3000), 8, 8, 6, 0, 0, 2, v8); /* otro muestreador: otra id */
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    pr_bp(&esp, 0x80, 4u << 5);
    au_tex(&esp, 0, P(0x3000), 8, 8, 6, 0, 0, 1, v8); /* el de antes: la id de antes */
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    comparar("muestreador: wrap distinto, id distinta", &esp);
    /* mapa 1: I8 8×8 con LIN_MIP_LIN y max_lod 10 (11 niveles para aurora; WebGPU admite 4) y min_lod 3:
     * mode1 sale con max_lod 3 (4 niveles: 64 + 32 + 32 + 32 bytes); después min_lod 4 > max_lod 1 → min_lod 1 */
    fifo.n = 0;
    pr_bp(&fifo, 0x81, 6u << 5);
    pr_bp(&fifo, 0x85, (160u << 8) | 48u);
    pr_bp(&fifo, 0x89, 7u | (7u << 10) | (1u << 20));
    pr_bp(&fifo, 0x95, 0x3400 >> 5);
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    pr_bp(&fifo, 0x85, (16u << 8) | 64u);
    pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
    traducir(&t, &fifo, GXDEC_OK);
    v4 = gxtrad_hash(ram + 0x3400, 160);
    esp.n = 0;
    pr_bp(&esp, 0x81, 6u << 5);
    pr_bp(&esp, 0x85, (160u << 8) | 48u);
    pr_bp(&esp, 0x89, 7u | (7u << 10) | (1u << 20));
    pr_bp(&esp, 0x95, 0x3400 >> 5);
    au_tex(&esp, 0, P(0x3000), 8, 8, 6, 0, 0, 1, v8); /* frame nuevo: el mapa 0 otra vez */
    pr_bp(&esp, 0x85, (48u << 8) | 48u);
    au_tex(&esp, 1, P(0x3400), 8, 8, 1, 0, 1, 3, v4);
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    pr_bp(&esp, 0x85, (16u << 8) | 64u);
    pr_bp(&esp, 0x85, (16u << 8) | 16u);
    au_tex(&esp, 1, P(0x3400), 8, 8, 1, 0, 1, 4, gxtrad_hash(ram + 0x3400, 96));
    pr_dib(&esp, 0xB8, 1, 1), pr16(&esp, 0);
    comparar("LOD: niveles de más y min_lod > max_lod", &esp);
    CHECK(t.es.dec.r.bp[0x85] == ((16u << 8) | 64u)); /* el registro de gxdec no cambia */
    gxtrad_cerrar(&t);
}

/* ---- recorrido de la salida con las reglas de aurora (command_processor.cpp) ---- */
static int xf_aurora_ok(uint32_t dir, uint32_t n) {
    uint32_t fin = dir + n;
    if (n > 16) return 0;
    if (dir < 0x78) return dir % 12 == 0 && n == 12;
    if (dir < 0xF0) return (dir - 0x78) % 12 == 0 && (n == 8 || n == 12);
    if (dir >= 0x400 && dir < 0x45A) return (dir - 0x400) % 9 == 0 && n == 9;
    if (dir >= 0x500 && dir < 0x5F0) return (dir - 0x500) % 12 == 0 && n == 12;
    if (dir >= 0x600 && dir < 0x680) return (dir - 0x600) % 16 + n <= 16;
    if (dir >= 0x1000) {
        if (dir > 0x101A && dir < 0x1020) return 0;
        if (dir > 0x1020 && dir < 0x1027) return 0;
        if (dir <= 0x101A && fin > 0x101A && fin < 0x1020) return 0;
        if (dir <= 0x1020 && fin > 0x1020 && fin < 0x1027) return 0;
    }
    return 1;
}

static uint32_t rd32(const uint8_t* p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }

/* 0 si la salida se consume entera y cada orden es de las que aurora hace como el hardware */
static int recorrer_aurora(const uint8_t* b, uint32_t n, uint32_t* dibujos) {
    GxRegFile r;
    uint32_t pos = 0;
    memset(&r, 0, sizeof r);
    *dibujos = 0;
    while (pos < n) {
        uint8_t op = b[pos];
        uint32_t resto = n - pos;
        switch (op & 0xF8) {
        case 0x00:
            if (op != 0) return -1;
            pos += 1;
            break;
        case 0x08:
            if (op != 0x08 || resto < 6) return -2;
            if (b[pos + 1] >= 0xA0 && b[pos + 1] <= 0xAF) return -3; /* CP de base: aurora no lo admite */
            r.cp[b[pos + 1]] = rd32(b + pos + 2);
            pos += 6;
            break;
        case 0x10: {
            uint32_t h, cnt;
            if (op != 0x10 || resto < 5) return -4;
            h = rd32(b + pos + 1);
            cnt = ((h >> 16) & 0xFFFF) + 1; /* como aurora */
            if (cnt > 16 || !xf_aurora_ok(h & 0xFFFF, cnt)) return -5;
            if (resto < 5 + 4 * cnt) return -6;
            pos += 5 + 4 * cnt;
            break;
        }
        case 0x20: case 0x28: case 0x30: case 0x38: {
            uint32_t w;
            if (resto < 5) return -7;
            w = rd32(b + pos + 1);
            if (!xf_aurora_ok(w & 0xFFF, ((w >> 12) & 0xF) + 1)) return -8;
            pos += 5;
            break;
        }
        case 0x40: return -9; /* CALL_DL y 0x44 */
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
            if (sub == 0x31 && b[pos + 3] >= GXTRAD_NTLUT) return -13;
            if (sub == 0x30 && b[pos + 3] >= 8) return -14;
            /* RKO (23/10/26 17:49) — T7.5 (R2): lo que WebGPU valida con el mode0/mode1 que aurora tiene en ese momento (si no,
             * FATAL): con filtro de mip, min_lod <= max_lod (muestreador); con mipmap, max_lod + 1 <= 1 + log2(máx(ancho, alto)) */
            if (sub == 0x30) {
                uint32_t m = b[pos + 3], bm = m < 4 ? 0x80u + m : 0xA0u + (m - 4u), m0 = r.bp[bm], m1 = r.bp[bm + 4];
                uint32_t w = rd32(b + pos + 12), h = rd32(b + pos + 16), mipf = (m0 >> 5) & 7u, d = w > h ? w : h, lim = 1;
                while ((d >>= 1) != 0) lim++;
                if ((mipf == 1 || mipf == 2 || mipf == 5 || mipf == 6) && (m1 & 0xFFu) > ((m1 >> 8) & 0xFFu)) return -22;
                if (b[pos + 28] != 0 && ((m1 >> 8) & 0xFFu) / 16u + 1u > lim) return -23;
            }
            pos += 3 + tam;
            break;
        }
        case 0x60:
            if (op != 0x61 || resto < 5) return -15;
            if (b[pos + 1] == 0xFE) return -16;
            if (b[pos + 1] == 0x52 && (b[pos + 3] & 0x40)) return -17; /* bit 14: copia de pantalla */
            r.bp[b[pos + 1]] = rd32(b + pos + 1) & 0xFFFFFFu; /* RKO (23/10/26 17:49) — T7.5 (R2): para la regla de LOD */
            pos += 5;
            break;
        default: {
            uint32_t nv, vsz, prim = op & 0xF8;
            if (op < 0x80 || resto < 3) return -18;
            if (prim == 0x88) return -19;
            nv = ((uint32_t)b[pos + 1] << 8) | b[pos + 2];
            if (nv == 0 || ((prim == 0x98 || prim == 0xA0) && nv < 3) || (prim == 0x80 && nv % 4) ||
                (prim == 0x90 && nv % 3) || (prim == 0xA8 && nv % 2) || (prim == 0xB0 && nv < 2))
                return -20;
            vsz = gxdec_vtx(&r, op & 7, NULL);
            if ((uint64_t)nv * vsz > resto - 3) return -21;
            pos += 3 + nv * vsz;
            (*dibujos)++;
            break;
        }
        }
    }
    return 0;
}

static void prueba_restaurar(void) {
    GxTrad t;
    GxRegFile r;
    uint32_t i, d;
    int rc;
    memset(&r, 0, sizeof r);
    for (i = 0; i < 256; i++) r.bp[i] = i * 0x10101u & 0xFFFFFFu, r.cp[i] = i * 0x01010101u;
    for (i = 0; i < GXDEC_XF_MEM; i++) r.xf_mem[i] = i;
    for (i = 0; i < GXDEC_XF_REG; i++) r.xf_reg[i] = 0x1000u + i;
    r.bp_mascara = 0xFFFFFFu;
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    sal_n = 0;
    gxtrad_restaurar(&t, &r);
    rc = recorrer_aurora(sal_b, sal_n, &d);
    if (rc != 0) fprintf(stderr, "  restaurar: recorrido %d\n", rc);
    CHECK(rc == 0);
    /* 241 BP (sin 0x44-0x48, 0x52, 0x60-0x67 ni 0xFE), 44 CP y XF: 20·12 + 10·9 + 20·12 + 8·16 palabras de memoria y
     * 16 + 10 + 6 + 7 + 16 + 16 + 16 + 1 registros, en 20 + 10 + 20 + 8 + 8 órdenes */
    CHECK(sal_n == 241u * 5u + 44u * 6u + (20u + 10u + 20u + 8u + 8u) * 5u + 4u * (240u + 90u + 240u + 128u + 88u));
    CHECK(memcmp(&t.es.dec.r, &r, sizeof r) == 0);
    CHECK(t.es.tex_vista == 0xFF && t.es.tex_sucia == 0xFF);
    gxtrad_cerrar(&t);
}

/* RKO (23/10/26 18:54) — T7.6: BP 0x59 (desplazamiento de la caja del scissor). El hardware guarda (desp + 342) >> 1 y lo resta; aurora
 * lo lee con signo (9 bits) y lo suma: sale el campo negado. El del SDK con desp 0 (0x02ACAB, el del título de SG4JDA)
 * tiene que dar -342 en aurora, y uno con desp (-2, 4) → hx = 170, hy = 173. También al restaurar el registro. */
static int32_t aurora_desp(uint32_t v, unsigned campo) { /* como bp_scissor de aurora: 9 bits con signo, por 2 */
    int32_t x = (int32_t)((v >> (10u * campo)) & 0x1FFu);
    return (x >= 256 ? x - 512 : x) * 2;
}
static void prueba_scissor_desp(void) {
    GxTrad t;
    GxRegFile r;
    uint32_t v;
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    fifo.n = 0, esp.n = 0;
    pr_bp(&fifo, 0x59, 0x02ACABu);
    pr_bp(&fifo, 0x59, 170u | (173u << 10));
    pr_bp(&esp, 0x59, ((0u - 171u) & 0x3FFu) | (((0u - 171u) & 0x3FFu) << 10));
    pr_bp(&esp, 0x59, ((0u - 170u) & 0x3FFu) | (((0u - 173u) & 0x3FFu) << 10));
    traducir(&t, &fifo, GXDEC_OK);
    comparar("scissor_desp", &esp);
    v = sal_n >= 5 ? ((uint32_t)sal_b[2] << 16 | (uint32_t)sal_b[3] << 8 | sal_b[4]) : 0;
    CHECK(aurora_desp(v, 0) == -342 && aurora_desp(v, 1) == -342);
    CHECK(t.es.dec.r.bp[0x59] == (170u | (173u << 10))); /* el registro de gxdec sigue siendo el del hardware */
    memset(&r, 0, sizeof r);
    r.bp[0x59] = 0x02ACABu;
    r.bp_mascara = 0xFFFFFFu;
    sal_n = 0;
    gxtrad_restaurar(&t, &r);
    v = 0;
    {
        uint32_t i;
        for (i = 0; i + 5 <= sal_n; i += 5) /* restaurar: los BP salen primero, uno cada 5 bytes */
            if (sal_b[i] == 0x61 && sal_b[i + 1] == 0x59) v = (uint32_t)sal_b[i + 2] << 16 | (uint32_t)sal_b[i + 3] << 8 | sal_b[i + 4];
    }
    CHECK(aurora_desp(v, 0) == -342 && aurora_desp(v, 1) == -342);
    gxtrad_cerrar(&t);
}

/* RKO (24/10/26 19:52) — T7.10 (B): origen del viewport (XF 0x101D/0x101E) en el dialecto de aurora: sale con 2,0 menos (el hardware suma 342
 * y aurora resta 340) en el paso de una escritura entera (también con bits de más en la cabecera), en el troceo y al restaurar;
 * el registro de gxdec se queda con el valor del hardware y los demás registros del viewport salen tal cual. */
static uint32_t f2u(float x) {
    uint32_t w;
    memcpy(&w, &x, 4);
    return w;
}
static void prueba_viewport_origen(void) {
    GxTrad t;
    GxRegFile r;
    uint32_t w[6], e[6], i, n;
    w[0] = f2u(320.0f), w[1] = f2u(-240.0f), w[2] = f2u(16777215.0f);
    w[3] = f2u(662.0f), w[4] = f2u(582.5f), w[5] = f2u(16777215.0f); /* GXSetViewport(0, 0, 640, 480, 0, 1); y con medio píxel */
    memcpy(e, w, sizeof e);
    e[3] = f2u(660.0f), e[4] = f2u(580.5f);
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
    fifo.n = 0, esp.n = 0;
    pr_xf(&fifo, 0x101A, 6, w);
    pr_xf(&esp, 0x101A, 6, e);
    pr_xf(&fifo, 0x1020, 7, NULL); /* la proyección, tal cual */
    pr_xf(&esp, 0x1020, 7, NULL);
    traducir(&t, &fifo, GXDEC_OK);
    comparar("viewport_origen", &esp);
    CHECK(t.es.dec.r.xf_reg[0x1D] == w[3] && t.es.dec.r.xf_reg[0x1E] == w[4]);
    esp.n = 0;
    pr_xf(&esp, 0x101A, 6, e);
    /* cabecera con bits de más (la reescribe gxtrad): también corregida */
    fifo.n = 0;
    pr_xf(&fifo, 0x101A, 6, w);
    fifo.b[2] |= 0x10u; /* bit 20 de la cabecera */
    traducir(&t, &fifo, GXDEC_OK);
    comparar("viewport_origen (cabecera con bits de más)", &esp);
    /* trozo (solo 0x101E): sale el viewport entero desde el registro */
    fifo.n = 0;
    pr_xf(&fifo, 0x101E, 1, &w[4]);
    traducir(&t, &fifo, GXDEC_OK);
    comparar("viewport_origen (troceo)", &esp);
    CHECK(t.st.xf_reescritas == 1);
    /* restaurar */
    memset(&r, 0, sizeof r);
    for (i = 0; i < 6; i++) r.xf_reg[0x1A + i] = w[i];
    r.bp_mascara = 0xFFFFFFu;
    sal_n = 0;
    gxtrad_restaurar(&t, &r);
    for (n = 0, i = 0; i + 29 <= sal_n; i++)
        if (sal_b[i] == 0x10 && rd32(sal_b + i + 1) == ((5u << 16) | 0x101Au)) {
            CHECK(memcmp(sal_b + i + 5, esp.b + 5, 24) == 0);
            n++;
        }
    CHECK(n == 1);
    gxtrad_cerrar(&t);
}

/* RKO (13/11/26 08:00) — T7.22b (A): el 16:9 (gxtrad_ancho; contrato en gxtrad.h, regla en gxtrad.c «16:9»). Con k = 0,75: un frame de escena (el
 * primer dibujo con color a pantalla entera es 3D) → la perspectiva sale con P0 y P1 × k; una ortográfica pequeña → HUD (viewport y scissor
 * × k alrededor de x = 320); una ortográfica sin textura que cubre la pantalla → los valores del juego otra vez; una lectura de la copia
 * de pantalla desde TEX0 con la matriz identidad → s' = 0,5 + k·(s − 0,5) en los vértices; GxTradPersp.k = k. Y activar y desactivar
 * antes del frame no cambia la salida (4:3 byte a byte). */
static int buscar(const uint8_t* b, uint32_t n, const uint8_t* p, uint32_t m, uint32_t desde) {
    uint32_t i;
    for (i = desde; i + m <= n; i++)
        if (memcmp(b + i, p, m) == 0) return (int)i;
    return -1;
}
static void bloque_xf(PrFifo* f, uint32_t dir, uint32_t n, const float* v) {
    uint32_t i;
    pr8(f, 0x10), pr32(f, ((n - 1) << 16) | dir);
    for (i = 0; i < n; i++) pr32(f, f2u(v[i]));
}
static void vtx3(PrFifo* f, float x, float y, float z) { pr32(f, f2u(x)), pr32(f, f2u(y)), pr32(f, f2u(z)); }
static void prueba_ancho(void) {
    static const float ident[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    static const float vp[6] = {320.0f, -240.0f, 16777215.0f, 662.0f, 582.0f, 16777215.0f};
    static const float per[7] = {2.0f, 0.5f, 1.5f, 0.0f, -1.0f, -2.0f, 0.0f};
    static const float ort[7] = {2.0f / 640.0f, -1.0f, -2.0f / 480.0f, 1.0f, -0.001f, -0.5f, 1.0f};
    const float k = 0.75f;
    float e_per[7], e_vp[6], e_vp43[6], s_esp;
    PrFifo e;
    GxTrad t;
    int i_per, i_hud, i_tal, i_uv, i;
    uint8_t* base;
    uint32_t nbase;
    memcpy(e_per, per, sizeof e_per), e_per[0] *= k, e_per[1] *= k;
    memcpy(e_vp, vp, sizeof e_vp), e_vp[0] *= k, e_vp[3] -= 2.0f, e_vp[4] -= 2.0f; /* ox = 662 → 662 + k·0; − 2 de aurora */
    memcpy(e_vp43, vp, sizeof e_vp43), e_vp43[3] -= 2.0f, e_vp43[4] -= 2.0f;
    s_esp = 0.5f + k * (0.9f - 0.5f);
    fifo.n = 0;
    pr_cp(&fifo, 0x50, 0x200u);                       /* POS directa */
    pr_cp(&fifo, 0x60, 0x1u);                         /* TEX0 directa */
    pr_cp(&fifo, 0x70, 0x9u | (1u << 21) | (4u << 22)); /* VAT 0: POS xyz f32, TEX0 st f32 */
    pr_cp(&fifo, 0x30, 60u << 6);                     /* matriz de posición 0; TEX0 con la identidad (60) */
    bloque_xf(&fifo, 0x0000, 12, ident);
    bloque_xf(&fifo, 0x101A, 6, vp);
    bloque_xf(&fifo, 0x1020, 7, per);
    pr_bp(&fifo, 0x20, (342u << 12) | 342u);
    pr_bp(&fifo, 0x21, ((342u + 639u) << 12) | (342u + 479u));
    pr_bp(&fifo, 0x59, (171u << 10) | 171u);
    pr_bp(&fifo, 0x41, 0x8u);                         /* escribe color */
    pr_bp(&fifo, 0x00, 0x1u);                         /* 1 texgen, 1 etapa */
    pr_bp(&fifo, 0x28, 0x7FFu & ~0x40u);              /* etapa 0 sin textura */
    pr_dib(&fifo, 0x90, 0, 3);                        /* escena 3D */
    vtx3(&fifo, 0, 0, -5), pr32(&fifo, f2u(0.1f)), pr32(&fifo, f2u(0.2f));
    vtx3(&fifo, 1, 0, -5), pr32(&fifo, f2u(0.3f)), pr32(&fifo, f2u(0.2f));
    vtx3(&fifo, 0, 1, -5), pr32(&fifo, f2u(0.1f)), pr32(&fifo, f2u(0.4f));
    bloque_xf(&fifo, 0x1020, 7, ort);
    pr_dib(&fifo, 0x80, 0, 4);                        /* HUD: un cuadro de 100 a 200 */
    for (i = 0; i < 4; i++) vtx3(&fifo, i & 1 ? 200.0f : 100.0f, i & 2 ? 200.0f : 100.0f, 0), pr32(&fifo, 0), pr32(&fifo, 0);
    pr_dib(&fifo, 0x80, 0, 4);                        /* sin textura y a pantalla entera: tal cual */
    for (i = 0; i < 4; i++) vtx3(&fifo, i & 1 ? 640.0f : 0.0f, i & 2 ? 480.0f : 0.0f, 0), pr32(&fifo, 0), pr32(&fifo, 0);
    /* la copia de pantalla (0,0 640×480) y una lectura suya desde TEX0 en perspectiva */
    pr_bp(&fifo, 0x49, 0), pr_bp(&fifo, 0x4A, 639u | (479u << 10)), pr_bp(&fifo, 0x4B, PR_COPIA >> 5), pr_bp(&fifo, 0x52, 0x010243u);
    pr_bp(&fifo, 0x94, PR_COPIA >> 5);
    pr_bp(&fifo, 0x88, (63u) | (63u << 10) | (4u << 20)); /* 64×64 RGB565 */
    pr_bp(&fifo, 0x28, 0x40u);                        /* etapa 0: mapa 0, coordenada 0 */
    { uint32_t tg = 0x280u; pr_xf(&fifo, 0x1040, 1, &tg); }
    bloque_xf(&fifo, 0x1020, 7, per);
    pr_dib(&fifo, 0x90, 0, 3);
    vtx3(&fifo, 0, 0, -5), pr32(&fifo, f2u(0.9f)), pr32(&fifo, f2u(0.2f));
    vtx3(&fifo, 1, 0, -5), pr32(&fifo, f2u(0.9f)), pr32(&fifo, f2u(0.2f));
    vtx3(&fifo, 0, 1, -5), pr32(&fifo, f2u(0.9f)), pr32(&fifo, f2u(0.4f));
    /* la misma lectura con TEXMTX0 (índice 30: u = 2·s + 0,1), como la refracción de fn_8014DC18 */
    {
        static const float m30[8] = {2.0f, 0.0f, 0.0f, 0.1f, 0.0f, 1.0f, 0.0f, 0.0f};
        bloque_xf(&fifo, 30u * 4u, 8, m30);
        pr_cp(&fifo, 0x30, 30u << 6);
        pr_dib(&fifo, 0x90, 0, 3);
        for (i = 0; i < 3; i++) vtx3(&fifo, (float)(i & 1), (float)(i >> 1), -5), pr32(&fifo, f2u(0.4f)), pr32(&fifo, f2u(0.6f));
    }
    /* 4:3: la salida de referencia */
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1;
    traducir(&t, &fifo, GXDEC_OK);
    nbase = sal_n;
    base = (uint8_t*)malloc(nbase);
    memcpy(base, sal_b, nbase);
    gxtrad_cerrar(&t);
    /* activar y desactivar antes del frame: igual byte a byte */
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1;
    gxtrad_ancho(&t, 1, k);
    gxtrad_ancho(&t, 0, 1.0f);
    traducir(&t, &fifo, GXDEC_OK);
    CHECK(sal_n == nbase && memcmp(sal_b, base, nbase) == 0);
    CHECK(t.st.ancho_dib[0] == 0 && t.st.ancho_reemit == 0);
    gxtrad_cerrar(&t);
    /* 16:9 */
    gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1;
    gxtrad_ancho(&t, 1, k);
    traducir(&t, &fifo, GXDEC_OK);
    e.n = 0, bloque_xf(&e, 0x1020, 7, e_per);
    i_per = buscar(sal_b, sal_n, e.b, e.n, 0);
    CHECK(i_per >= 0);
    e.n = 0, bloque_xf(&e, 0x101A, 6, e_vp);
    i_hud = buscar(sal_b, sal_n, e.b, e.n, 0);
    CHECK(i_hud > i_per);
    e.n = 0, pr_bp(&e, 0x20, (422u << 12) | 342u), pr_bp(&e, 0x21, (901u << 12) | 821u); /* 0-639 → 80-559 */
    CHECK(buscar(sal_b, sal_n, e.b, e.n, 0) > i_hud);
    e.n = 0, bloque_xf(&e, 0x101A, 6, e_vp43);
    i_tal = buscar(sal_b, sal_n, e.b, e.n, (uint32_t)(i_hud > 0 ? i_hud : 0) + 1u);
    CHECK(i_tal > i_hud);
    e.n = 0, pr32(&e, f2u(s_esp)), pr32(&e, f2u(0.2f));
    i_uv = buscar(sal_b, sal_n, e.b, e.n, 0);
    CHECK(i_uv > i_tal);
    {
        const float u = 2.0f * 0.4f + 0.1f, s2 = 0.4f + (0.5f + k * (u - 0.5f) - u) * 1.0f / 2.0f;
        e.n = 0, pr32(&e, f2u(s2)), pr32(&e, f2u(0.6f));
        CHECK(buscar(sal_b, sal_n, e.b, e.n, (uint32_t)(i_uv > 0 ? i_uv : 0)) > i_uv);
    }
    CHECK(t.st.ancho_dib[GXTRAD_CLASE_ESCENA] == 3 && t.st.ancho_dib[GXTRAD_CLASE_HUD] == 1 && t.st.ancho_dib[GXTRAD_CLASE_TAL] == 1);
    CHECK(t.st.ancho_uv == 2 && t.st.ancho_uv_no == 0 && t.st.ancho_frames_menu == 0);
    CHECK(t.es.n_persp >= 1 && t.es.persp[0].k == k);
    CHECK(t.es.dec.r.xf_reg[0x20] == f2u(per[0])); /* el registro del juego no cambia */
    /* el frame siguiente en 4:3: vuelven los valores del juego antes del primer dibujo */
    gxtrad_ancho(&t, 0, 1.0f);
    fifo.n = 0;
    pr_dib(&fifo, 0x90, 0, 3);
    vtx3(&fifo, 0, 0, -5), pr32(&fifo, 0), pr32(&fifo, 0);
    vtx3(&fifo, 1, 0, -5), pr32(&fifo, 0), pr32(&fifo, 0);
    vtx3(&fifo, 0, 1, -5), pr32(&fifo, 0), pr32(&fifo, 0);
    traducir(&t, &fifo, GXDEC_OK);
    e.n = 0, bloque_xf(&e, 0x1020, 7, per);
    i = buscar(sal_b, sal_n, e.b, e.n, 0); /* tras la textura del mapa 0, que se reemite al empezar cada frame */
    CHECK(i >= 0 && sal_n >= 3u + 3u * 20u && (uint32_t)i + e.n <= sal_n - (3u + 3u * 20u));
    gxtrad_cerrar(&t);
    free(base);
    printf("ancho: 16:9 con k = 0,75 (escena, HUD, tal cual, copia de pantalla con la identidad y con TEXMTX0) y 4:3 sin cambios\n");
}

/* ---- fuzz: FIFO al azar y mutaciones de la completa; la salida se recorre con las reglas de aurora ---- */
static void prueba_fuzz(void) {
    uint64_t s = UINT64_C(0x5C04ADDE);
    uint32_t k, d, total_dib = 0, total_bytes = 0;
    uint8_t* copia = (uint8_t*)malloc(sizeof fifo.b);
    uint32_t ncopia;
    for (k = 0; k < 1500; k++) {
        GxTrad t;
        int rc, rc2;
        pr_ram_llenar(ram);
        if (k % 3 == 2) { /* mutación de la FIFO completa */
            uint32_t j, m = 1 + pr_azar(&s) % 4;
            pr_fifo_completa(&fifo, ram);
            for (j = 0; j < m; j++) fifo.b[pr_azar(&s) % fifo.n] ^= (uint8_t)(1u << (pr_azar(&s) % 8));
        } else {
            pr_fifo_azar(&fifo, &s, 40 + pr_azar(&s) % 200);
        }
        gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
        sal_n = 0;
        rc = gxtrad_frame(&t, fifo.b, fifo.n, &vista);
        rc2 = recorrer_aurora(sal_b, sal_n, &d);
        if (rc2 != 0) {
            fprintf(stderr, "FALLO fuzz %u: la salida no se recorre con las reglas de aurora (%d; gxdec %d)\n", k, rc2, rc);
            fallos++;
            gxtrad_cerrar(&t);
            break;
        }
        total_dib += d;
        total_bytes += sal_n;
        /* determinista: otra vez con un traductor nuevo, la misma salida */
        ncopia = sal_n;
        memcpy(copia, sal_b, sal_n < sizeof fifo.b ? sal_n : sizeof fifo.b);
        gxtrad_cerrar(&t);
        if (ncopia <= sizeof fifo.b) {
            gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
            sal_n = 0;
            CHECK(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == rc);
            CHECK(sal_n == ncopia && memcmp(copia, sal_b, ncopia) == 0);
            gxtrad_cerrar(&t);
        }
        { /* RKO (13/11/26 08:00) — T7.22b (A): con el 16:9 la salida también se recorre con las reglas de aurora */
            gxtrad_iniciar(&t, sumidero, NULL);
            t.arrays_exactos = 1;
            gxtrad_ancho(&t, 1, 0.75f);
            sal_n = 0;
            CHECK(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == rc);
            if (recorrer_aurora(sal_b, sal_n, &d) != 0) {
                fprintf(stderr, "FALLO fuzz %u (16:9): la salida no se recorre con las reglas de aurora\n", k);
                fallos++;
            }
            gxtrad_cerrar(&t);
        }
    }
    printf("fuzz: 1500 FIFO, %u dibujos y %u bytes traducidos, recorridos con las reglas de aurora\n", total_dib, total_bytes);
    CHECK(total_dib > 1000);
    free(copia);
}

/* ---- el corpus del oráculo de gxdec (tools/gxfifo/corpus.py), en una vista de MEM1 como gxdec_volcar ---- */
static uint8_t* leer_todo(const char* ruta, uint32_t* n) {
    FILE* f = fopen(ruta, "rb");
    uint8_t* b = NULL;
    long t;
    *n = 0;
    if (f == NULL) return NULL;
    fseek(f, 0, SEEK_END);
    t = ftell(f);
    fseek(f, 0, SEEK_SET);
    b = (uint8_t*)malloc((size_t)t + 1);
    if (b != NULL && fread(b, 1, (size_t)t, f) == (size_t)t) *n = (uint32_t)t;
    fclose(f);
    return b;
}

static void prueba_corpus(const char* dir) {
    const uint32_t mem1 = 0x01800000u;
    uint8_t* mem = (uint8_t*)malloc(mem1);
    char ruta[2048], caso[512];
    FILE* lista;
    uint32_t n = 0, dib = 0, d;
    GxMemView v;
    snprintf(ruta, sizeof ruta, "%s/casos.lst", dir);
    lista = fopen(ruta, "r");
    CHECK(lista != NULL && mem != NULL);
    if (lista == NULL || mem == NULL) return;
    v.base = mem;
    v.size = mem1;
    while (fgets(caso, sizeof caso, lista) != NULL) {
        uint32_t nf, nr, p = 0;
        uint8_t *fb, *rb;
        GxTrad t;
        int rc;
        caso[strcspn(caso, "\r\n")] = '\0';
        if (caso[0] == '\0') continue;
        snprintf(ruta, sizeof ruta, "%s/%s.fifo", dir, caso);
        fb = leer_todo(ruta, &nf);
        snprintf(ruta, sizeof ruta, "%s/%s.ram", dir, caso);
        rb = leer_todo(ruta, &nr);
        memset(mem, 0, mem1);
        while (rb != NULL && p + 8 <= nr) { /* [u32 BE física][u32 BE longitud][bytes] */
            uint32_t df = rd32(rb + p), lon = rd32(rb + p + 4);
            p += 8;
            if (lon > nr - p) break;
            if (df < mem1 && lon <= mem1 - df) memcpy(mem + df, rb + p, lon);
            p += lon;
        }
        gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
        sal_n = 0;
        gxtrad_frame(&t, fb, nf, &v);
        rc = recorrer_aurora(sal_b, sal_n, &d);
        if (rc != 0) {
            fprintf(stderr, "FALLO corpus %s: la salida no se recorre con las reglas de aurora (%d)\n", caso, rc);
            fallos++;
        }
        dib += d;
        n++;
        gxtrad_cerrar(&t);
        free(fb);
        free(rb);
    }
    fclose(lista);
    free(mem);
    printf("corpus: %u casos, %u dibujos traducidos, recorridos con las reglas de aurora\n", n, dib);
    CHECK(n >= 300);
}

int main(int argc, char** argv) {
    ram = (uint8_t*)malloc(PR_RAM_TAM);
    vista.base = ram;
    vista.size = PR_RAM_TAM;
    prueba_completa();
    prueba_arrays_pot2(); /* T7.14 (B) */
    prueba_arrays();
    prueba_texturas_tlut_copias();
    prueba_muestreador_lod(); /* RKO (23/10/26 17:49) — T7.5 (R2) */
    prueba_restaurar();
    prueba_scissor_desp(); /* RKO (23/10/26 18:54) — T7.6 */
    prueba_viewport_origen(); /* RKO (24/10/26 19:52) — T7.10 (B) */
    prueba_ancho();           /* RKO (13/11/26 08:00) — T7.22b (A) */
    {
        uint32_t d;
        GxTrad t;
        pr_ram_llenar(ram);
        pr_fifo_completa(&fifo, ram);
        gxtrad_iniciar(&t, sumidero, NULL);
    t.arrays_exactos = 1; /* RKO (05/11/26 19:02) — T7.14 (B): estos casos son de bytes exactos (el redondeo, en prueba_arrays_pot2) */
        traducir(&t, &fifo, GXDEC_OK);
        CHECK(recorrer_aurora(sal_b, sal_n, &d) == 0 && d == 5); /* TRIFAN y LINESTRIP no salen */
        gxtrad_cerrar(&t);
    }
    prueba_fuzz();
    if (argc > 1) prueba_corpus(argv[1]);
    free(sal_b);
    free(ram);
    if (fallos) {
        fprintf(stderr, "test_gxtrad: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxtrad: OK\n");
    return 0;
}
