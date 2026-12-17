/* RKO (05/11/26 21:53) — T7.15 (A): la tabla de mando anclada (port/src/input/anclada.c; contrato tools/pad/ANCLAS.md).
 * Sin ISO: el estado del juego es sintético (una tabla por frame).
 *   test_anclada CARPETA                     pruebas de lectura (errores con su línea) y de la reproducción: disparo,
 *                                            armado tras la última acción (y la espera «-» de mask 0), tope y FALLO,
 *                                            opcionales (por la siguiente y por tope), varias en un frame, el frame
 *                                            repetido, varios puertos y el texto del registro
 *   test_anclada igual TABLA.tsv TABLA.txt   la tabla anclada de un guion SIN anclas da las mismas filas que su tabla por
 *                                            frames (padgen.py) en los frames 1..último, y reposo después
 *   test_anclada simular TABLA.txt ESTADOS   reproduce con los estados de ESTADOS («frame escena modo m0 … m7 MEM» por línea;
 *                                            MEM = la u32 de 0x80243A20 en hexadecimal, contrato v2) y
 *                                            escribe el registro ANCLA… y «frame R|- w0 … w12» por frame (lo compara
 *                                            tools/pad/test_padgen.py con su simulador de la forma binaria) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "anclada.h"
#include "guion.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

/* ---- estado sintético del juego ---- */
#define MAXF 4096
static int32_t est_escena[MAXF], est_modo[MAXF];
static int16_t est_menu[MAXF][8];
static uint32_t est_mem[MAXF]; /* v2: la u32 de MEM_PRUEBA (las demás direcciones valen 0) */
#define MEM_PRUEBA 0x80243A20u
static uint32_t est_f;
static int32_t j_escena(void) { return est_escena[est_f < MAXF ? est_f : MAXF - 1]; }
static int32_t j_modo(void) { return est_modo[est_f < MAXF ? est_f : MAXF - 1]; }
static int16_t j_menu(int i) { return i < 8 ? est_menu[est_f < MAXF ? est_f : MAXF - 1][i] : 0; }
static uint32_t j_mem(uint32_t a) { return a == MEM_PRUEBA ? est_mem[est_f < MAXF ? est_f : MAXF - 1] : 0; }
static const AncladaJuego juego = {j_escena, j_modo, j_menu, j_mem};

static void estado(uint32_t desde, uint32_t hasta, int32_t escena, int32_t modo) {
    for (uint32_t f = desde; f <= hasta && f < MAXF; f++) est_escena[f] = escena, est_modo[f] = modo;
}
static void menu(uint32_t desde, uint32_t hasta, int i, int16_t v) {
    for (uint32_t f = desde; f <= hasta && f < MAXF; f++) est_menu[f][i] = v;
}
static void estado_cero(void) {
    memset(est_escena, 0, sizeof est_escena);
    memset(est_modo, 0, sizeof est_modo);
    memset(est_menu, 0, sizeof est_menu);
    memset(est_mem, 0, sizeof est_mem);
}

static int leer_texto(Anclada* t, const char* texto, char* err, size_t nerr) {
    FILE* f = tmpfile();
    int r;

    if (!f) {
        perror("tmpfile");
        exit(1);
    }
    fputs(texto, f);
    rewind(f);
    r = anclada_leer(t, f, err, nerr);
    fclose(f);
    return r;
}

/* reproduce los frames 1..n; fila[f] = w0 del puerto 0 (o 0xDEADDEAD si no hay fila); registro en log (texto) */
static void reproducir(Anclada* t, uint32_t n, uint32_t* w0, char* log, size_t nlog) {
    FILE* lf = tmpfile();
    size_t k;

    t->log = lf;
    anclada_reiniciar(t);
    for (uint32_t f = 1; f <= n; f++) {
        EntradaFila e;

        est_f = f;
        w0[f] = anclada_fila(t, f, &juego, &e) ? e.w[0] : 0xDEADDEADu;
    }
    rewind(lf);
    k = fread(log, 1, nlog - 1, lf);
    log[k] = '\0';
    fclose(lf);
    t->log = NULL;
}

static const char* P1 = "P 1 00000000 0000ff00 0000ff00 0000ff00 80000000\n";

