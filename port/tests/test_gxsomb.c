/* RKO (02/12/26 19:10) — T9.10b (A): test_gxsomb, las pruebas SIN GL de gxsomb (port/src/gfx/gxsomb.h) y de la memo de gxtev (gxtev_describir_memo).
 * Registros al azar (semilla fija; todo lo que gxtev_describir lee, con bordes y con lo que el SDK no da) → gxtev_describir → la forma:
 *  (1) los textos (GLSL y CG, vértice y fragmento, producción y banco): rc ≥ 0, semántica de snprintf (con un búfer corto, el mismo largo y la
 *      cadena cortada con su «\0»), deterministas (dos veces = el mismo texto), y el CUERPO igual en producción y en banco (gxsomb_cuerpo);
 *      CG + banco en el vértice = GXSOMB_ERR_OPC; misma forma con otros valores = el mismo texto;
 *  (2) gxsomb_unif_vert devuelve el nv de gxsomb_disposicion; el presupuesto cuadra;
 *  (3) LA MEMO: por cada registro, una cadena de mutaciones de UNA palabra (BP, registro de XF, memoria de XF 0x500-0x67F o el banco; la mitad
 *      en lo que lee describir) y gxtev_describir_memo = gxtev_describir (memcmp del GxTevDesc entero) en cada paso;
 *  (4) con «--volcar DIR [N]»: escribe los textos de N formas en DIR (f<i>_<glsl|cg>_<v|f>[_banco].txt) para glslangValidator
 *      (build/t910b/a/validar.sh). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxdec.h"
#include "gxsomb.h"
#include "gxtev.h"

static int g_fallos, g_casos;
#define CHECK(c, ...)                                                                                                                     \
    do {                                                                                                                                  \
        g_casos++;                                                                                                                        \
        if (!(c)) {                                                                                                                       \
            if (g_fallos++ < 20) {                                                                                                        \
                printf("FALLO %s:%d: ", __FILE__, __LINE__);                                                                              \
                printf(__VA_ARGS__);                                                                                                      \
                printf("\n");                                                                                                             \
            }                                                                                                                             \
        }                                                                                                                                 \
    } while (0)

static uint64_t g_s = 0x2545F4914F6CDD1Dull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 32);
}
static uint32_t azn(uint32_t n) { return n ? az() % n : 0; }
static uint32_t fbits(float f) {
    uint32_t b;
    memcpy(&b, &f, 4);
    return b;
}
static uint32_t azf(void) { /* un float razonable con bordes */
    const uint32_t q = azn(10);
    if (q == 0) return 0;
    if (q == 1) return fbits(1.0f);
    if (q == 2) return fbits(-1.0f);
    return fbits(((float)(int32_t)azn(2001) - 1000.0f) / 64.0f);
}

/* un registro al azar en todo lo que lee gxtev_describir */
static void azar(GxRegFile* r, GxTevBanco* k) {
    unsigned i;
    memset(r, 0, sizeof *r);
    r->bp[0x00] = azn(9) | (1 + azn(2)) << 4 | azn(16) << 10 | (azn(8) == 0 ? azn(8) : 0) << 16;
    for (i = 0x10; i <= 0x1F; i++) r->bp[i] = azn(10) == 0 ? az() & 0xFFFFFFu : 0;
    for (i = 0x28; i <= 0x2F; i++) r->bp[i] = az() & 0xFFFFFFu;
    r->bp[0x42] = az() & 0x1FFu;
    for (i = 0xC0; i <= 0xDF; i++) r->bp[i] = az() & 0xFFFFFFu;
    for (i = 0xE8; i <= 0xFD; i++) r->bp[i] = az() & 0xFFFFFFu;
    r->bp[0xF5] = azn(4) == 0 ? az() & 0xFFFFFFu : 0;
    r->xf_reg[0x09] = 1 + azn(2);
    for (i = 0x0A; i <= 0x11; i++) r->xf_reg[i] = az();
    r->xf_reg[0x12] = azn(2);
    r->xf_reg[0x3F] = azn(9);
    for (i = 0x40; i <= 0x47; i++) r->xf_reg[i] = az() & 0x3FFFFu;
    for (i = 0x50; i <= 0x57; i++) r->xf_reg[i] = az() & 0x13Fu;
    for (i = 0x500; i < 0x680; i++) r->xf_mem[i] = azf();
    for (i = 0; i < 4; i++) k->ra[i] = az() & 0x7FFFFFu, k->bg[i] = az() & 0x7FFFFFu, k->kra[i] = az() | 0x800000u, k->kbg[i] = az() | 0x800000u;
    for (i = 0; i < 4; i++) k->kra[i] &= 0xFFFFFFu, k->kbg[i] &= 0xFFFFFFu;
}

