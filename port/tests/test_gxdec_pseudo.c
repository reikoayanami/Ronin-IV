/* RKO (26/11/26 13:38) — T9.3 (B): pruebas de la pseudo-orden del port en gxdec (0xF8, el modo diferido de O1; gxdec.h y guest/gxfifo.h).
 * Sin gxmtx ni la RAM del juego: un expansor de prueba que devuelve bytes de GX escritos a mano según el subtipo. Comprueba que la expansión es
 * TRANSPARENTE (el visitante ve las mismas órdenes, con el mismo texto canónico, y el hash y las cuentas salen iguales que con esos bytes en su
 * sitio), los errores (sin expansor, dentro de una DL, anidada, cortada, expansor que falla, error dentro de lo expandido: err_pos en la
 * pseudo-orden), una expansión vacía, el visitante que para dentro de lo expandido y un fuzz determinista con el expansor puesto (nada se lee
 * fuera). La prueba con el ejecutor de verdad es la de FIFO idéntica (build/t93/b/prueba_fifo.sh). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxdec.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

#define RAM_TAM 0x1000u
static uint8_t ram[RAM_TAM];
static GxMemView vista = {ram, RAM_TAM};

/* lo que «escribiría el modo inmediato» por subtipo: 1 = una carga XF de 2 palabras; 2 = XF + BP; 3 = nada; 4 = otra pseudo-orden (anidada,
 * no vale); 5 = una XF cortada (error dentro de lo expandido); 6 = el expansor falla */
static const uint8_t EXP1[] = {0x10, 0x00, 0x01, 0x00, 0x20, 0x3F, 0x80, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00};
static const uint8_t EXP2[] = {0x10, 0x00, 0x00, 0x04, 0x00, 0x12, 0x34, 0x56, 0x78, 0x61, 0x41, 0x00, 0x10, 0x0A};
static const uint8_t EXP4[] = {0xF8, 0x01, 0x00, 0x00};
static const uint8_t EXP5[] = {0x10, 0x00, 0x03, 0x00, 0x00, 0x11, 0x22};
static int llamadas;

static int expansor(unsigned sub, const uint8_t* carga, uint32_t n, const uint8_t** out, uint32_t* len) {
    llamadas++;
    if (n >= 1 && carga[0] != 0xAB) return -1; /* la carga tiene que llegar entera y en su sitio */
    switch (sub) {
    case 1: *out = EXP1, *len = sizeof EXP1; return 0;
    case 2: *out = EXP2, *len = sizeof EXP2; return 0;
    case 3: *out = NULL, *len = 0; return 0;
    case 4: *out = EXP4, *len = sizeof EXP4; return 0;
    case 5: *out = EXP5, *len = sizeof EXP5; return 0;
    default: return -1;
    }
}

/* el visitante: concatena el texto canónico de cada orden (y comprueba que nunca ve la pseudo-orden) */
typedef struct {
    char txt[4096];
    size_t n;
    int parar_en; /* parar en la orden k (desde 1); 0 = no */
    int vistas;
} Vis;
static int visita(void* ud, const GxRegFile* r, const GxCmd* c) {
    Vis* v = (Vis*)ud;
    char l[512];
    (void)r;
    CHECK(c->op != GXDEC_OP_PORT);
    gxdec_texto(c, l, sizeof l);
    v->n += (size_t)snprintf(v->txt + v->n, sizeof v->txt - v->n, "%s\n", l);
    return ++v->vistas == v->parar_en ? 77 : 0;
}

static int correr(const uint8_t* f, uint32_t n, Vis* v, GxDec* d) {
    memset(v, 0, sizeof *v);
    gxdec_iniciar(d, &vista);
    return gxdec_run(d, f, n, visita, v);
}

/* pseudo-orden con carga de k bytes (el primero 0xAB) */
static uint32_t pseudo(uint8_t* p, unsigned sub, uint32_t k) {
    p[0] = 0xF8, p[1] = (uint8_t)sub, p[2] = (uint8_t)(k >> 8), p[3] = (uint8_t)k;
    memset(p + 4, 0xCD, k);
    if (k) p[4] = 0xAB;
    return 4u + k;
}