static void prueba_lectura(void) {
    Anclada t;
    char err[256], buf[2048];
    static const struct {
        const char* texto;
        const char* error; /* NULL = bien; si no, trozo del mensaje */
    } casos[] = {
        {"# anclada v1\n", "falta la línea P"},
        {"# anclada v2\nP 1 0 0 0 0 0\n", "línea 1: falta la cabecera"},
        {"# anclada v1\nP 1 0 0 0 0\n", "línea 2: P puertos"},
        {"# anclada v1\nP 5 0 0 0 0 0\n", "línea 2: P puertos"},
        {"# anclada v1\nP 1 0 0 0 0 0\nP 1 0 0 0 0 0\n", "línea 3: P repetida"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 1 0 0 3 -1 -1 0 0 0\n", "línea 3: anclas fuera de orden"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 2 0 3 -1 -1 0 0 0\n", "línea 3: campo de A"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 0x8000 -1 -1 0 0 0\n", "línea 3: campo de A"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 3 -1 128 0 0 0\n", "línea 3: campo de A"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 3 -1 -1 0\n", "línea 3: A k opcional"}, /* sin los campos de v2 */
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 -1 -1 -1 0 0x80243a22 1\n", "línea 3: mem_addr 80243a22"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 -1 -1 -1 0 0x81800000 1\n", "línea 3: mem_addr 81800000"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 -1 -1 -1 0 0x7ffffffc 1\n", "línea 3: mem_addr 7ffffffc"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 -1 -1 -1 0 0x80243a20 0x100000000\n", "línea 3: campo de A"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS -1 5 4 1 0 0\n", "línea 3: S k desde"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS -1 5 6 3 0 0\n", "línea 3: mask 3 pide 4"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS -1 5 6 1 0 -1\n", "línea 3: palabra mal formada"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS -1 5 6 1 0 100000000\n", "línea 3: palabra mal formada"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS -1 5 6 1 0 0\nS -1 6 7 1 0 0\n", "línea 4: segmentos desordenados"},
        {"# anclada v1\nP 1 0 0 0 0 0\nA 0 0 0 3 -1 -1 0 0 0\nS 0 5 6 1 0 0\nS -1 9 9 1 0 0\n", "línea 5: segmentos desordenados"},
        {"# anclada v1\nP 1 0 0 0 0 0\nS 0 5 6 1 0 0\n", "ancla 0, que no existe"},
        {"# anclada v1\nP 1 0 0 0 0 0\nX\n", "línea 3: registro desconocido"},
        {"# anclada v1\n# comentario\n\nP 1 0 0 0 0 0\nA 0 1 0x10 3 -1 2 -0x5 0x817ffffc 0xffffffff\nS 0 0 0 0\nS 0 0x1 2 9 1 2 3 4\n", NULL},
    };

    for (size_t i = 0; i < sizeof casos / sizeof casos[0]; i++) {
        int r = leer_texto(&t, casos[i].texto, err, sizeof err);

        if (casos[i].error) {
            if (r == 0 || !strstr(err, casos[i].error)) {
                fprintf(stderr, "FALLO lectura %zu: r=%d «%s» (se esperaba «%s»)\n", i, r, r ? err : "", casos[i].error);
                fallos++;
            }
        } else if (r != 0) {
            fprintf(stderr, "FALLO lectura %zu: %s\n", i, err);
            fallos++;
        } else {
            CHECK(t.na == 1 && t.ns == 2 && t.a[0].opcional == 1 && t.a[0].tope == 16 && t.a[0].escena == 3 &&
                  t.a[0].modo == -1 && t.a[0].menu_i == 2 && t.a[0].menu_v == -5 && t.a[0].fin == 3 && t.impl.fin == 0);
            CHECK(t.a[0].mem_addr == 0x817FFFFCu && t.a[0].mem_val == 0xFFFFFFFFu);
            CHECK(t.s[1].mask == 9 && t.s[1].w[0][0] == 1 && t.s[1].w[0][1] == 2 && t.s[1].w[3][0] == 3 && t.s[1].w[3][1] == 4);
        }
        anclada_liberar(&t);
    }
    /* una línea demasiado larga */
    memset(buf, 'x', sizeof buf);
    memcpy(buf, "# anclada v1\nP 1 0 0 0 0 0\n# ", 29);
    buf[sizeof buf - 2] = '\n', buf[sizeof buf - 1] = '\0';
    CHECK(leer_texto(&t, buf, err, sizeof err) != 0 && strstr(err, "demasiado larga"));
    anclada_liberar(&t);
}

static Anclada tabla(const char* cuerpo) {
    Anclada t;
    char err[256], texto[4096];

    snprintf(texto, sizeof texto, "# anclada v1\n%s%s", P1, cuerpo);
    if (leer_texto(&t, texto, err, sizeof err) != 0) {
        fprintf(stderr, "FALLO tabla de prueba: %s\n%s", err, texto);
        exit(1);
    }
    return t;
}

static uint32_t w0[MAXF];
static char reg[8192];

static void prueba_reproduccion(void) {
    Anclada t;

    /* 1) implícita: @10 A 3 (frames 10-12); ancla escena=3 (se cumple desde el 5, pero se arma en el 13) → +2 B 2 */
    estado_cero();
    estado(5, 400, 3, 0);
    t = tabla("S -1 0xa 0xc 0x1 01000000 00000000\n"
              "A 0 0 0 3 -1 -1 0 0 0\n"
              "S 0 2 3 1 02000000 00000000\n");
    reproducir(&t, 30, w0, reg, sizeof reg);
    CHECK(w0[9] == 0 && w0[10] == 0x01000000 && w0[12] == 0x01000000 && w0[13] == 0);
    CHECK(w0[14] == 0 && w0[15] == 0x02000000 && w0[16] == 0x02000000 && w0[17] == 0 && w0[30] == 0);
    CHECK(strcmp(reg, "ANCLA 0 f=13 escena=3 modo=0\n") == 0);
    CHECK(anclada_terminada(&t, 30) && !anclada_terminada(&t, 16));
    anclada_liberar(&t);

    /* 2) espera «-» final (mask 0): el ancla 1 se arma en F0 + 10 aunque la entrada acabe antes */
    estado_cero();
    estado(1, 99, 4, 0);
    estado(100, 400, 5, 7);
    t = tabla("A 0 0 0 4 -1 -1 0 0 0\n"
              "S 0 0 1 1 00001000 00000000\n"
              "S 0 2 9 0\n"
              "A 1 0 0 -1 7 -1 0 0 0\n"
              "S 1 0 0 1 00000100 00000000\n");
    reproducir(&t, 200, w0, reg, sizeof reg);
    CHECK(w0[1] == 0x1000 && w0[2] == 0x1000 && w0[3] == 0 && w0[100] == 0x100 && w0[101] == 0);
    CHECK(strcmp(reg, "ANCLA 0 f=1 escena=4 modo=0\nANCLA 1 f=100 escena=5 modo=7\n") == 0);
    anclada_liberar(&t);
    /* …y con la condición ya cierta antes del armado: se dispara en el armado (F0 + 10 = 11), no antes */
    estado_cero();
    estado(1, 400, 4, 7);
    t = tabla("A 0 0 0 4 -1 -1 0 0 0\nS 0 0 1 1 00001000 00000000\nS 0 2 9 0\nA 1 0 0 -1 7 -1 0 0 0\nS 1 0 0 1 00000100 00000000\n");
    reproducir(&t, 50, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA 0 f=1 escena=4 modo=7\nANCLA 1 f=11 escena=4 modo=7\n") == 0 && w0[11] == 0x100);
    anclada_liberar(&t);

    /* 3) tope: no llega en 0x10 frames desde el armado (0: la implícita no tiene segmentos) → FALLO en el 16 (= armado +
     *    tope); después, sin filas */
    estado_cero();
    t = tabla("A 0 0 0x10 9 -1 -1 0 0 0\nS 0 0 0 1 00000100 00000000\n");
    reproducir(&t, 40, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA-FALLO 0\n") == 0 && w0[15] == 0 && w0[16] == 0xDEADDEADu && w0[40] == 0xDEADDEADu);
    CHECK(anclada_terminada(&t, 40));
    anclada_liberar(&t);

    /* 4) opcional saltada porque ya se cumple la siguiente (menú 2 = 5), y opcional saltada por tope */
    estado_cero();
    menu(20, 400, 2, 5);
    menu(35, 400, 3, 7);
    t = tabla("A 0 1 0 6 -1 -1 0 0 0\nS 0 0 3 1 00000001 00000000\n"
              "A 1 0 0 -1 -1 2 0x5 0 0\nS 1 0 0 1 00000002 00000000\n"
              "A 2 1 0x8 6 -1 -1 0 0 0\nS 2 0 3 1 00000004 00000000\n"
              "A 3 0 0 -1 -1 3 7 0 0\nS 3 1 1 1 00000008 00000000\n");
    /* 0 saltada y 1 disparada en el 20; 2 armada en el 21 con tope 8 → saltada en el 29 (= 21 + 8), no antes; 3 en el 35 */
    reproducir(&t, 28, w0, reg, sizeof reg);
    CHECK(t.espera == 2 && strcmp(reg, "ANCLA-SALTADA 0\nANCLA 1 f=20 escena=0 modo=0\n") == 0);
    reproducir(&t, 29, w0, reg, sizeof reg);
    CHECK(t.espera == 3);
    reproducir(&t, 60, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA-SALTADA 0\nANCLA 1 f=20 escena=0 modo=0\nANCLA-SALTADA 2\nANCLA 3 f=35 escena=0 modo=0\n") == 0);
    CHECK(w0[20] == 2 && w0[21] == 0 && w0[35] == 0 && w0[36] == 8 && w0[37] == 0);
    anclada_liberar(&t);
    /* la opcional gana si se cumplen las dos */
    estado_cero();
    estado(10, 400, 6, 0);
    menu(10, 400, 2, 5);
    t = tabla("A 0 1 0 6 -1 -1 0 0 0\nS 0 0 3 1 00000001 00000000\nA 1 0 0 -1 -1 2 5 0 0\n");
    reproducir(&t, 30, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA 0 f=10 escena=6 modo=0\nANCLA 1 f=14 escena=6 modo=0\n") == 0 && w0[10] == 1 && w0[13] == 1);
    anclada_liberar(&t);

    /* 5) varias en el mismo frame (sin segmentos entre medias) y +0 en el frame del ancla */
    estado_cero();
    estado(7, 400, 2, 1);
    t = tabla("A 0 0 0 2 -1 -1 0 0 0\nA 1 0 0 -1 1 -1 0 0 0\nS 1 0 0 1 00000300 00000000\n");
    reproducir(&t, 20, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA 0 f=7 escena=2 modo=1\nANCLA 1 f=7 escena=2 modo=1\n") == 0 && w0[7] == 0x300 && w0[8] == 0);
    anclada_liberar(&t);

    /* 6) frame repetido: no se vuelven a mirar las anclas (la siguiente no se dispara aunque ya se cumpla) */
    estado_cero();
    estado(1, 400, 2, 0);
    t = tabla("A 0 0 0 2 -1 -1 0 0 0\nA 1 0 0 3 -1 -1 0 0 0\nS 1 0 0 1 00000300 00000000\n");
    t.log = NULL;
    {
        EntradaFila e;

        anclada_reiniciar(&t);
        est_f = 5;
        CHECK(anclada_fila(&t, 5, &juego, &e) == 1 && e.w[0] == 0 && t.espera == 1);
        estado(5, 400, 3, 0);
        CHECK(anclada_fila(&t, 5, &juego, &e) == 1 && e.w[0] == 0 && t.espera == 1 && t.ultima == 0);
        est_f = 6;
        CHECK(anclada_fila(&t, 6, &juego, &e) == 1 && e.w[0] == 0x300 && t.ultima == 1 && t.F == 6);
    }
    anclada_liberar(&t);

    /* 7) v2: mem=0x80243A20,1 (los luchadores libres) junto con escena=6: hacen falta las dos */
    estado_cero();
    estado(10, 400, 6, 0);
    for (uint32_t f = 25; f < MAXF; f++) est_mem[f] = 1;
    t = tabla("A 0 0 0 6 -1 -1 0 0x80243a20 0x1\nS 0 0 0 1 00000100 00000000\n");
    reproducir(&t, 40, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "ANCLA 0 f=25 escena=6 modo=0\n") == 0 && w0[25] == 0x100 && w0[24] == 0);
    anclada_liberar(&t);
    estado_cero();
    for (uint32_t f = 25; f < MAXF; f++) est_mem[f] = 1;
    t = tabla("A 0 0 0 -1 -1 -1 0 0x80243a20 0x2\nA 1 0 0 -1 -1 -1 0 0x80243a24 0x0\n"); /* otro valor / otra dirección */
    reproducir(&t, 40, w0, reg, sizeof reg);
    CHECK(strcmp(reg, "") == 0);
    anclada_liberar(&t);

    /* 8) varios puertos: mask 0b1010 = puertos 2 y 4; las palabras de P en los demás */
    {
        Anclada u;
        char err[256];
        EntradaFila e;

        CHECK(leer_texto(&u, "# anclada v1\nP 4 00000000 00000000 00000000 00000000 f0000000\n"
                             "S -1 1 1 0xa 00010000 65000000 00020000 9b000000\n", err, sizeof err) == 0);
        est_f = 1;
        CHECK(anclada_fila(&u, 1, &juego, &e) == 1);
        CHECK(e.w[0] == 0 && e.w[1] == 0 && e.w[3] == 0x10000 && e.w[4] == 0x65000000 && e.w[6] == 0 &&
              e.w[9] == 0x20000 && e.w[10] == 0x9b000000 && e.w[12] == 0xf0000000);
        CHECK(anclada_fila(&u, 2, &juego, &e) == 1 && e.w[3] == 0 && e.w[9] == 0 && e.w[12] == 0xf0000000);
        anclada_liberar(&u);
    }
}

/* ---- igual: tabla anclada sin anclas = tabla por frames ---- */
static int modo_igual(const char* tsv, const char* txt) {
    Guion g = {0};
    Anclada t;
    uint32_t n, malas = 0;
    EntradaFila e;

    guion_cargar(&g, tsv, "tsv");
    anclada_cargar(&t, txt, "anclada");
    n = guion_ultimo(&g);
    estado_cero();
    for (uint32_t f = 1; f <= n + 100; f++) {
        const EntradaFila* r = guion_buscar(&g, f);
        EntradaFila reposo;

        est_f = f;
        if (!anclada_fila(&t, f, &juego, &e)) {
            fprintf(stderr, "FALLO igual: sin fila en el %u\n", f);
            return 1;
        }
        if (!r) { /* después de la tabla: reposo con las palabras de la última fila de reposo */
            for (int p = 0; p < 4; p++) reposo.w[3 * p] = reposo.w[3 * p + 1] = 0, reposo.w[3 * p + 2] = t.w2[p];
            reposo.w[12] = t.w12;
            r = &reposo;
        }
        if (memcmp(r->w, e.w, sizeof e.w) != 0 && malas++ < 5) fprintf(stderr, "FALLO igual: frame %u distinto\n", f);
    }
    printf("igual: %s: %u frames (+100 de reposo), %u distintos; %zu segmentos\n", txt, n, malas, t.ns);
    anclada_liberar(&t);
    free(g.filas);
    return malas != 0;
}

/* ---- simular: estados de un fichero ---- */
static int modo_simular(const char* txt, const char* estados) {
    Anclada t;
    FILE* f = fopen(estados, "r");
    char ln[512];
    uint32_t ultimo = 0;

    if (!f) {
        fprintf(stderr, "no se puede abrir %s\n", estados);
        return 2;
    }
    anclada_cargar(&t, txt, "anclada");
    t.log = stdout;
    estado_cero();
    while (fgets(ln, sizeof ln, f)) {
        unsigned fr;
        int esc, mod, m[8];
        unsigned mv;

        if (ln[0] == '#' || sscanf(ln, "%u %d %d %d %d %d %d %d %d %d %d %x", &fr, &esc, &mod, &m[0], &m[1], &m[2], &m[3],
                                   &m[4], &m[5], &m[6], &m[7], &mv) != 12 || fr >= MAXF)
            continue;
        est_escena[fr] = esc, est_modo[fr] = mod, est_mem[fr] = mv;
        for (int i = 0; i < 8; i++) est_menu[fr][i] = (int16_t)m[i];
        if (fr > ultimo) ultimo = fr;
    }
    fclose(f);
    for (uint32_t fr = 1; fr <= ultimo; fr++) {
        EntradaFila e;

        est_f = fr;
        if (anclada_fila(&t, fr, &juego, &e)) {
            printf("%u R", fr);
            for (int k = 0; k < 13; k++) printf(" %08x", e.w[k]);
            putchar('\n');
        } else {
            printf("%u -\n", fr);
        }
    }
    anclada_liberar(&t);
    return 0;
}

int main(int argc, char** argv) {
    if (argc == 4 && strcmp(argv[1], "igual") == 0) return modo_igual(argv[2], argv[3]);
    if (argc == 4 && strcmp(argv[1], "simular") == 0) return modo_simular(argv[2], argv[3]);
    prueba_lectura();
    prueba_reproduccion();
    if (fallos) fprintf(stderr, "anclada: %d fallos\n", fallos);
    else printf("anclada: todo bien\n");
    return fallos != 0;
}