/* sin rarezas (lo que da el SDK): así una mutación que solo cambiaría la marca RARO se ve */
static void limpiar(GxRegFile* r) {
    unsigned i;
    static const unsigned FILAS[12] = {0, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    static const unsigned NIEBLA[6] = {0, 2, 4, 5, 6, 7};
    r->xf_reg[0x3F] = 8, r->xf_reg[0x09] = 2;
    r->bp[0x00] &= ~(7u << 16);
    for (i = 0x10; i <= 0x1F; i++) r->bp[i] = 0;
    r->bp[0xF5] = 0;
    r->bp[0xF1] = (r->bp[0xF1] & ~(7u << 21)) | NIEBLA[azn(6)] << 21;
    for (i = 0; i < 8; i++) r->xf_reg[0x40 + i] = (r->xf_reg[0x40 + i] & ~(0x7Fu << 4)) | azn(4) << 4 | FILAS[azn(12)] << 7;
    for (i = 0x0E; i <= 0x11; i++) r->xf_reg[i] = (r->xf_reg[i] & ~(3u << 7)) | azn(3) << 7 | 1u << 9;
    for (i = 0x28; i <= 0x2F; i++) {
        const unsigned c0 = azn(3), c1 = azn(3);
        r->bp[i] = (r->bp[i] & ~(7u << 7) & ~(7u << 19)) | (c0 == 2 ? 7u : c0) << 7 | (c1 == 2 ? 7u : c1) << 19;
    }
}

/* LO QUE LEE describir (gxtev.h, «la MEMO»): para la prueba dirigida, cada palabra y cada bit */
static const unsigned BP_TODOS[] = {0x00, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x28, 0x29, 0x2A,
                                    0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x42, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD,
                                    0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE8, 0xE9,
                                    0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD};
static const unsigned XF_TODOS[] = {0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46,
                                    0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57};

/* una palabra al azar: la mitad en lo que lee describir */
static void mutar(GxRegFile* r, GxTevBanco* k) {
    const uint32_t q = azn(8), x = azn(2) ? 1u << azn(6) : 1u << azn(24); /* la mitad en los bits bajos (cuentas de 4 bits, índices) */
    static const unsigned BP_LEE[] = {0x00, 0x10, 0x17, 0x1F, 0x28, 0x2B, 0x2F, 0x42, 0xC0, 0xC1, 0xC7, 0xDE, 0xDF, 0xE8, 0xE9, 0xEE,
                                      0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF5, 0xF6, 0xF9, 0xFD};
    static const unsigned XF_LEE[] = {0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x3F, 0x40, 0x43, 0x47, 0x50, 0x53, 0x57};
    switch (q) {
    case 0: r->bp[BP_LEE[azn(sizeof BP_LEE / sizeof BP_LEE[0])]] ^= x; break;
    case 1: r->xf_reg[XF_LEE[azn(sizeof XF_LEE / sizeof XF_LEE[0])]] ^= x; break;
    case 2: r->xf_mem[0x500 + azn(0x180)] ^= x << azn(8); break;
    case 3: k->ra[azn(4)] ^= x & 0x7FFFFFu; break;
    case 4: r->bp[azn(256)] ^= x; break;
    case 5: r->xf_reg[azn(GXDEC_XF_REG)] ^= x; break;
    case 6: r->xf_mem[azn(GXDEC_XF_MEM)] ^= x << azn(8); break;
    default: r->cp[azn(256)] ^= x; break;
    }
}

#define TAM 65536
static char g_a[TAM], g_b[TAM], g_c[64];

static int texto(const GxTevForma* f, unsigned leng, unsigned banco, unsigned que, char* out) {
    GxSombOpc o;
    o.lenguaje = (uint8_t)leng, o.banco = (uint8_t)banco, o.max_paleta = GXSOMB_PALETA_DEF;
    return gxsomb_texto(f, &o, que, out, TAM);
}

static void probar_textos(const GxTevDesc* d) {
    unsigned leng, que;
    for (leng = 0; leng < 2; leng++)
        for (que = 0; que < 2; que++) {
            GxSombOpc o;
            int n1 = texto(&d->forma, leng, 0, que, g_a), n2, nb;
            size_t i1, l1, i2, l2;
            CHECK(n1 > 0 && n1 < TAM, "texto %u/%u rc %d", leng, que, n1);
            if (n1 <= 0 || n1 >= TAM) continue;
            CHECK((int)strlen(g_a) == n1, "largo %u/%u", leng, que);
            n2 = texto(&d->forma, leng, 0, que, g_b);
            CHECK(n2 == n1 && memcmp(g_a, g_b, (size_t)n1) == 0, "no determinista %u/%u", leng, que);
            o.lenguaje = (uint8_t)leng, o.banco = 0, o.max_paleta = GXSOMB_PALETA_DEF;
            CHECK(gxsomb_texto(&d->forma, &o, que, g_c, sizeof g_c) == n1 && strlen(g_c) == sizeof g_c - 1 &&
                      memcmp(g_c, g_a, sizeof g_c - 1) == 0,
                  "snprintf corto %u/%u", leng, que);
            nb = texto(&d->forma, leng, 1, que, g_b);
            if (leng == GXSOMB_CG && que == GXSOMB_VERT) {
                CHECK(nb == GXSOMB_ERR_OPC, "CG + banco en el vértice: %d", nb);
                continue;
            }
            CHECK(nb > 0 && nb < TAM, "banco %u/%u rc %d", leng, que, nb);
            CHECK(gxsomb_cuerpo(g_a, &i1, &l1) == 0 && gxsomb_cuerpo(g_b, &i2, &l2) == 0 && l1 == l2 && memcmp(g_a + i1, g_b + i2, l1) == 0,
                  "cuerpo de producción ≠ de banco %u/%u", leng, que);
        }
}

static void volcar(const char* dir, unsigned i, const GxTevDesc* d) {
    static const char* const L[2] = {"glsl", "cg"};
    static const char* const Q[2] = {"v", "f"};
    unsigned leng, que, banco;
    char ruta[512];
    for (leng = 0; leng < 2; leng++)
        for (que = 0; que < 2; que++)
            for (banco = 0; banco < 2; banco++) {
                FILE* fp;
                const int n = texto(&d->forma, leng, banco, que, g_a);
                if (n <= 0) continue;
                snprintf(ruta, sizeof ruta, "%s/f%04u_%s_%s%s.txt", dir, i, L[leng], Q[que], banco ? "_banco" : "");
                fp = fopen(ruta, "w");
                if (!fp) continue;
                fwrite(g_a, 1, (size_t)n, fp);
                fclose(fp);
            }
}

int main(int argc, char** argv) {
    static GxRegFile r;
    static GxTevBanco k;
    static GxTevDesc d, d2;
    static GxTevMemo m;
    static GxRegFile r_ant;
    static GxTevBanco k_ant;
    unsigned i, j, n = 3000, mut = 40;
    const char* dir = NULL;
    uint64_t reusa = 0, total = 0;
    if (argc >= 3 && strcmp(argv[1], "--volcar") == 0) {
        dir = argv[2];
        n = argc >= 4 ? (unsigned)atoi(argv[3]) : 200u;
    }
    /* el CG cambia la sintaxis sin tocar nombres que contengan las palabras */
    for (i = 0; i < n; i++) {
        GxSombDisp ds;
        GxSombOpc o;
        float u[256];
        azar(&r, &k);
        gxtev_describir(&r, &k, &d);
        if (dir) {
            volcar(dir, i, &d);
            continue;
        }
        probar_textos(&d);
        /* (2) */
        o.lenguaje = 0, o.banco = 0, o.max_paleta = GXSOMB_PALETA_DEF;
        gxsomb_disposicion(&d.forma, &o, &ds);
        CHECK(gxsomb_unif_vert(&d.forma, &d.val, u) == ds.nv && ds.nv <= 4 + 4 * 8 + 3 * 8, "nv");
        /* RKO (02/12/26 22:20) — T9.10c (A): varyings ≤ 9 (v_zw de la niebla: 8 texgens leídos + 2 colores + niebla = 9; GLES2 garantiza 8, Mesa 32,
         * la Vita 10 TEXCOORD; en el corpus, 6 como mucho) */
        CHECK(ds.unif_vert == ds.nv + 3 * GXSOMB_PALETA_DEF + 4 && ds.varyings <= 9 && ds.n_atrib <= 17, "presupuesto");
        /* misma forma, otros valores → el mismo texto */
        d2 = d;
        memset(&d2.val, 0x5A, sizeof d2.val);
        {
            const int n1 = texto(&d.forma, 0, 0, GXSOMB_FRAG, g_a), n2 = texto(&d2.forma, 0, 0, GXSOMB_FRAG, g_b);
            CHECK(n1 == n2 && memcmp(g_a, g_b, (size_t)n1) == 0, "valores en el texto");
        }
        /* (3) la memo */
        gxtev_memo_iniciar(&m);
        r_ant = r, k_ant = k;
        for (j = 0; j <= mut; j++) {
            int nueva = 0;
            const GxTevDesc* p;
            if (j && azn(4) == 0) { /* volver a un estado anterior: la memo tiene que acertar en otra entrada */
                const GxRegFile tr = r;
                const GxTevBanco tk = k;
                r = r_ant, k = k_ant, r_ant = tr, k_ant = tk;
            } else if (j) {
                r_ant = r, k_ant = k;
                mutar(&r, &k);
            }
            gxtev_describir(&r, &k, &d);
            p = gxtev_describir_memo(&m, &r, &k, &nueva);
            CHECK(memcmp(p, &d, sizeof d) == 0, "memo ≠ describir (registro %u, mutación %u, nueva %d)", i, j, nueva);
            /* repetir sin cambios: reutiliza */
            p = gxtev_describir_memo(&m, &r, &k, &nueva);
            CHECK(nueva == 0 && memcmp(p, &d, sizeof d) == 0, "memo sin cambios");
            total++;
        }
        reusa += m.reutiliza;
        /* la prueba dirigida: cada bit de cada palabra que lee describir, desde un registro sin rarezas (una de cada 30 formas) */
        if (i % 30u == 0) {
            unsigned w, b;
            azar(&r, &k);
            limpiar(&r);
            for (w = 0; w < sizeof BP_TODOS / sizeof BP_TODOS[0] + sizeof XF_TODOS / sizeof XF_TODOS[0] + 16u; w++)
                for (b = 0; b < 32; b++) {
                    static GxRegFile r2;
                    static GxTevBanco k2;
                    const GxTevDesc* p;
                    const unsigned nb = sizeof BP_TODOS / sizeof BP_TODOS[0], nx = sizeof XF_TODOS / sizeof XF_TODOS[0];
                    r2 = r, k2 = k;
                    gxtev_memo_iniciar(&m);
                    gxtev_describir_memo(&m, &r2, &k2, NULL);
                    if (w < nb) r2.bp[BP_TODOS[w]] ^= 1u << b;
                    else if (w < nb + nx) r2.xf_reg[XF_TODOS[w - nb]] ^= 1u << b;
                    else {
                        uint32_t* q = w - nb - nx < 4 ? &k2.ra[w - nb - nx] : w - nb - nx < 8 ? &k2.bg[w - nb - nx - 4] : w - nb - nx < 12 ? &k2.kra[w - nb - nx - 8] : &k2.kbg[w - nb - nx - 12];
                        *q ^= 1u << b;
                    }
                    gxtev_describir(&r2, &k2, &d);
                    p = gxtev_describir_memo(&m, &r2, &k2, NULL);
                    CHECK(memcmp(p, &d, sizeof d) == 0, "memo dirigida: palabra %u bit %u", w, b);
                }
        }
    }
    if (dir) return 0;
    printf("test_gxsomb: %d casos, %d fallos; memo: %llu pasos, %llu reutilizados (con las repeticiones)\n", g_casos, g_fallos,
           (unsigned long long)total, (unsigned long long)reusa);
    return g_fallos ? 1 : 0;
}