int main(void) {
    static uint8_t a[256], b[256];
    uint32_t na = 0, nb = 0;
    GxDec da, db;
    Vis va, vb;
    int rc;

    /* 1) transparencia: NOP, pseudo(1), CP, pseudo(2), pseudo(3, vacía), NOP  ==  NOP, EXP1, CP, EXP2, NOP */
    a[na++] = 0x00, b[nb++] = 0x00;
    na += pseudo(a + na, 1, 30);
    memcpy(b + nb, EXP1, sizeof EXP1), nb += sizeof EXP1;
    {
        static const uint8_t cp[] = {0x08, 0x50, 0x00, 0x00, 0x06, 0x10};
        memcpy(a + na, cp, sizeof cp), na += sizeof cp;
        memcpy(b + nb, cp, sizeof cp), nb += sizeof cp;
    }
    na += pseudo(a + na, 2, 1);
    memcpy(b + nb, EXP2, sizeof EXP2), nb += sizeof EXP2;
    na += pseudo(a + na, 3, 0);
    a[na++] = 0x00, b[nb++] = 0x00;

    gxdec_expansor = NULL;
    rc = correr(a, na, &va, &da);
    CHECK(rc == GXDEC_ERR_OPCODE && da.err_pos == 1 && da.err_prof == 0); /* sin expansor: lo de siempre con 0xF8 */

    gxdec_expansor = expansor;
    llamadas = 0;
    rc = correr(a, na, &va, &da);
    CHECK(rc == GXDEC_OK && llamadas == 3);
    CHECK(correr(b, nb, &vb, &db) == GXDEC_OK);
    CHECK(strcmp(va.txt, vb.txt) == 0);
    CHECK(da.hash == db.hash && da.n_ordenes == db.n_ordenes && da.n_dibujos == db.n_dibujos);
    CHECK(memcmp(&da.r, &db.r, sizeof da.r) == 0);
    CHECK(da.err_pos == 0);
    if (strcmp(va.txt, vb.txt) != 0) fprintf(stderr, "--- expandida:\n%s--- en su sitio:\n%s", va.txt, vb.txt);

    /* 2) el visitante para dentro de lo expandido: se devuelve su código y err_pos no se toca */
    memset(&va, 0, sizeof va);
    va.parar_en = 3; /* NOP, XF de EXP1, CP */
    gxdec_iniciar(&da, &vista);
    rc = gxdec_run(&da, a, na, visita, &va);
    CHECK(rc == 77 && da.err_pos == 0);
    memset(&va, 0, sizeof va);
    va.parar_en = 2; /* la XF de dentro de la pseudo-orden */
    gxdec_iniciar(&da, &vista);
    CHECK(gxdec_run(&da, a, na, visita, &va) == 77 && da.err_pos == 0);

    /* 3) errores: anidada (la de dentro), error dentro de lo expandido, el expansor falla, cortada (cabecera y carga) */
    na = 0, a[na++] = 0x00;
    na += pseudo(a + na, 4, 2);
    CHECK(correr(a, na, &va, &da) == GXDEC_ERR_OPCODE && da.err_pos == 1 && da.err_prof == 0);
    na = 0, a[na++] = 0x00, a[na++] = 0x00;
    na += pseudo(a + na, 5, 2);
    CHECK(correr(a, na, &va, &da) == GXDEC_ERR_CORTA && da.err_pos == 2 && da.err_prof == 0);
    na = 0;
    na += pseudo(a + na, 6, 2);
    CHECK(correr(a, na, &va, &da) == GXDEC_ERR_OPCODE && da.err_pos == 0);
    na = pseudo(a, 1, 8);
    CHECK(correr(a, 3, &va, &da) == GXDEC_ERR_CORTA && da.err_pos == 0);
    CHECK(correr(a, na - 1, &va, &da) == GXDEC_ERR_CORTA && da.err_pos == 0);
    CHECK(correr(a, na, &va, &da) == GXDEC_OK);

    /* 4) dentro de una DL no vale (el port no graba DL): CALL_DL a 0x100 con una pseudo-orden */
    memset(ram, 0, sizeof ram);
    pseudo(ram + 0x100, 1, 4);
    {
        static const uint8_t call[] = {0x40, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x20};
        memcpy(a, call, sizeof call);
        CHECK(correr(a, sizeof call, &va, &da) == GXDEC_ERR_OPCODE && da.err_prof == 1 && da.err_pos == 0);
    }

    /* 5) fuzz determinista con el expansor puesto: bytes al azar con muchas 0xF8 (nada se lee fuera; lo vigila ASan en las builds con él) */
    {
        uint32_t x = 0x12345678u;
        static uint8_t f[512];
        for (int it = 0; it < 20000; it++) {
            uint32_t n = 1u + (x % sizeof f);
            for (uint32_t i = 0; i < n; i++) {
                x ^= x << 13, x ^= x >> 17, x ^= x << 5;
                f[i] = (x & 7u) == 0 ? 0xF8 : (uint8_t)(x >> 8);
            }
            gxdec_iniciar(&da, &vista);
            rc = gxdec_run(&da, f, n, NULL, NULL);
            CHECK(rc <= 0 && rc >= GXDEC_ERR_DL_ANIDADA);
            if (rc != GXDEC_OK) CHECK(da.err_pos < (da.err_prof ? RAM_TAM : n));
        }
    }

    gxdec_expansor = NULL;
    printf("gxdec_pseudo: %s (%d fallos)\n", fallos ? "FALLA" : "bien", fallos);
    return fallos ? 1 : 0;
}
