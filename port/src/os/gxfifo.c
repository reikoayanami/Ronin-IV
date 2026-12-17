/* RKO (23/10/26 19:29) — T7.7: el «WGPipe» del port (contrato en include/guest/gxfifo.h; ADR 006 punto 1, docs/f7/imagen.md
 * §2.2 y §3.2). Aquí va lo que no es en línea: el estado global gx_fifo (por defecto GXFIFO_DESCARTAR, como si no
 * existiera), el cambio de modo, el camino lento del búfer (crece por duplicación) y el fin de frame. Después, lo de
 * scon4-core (os/gxfifo_entorno.h): SCON4_GXFIFO, SCON4_GXFIFO_LOG y el límite de frame.
 * En libscon4_os, para que ppcdiff (tools/ppcdiff.py) y tools/check.sh enlacen igual que scon4-core. C99 y la biblioteca
 * estándar (stdio para los mensajes y el registro): vale para Windows y la Vita. */
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gxfifo.h"
#include "os/gxfifo_entorno.h"

GxFifo gx_fifo; /* a cero: GXFIFO_DESCARTAR, sin gancho ni búfer */

#define GXFIFO_CAP_INICIAL (64u * 1024u) /* capacidad del primer búfer; luego se dobla según haga falta */

void gxfifo_modo(int modo, GxFifoGancho gancho) {
    if (modo != GXFIFO_DESCARTAR && modo != GXFIFO_BUFER && modo != GXFIFO_GANCHO) {
        fprintf(stderr, "scon4: gxfifo_modo: modo %d no válido\n", modo);
        abort();
    }
    gx_fifo.modo = modo;
    gx_fifo.gancho = gancho;
    gx_fifo.len = 0; /* el búfer se queda (se reutiliza); solo se vacía */
}

/* Lo llama gxfifo_put cuando no caben n bytes más: dobla la capacidad (desde 64 KiB) hasta que quepan. Un frame no
 * puede pasar de 4 GiB (len es de 32 bits): eso, o que realloc falle, para el programa con un mensaje. */
void gxfifo_crecer(uint32_t n) {
    uint32_t need, cap;
    uint8_t* p;

    if (n > UINT32_MAX - gx_fifo.len) {
        fprintf(stderr, "scon4: gxfifo: el frame pasaría de 4 GiB (%" PRIu32 " + %" PRIu32 " bytes)\n", gx_fifo.len, n);
        abort();
    }
    need = gx_fifo.len + n;
    if (need <= gx_fifo.cap && gx_fifo.buf) return;
    cap = gx_fifo.cap ? gx_fifo.cap : GXFIFO_CAP_INICIAL;
    while (cap < need) cap = cap > UINT32_MAX / 2 ? UINT32_MAX : cap * 2;
    p = (uint8_t*)realloc(gx_fifo.buf, cap);
    if (!p) {
        fprintf(stderr, "scon4: gxfifo: sin memoria para un frame de %" PRIu32 " bytes (FIFO de GX, modo búfer)\n", cap);
        abort();
    }
    gx_fifo.buf = p;
    gx_fifo.cap = cap;
}

/* ---- RKO (26/11/26 13:02) — T9.3 (B): las pseudo-órdenes del modo diferido de O1 (contrato en guest/gxfifo.h; gxmtx.h de A) ----
 * gxmtx_diferir es el gancho FUERTE que pide gxmtx.c (el suyo, débil, ejecuta en el acto). gxmtx_ejecutar se referencia DÉBIL: gxfifo.o
 * entra en todo lo que enlaza scon4_os (ppcdiff, pruebas) y gxmtx.o vive en scon4_game; sin él, la dirección es NULL y aquí no se llama
 * (sin gxmtx enlazado tampoco hay órdenes que diferir).
 * RKO (26/11/26 13:10) — T9.3 (B): la carga va EMPAQUETADA: la cabecera de la orden (lo de antes de m, 24 bytes) y solo las matrices que lee el
 * ejecutor (subtipo = GXFIFO_PSEUDO_MTX | máscara de m[0..2]); con la orden entera (172 bytes) la FIFO cruda de diferido salía 3,2× la de
 * inmediato (menús de sg4_vscom: 372 KB por frame frente a 116 KB; empaquetada, 243 KB). Qué matrices van lo dice gxmtx_matrices (gxmtx.c,
 * junto al ejecutor; una que faltara saldría en la prueba como FIFO expandida distinta: build/t93/b/prueba_fifo.sh). */
#include <stddef.h> /* offsetof */

#include "../gfx/gxmtx.h"
extern void gxmtx_ejecutar(const GxmtxOrden* o) __attribute__((weak));
extern unsigned gxmtx_matrices(const GxmtxOrden* o) __attribute__((weak)); /* solo se llama desde gxmtx_diferir: con gxmtx.o enlazado */

#define GXMTX_CAB ((uint32_t)offsetof(GxmtxOrden, m)) /* tipo, ni, bits, ids, peso y relleno: 24 bytes */
static uint64_t pseudo_escritas, pseudo_expandidas;
static uint64_t cob_tipo[8], cob_bit[8][10], cob_w[2], cob_ni[2]; /* T9.3 (B): cobertura de lo expandido */

void gxmtx_diferir(const GxmtxOrden* o) {
    unsigned k = gxmtx_matrices(o) & 7u;
    uint32_t n = GXMTX_CAB, t;

    for (unsigned i = 0; i < 3; i++) n += (k >> i & 1u) * (uint32_t)sizeof o->m[0];
    t = GXFIFO_PSEUDO_CAB + n;
    pseudo_escritas++;
    if (gx_fifo.modo == GXFIFO_DESCARTAR) { /* nadie la va a leer: ni se escribe ni se ejecuta; solo cuenta, como gxfifo_put */
        gx_fifo.total += t;
        return;
    }
    if (gx_fifo.modo != GXFIFO_BUFER) { /* gancho: quien escucha espera los bytes de GX de verdad */
        pseudo_escritas--;
        gxmtx_ejecutar(o);
        return;
    }
    gx_fifo.total += t;
    if (gx_fifo.cap - gx_fifo.len < t) gxfifo_crecer(t);
    {
        uint8_t* p = gx_fifo.buf + gx_fifo.len;
        p[0] = (uint8_t)GXFIFO_PSEUDO_OP, p[1] = (uint8_t)(GXFIFO_PSEUDO_MTX | k), p[2] = (uint8_t)(n >> 8), p[3] = (uint8_t)n;
        p += GXFIFO_PSEUDO_CAB;
        memcpy(p, o, GXMTX_CAB);
        p += GXMTX_CAB;
        for (unsigned i = 0; i < 3; i++)
            if (k >> i & 1u) memcpy(p, o->m[i], sizeof o->m[i]), p += sizeof o->m[i];
        gx_fifo.len += t;
    }
}

int gxfifo_expandir(unsigned sub, const uint8_t* carga, uint32_t n, const uint8_t** out, uint32_t* len) {
    static GxmtxOrden o;  /* la orden desempaquetada (alineada; las matrices que no van, a cero) */
    static uint8_t* ebuf; /* el búfer de la expansión: se reutiliza */
    static uint32_t ecap;
    static int dentro;
    unsigned k = sub & 7u;
    uint32_t esperado = GXMTX_CAB;
    GxFifo g;

    for (unsigned i = 0; i < 3; i++) esperado += (k >> i & 1u) * (uint32_t)sizeof o.m[0];
    if ((sub & ~7u) != GXFIFO_PSEUDO_MTX || n != esperado || gxmtx_ejecutar == NULL || dentro) return -1;
    memset(&o, 0, sizeof o);
    memcpy(&o, carga, GXMTX_CAB);
    carga += GXMTX_CAB;
    for (unsigned i = 0; i < 3; i++)
        if (k >> i & 1u) memcpy(o.m[i], carga, sizeof o.m[i]), carga += sizeof o.m[i];
    g = gx_fifo;
    gx_fifo.modo = GXFIFO_BUFER, gx_fifo.gancho = NULL, gx_fifo.buf = ebuf, gx_fifo.cap = ecap, gx_fifo.len = 0;
    dentro = 1;
    gxmtx_ejecutar(&o);
    dentro = 0;
    ebuf = gx_fifo.buf, ecap = gx_fifo.cap;
    *out = ebuf;
    *len = gx_fifo.len;
    gx_fifo = g; /* total, frames, búfer y modo de antes: la expansión no ha escrito nada en la FIFO del frame */
    pseudo_expandidas++;
    { /* RKO (26/11/26 13:27) — T9.3 (B): la cobertura de lo expandido (gxfifo_pseudo_cobertura) */
        unsigned t = o.tipo < 8 ? o.tipo : 0;
        cob_tipo[t]++;
        for (unsigned i = 0; i < 10; i++) cob_bit[t][i] += o.bits >> i & 1u;
        if (t == GXMTX_MEZCLA_SUMA) cob_w[o.w < 1.0f ? 0 : 1]++;
        cob_ni[o.ni & 1u]++;
    }
    return 0;
}

uint64_t gxfifo_pseudo_escritas(void) { return pseudo_escritas; }
uint64_t gxfifo_pseudo_expandidas(void) { return pseudo_expandidas; }

/* RKO (26/11/26 13:27) — T9.3 (B): qué casos del ejecutor ha cubierto la expansión (la prueba de prueba_fifo.sh tiene que pasar por todos: rígidos,
 * piel compartida, envolventes con peso < 1 y ≥ 1, nodos, normales y textura, NI 0/1). Una línea: por tipo, cuántas y cuántas con cada bit. */
int gxfifo_pseudo_cobertura(char* txt, size_t n) {
    static const char* const TIPO[8] = {"?", "CARGA", "NODO", "MEZCLA_INI", "MEZCLA_SUMA", "PIEL", "?6", "?7"};
    static const char* const BIT[10] = {"POS", "INV", "NRM", "TEX", "CONCAT", "ACUM", "ENV", "NODO", "N1", "N2"};
    size_t l = 0;
    int k = snprintf(txt, n, "cobertura de O1 diferido: NI=0 %" PRIu64 ", NI=1 %" PRIu64 "; pesos < 1 %" PRIu64 ", >= 1 %" PRIu64,
                     cob_ni[0], cob_ni[1], cob_w[0], cob_w[1]);
    if (k < 0) return k;
    l = (size_t)k < n ? (size_t)k : n;
    for (unsigned t = 0; t < 8; t++) {
        if (!cob_tipo[t]) continue;
        k = snprintf(txt + l, n - l, "; %s %" PRIu64, TIPO[t], cob_tipo[t]);
        if (k > 0) l = l + (size_t)k < n ? l + (size_t)k : n;
        for (unsigned i = 0; i < 10; i++)
            if (cob_bit[t][i]) {
                k = snprintf(txt + l, n - l, " %s=%" PRIu64, BIT[i], cob_bit[t][i]);
                if (k > 0) l = l + (size_t)k < n ? l + (size_t)k : n;
            }
    }
    return (int)l;
}

const uint8_t* gxfifo_frame(uint32_t* len) {
    static const uint8_t vacio[1];

    if (len) *len = gx_fifo.modo == GXFIFO_BUFER ? gx_fifo.len : 0;
    return gx_fifo.buf ? gx_fifo.buf : vacio; /* nunca NULL: memcmp/fwrite con 0 bytes siguen siendo válidos */
}

void gxfifo_nuevo_frame(void) {
    gx_fifo.len = 0;
    gx_fifo.frames++;
}

/* ---------------------------------------------------------------- scon4-core ---- */
/* SCON4_GXFIFO=descartar|bufer (por defecto descartar: nada cambia) y SCON4_GXFIFO_LOG=FICHERO: una línea por frame,
 * «frame bytes hash»:
 *  - frame: el número que pasó el límite que abrió el frame (en scon4-core, el frame lógico de 0x80223460, la 1.ª columna de
 *    SCON4_PAD_LOG en el mismo gancho: las dos tablas se cruzan por ese número). Lo escrito antes del primer límite va en
 *    una línea de comentario «# inicio bytes hash».
 *  - bytes: los del frame (en modo descartar, los contados en gx_fifo.total).
 *  - hash: FNV-1a de 64 bits de los bytes del frame tal cual (BE, como los recibiría la GPU), en 16 cifras hexadecimales;
 *    «-» en modo descartar (no se guardan).
 * El frame abierto al salir (no terminado) no se escribe. Cada línea se vacía al escribirla (fflush; setvbuf con _IOLBF
 * no vale igual en el CRT de Windows): si el port muere, la última línea está completa (lección de T7.4 con las
 * grabaciones del mando). */
static FILE* reg;          /* SCON4_GXFIFO_LOG */
static int reg_abierto;    /* ya hubo un límite: el frame en curso tiene número */
static uint32_t reg_frame; /* número del frame en curso */
static uint64_t reg_total0; /* gx_fifo.total al empezarlo */

uint64_t gxfifo_fnv1a64(const uint8_t* p, uint32_t n) {
    uint64_t h = 0xCBF29CE484222325ull;

    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

/* RKO (23/10/26 21:10) — T7.8: el diagnóstico por frame (os/gxfifo_entorno.h; scon4-core, SCON4_GXFIFO_GXDEC) */
/* RKO (24/10/26 19:22) — T7.10 (A1): varias ranuras (la 0, la de gxfifo_diag; las demás, de gxfifo_diag_anadir, en orden), el
 * contexto de la línea y el límite en la copia de pantalla (SCON4_GXFIFO_LIMITE) */
static GxFifoDiag diag[GXFIFO_DIAG_MAX];
static GxFifoContexto contexto;
static int limite_modo = GXFIFO_LIMITE_COPIA;
static uint32_t copias;     /* copias al XFB que han cerrado un frame */
static uint32_t cola;       /* gxfifo_cola(): solo durante un límite de copia */
static int cola_avisada;

void gxfifo_diag(GxFifoDiag f) { diag[0] = f; }

int gxfifo_diag_anadir(GxFifoDiag f) {
    for (int i = 1; i < GXFIFO_DIAG_MAX; i++)
        if (!diag[i]) {
            diag[i] = f;
            return 0;
        }
    return -1;
}

void gxfifo_contexto(GxFifoContexto f) { contexto = f; }
int gxfifo_limite_modo(void) { return limite_modo; }
uint32_t gxfifo_copias(void) { return copias; }
uint32_t gxfifo_cola(void) { return cola; }

void gxfifo_nota(const char* texto) {
    if (reg) {
        fprintf(reg, "# %s\n", texto);
        fflush(reg);
    } else {
        fprintf(stderr, "scon4: %s\n", texto);
    }
}

void gxfifo_entorno_cerrar(void) {
    memset(diag, 0, sizeof diag); /* T7.8; T7.10 (A1): todas las ranuras, el contexto y la cuenta de copias */
    contexto = NULL;
    copias = cola = 0;
    cola_avisada = 0;
    limite_modo = GXFIFO_LIMITE_COPIA;
    if (reg) fclose(reg);
    reg = NULL;
    reg_abierto = 0;
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
    reg_total0 = gx_fifo.total;
}

int gxfifo_entorno(void) {
    const char* v = getenv("SCON4_GXFIFO");
    const char* path = getenv("SCON4_GXFIFO_LOG");
    const char* lim = getenv("SCON4_GXFIFO_LIMITE"); /* T7.10 (A1) */
    int modo = GXFIFO_DESCARTAR;

    gxfifo_entorno_cerrar();
    if (lim && *lim) {
        if (strcmp(lim, "copia") == 0) limite_modo = GXFIFO_LIMITE_COPIA;
        else if (strcmp(lim, "pad") == 0) limite_modo = GXFIFO_LIMITE_PAD;
        else {
            fprintf(stderr, "scon4: SCON4_GXFIFO_LIMITE: «%s» no vale (copia | pad)\n", lim);
            return 2;
        }
    }
    if (v && *v) {
        if (strcmp(v, "descartar") == 0) modo = GXFIFO_DESCARTAR;
        else if (strcmp(v, "bufer") == 0 || strcmp(v, "búfer") == 0) modo = GXFIFO_BUFER;
        else {
            fprintf(stderr, "scon4: SCON4_GXFIFO: «%s» no vale (descartar | bufer)\n", v);
            return 2;
        }
    }
    if (path && *path) {
        reg = fopen(path, "w");
        if (!reg) {
            fprintf(stderr, "scon4: SCON4_GXFIFO_LOG: no se puede crear %s\n", path);
            return 2;
        }
        if (limite_modo == GXFIFO_LIMITE_PAD) /* la de T7.7-T7.9, byte a byte */
            fprintf(reg, "# RKO — SCON4_GXFIFO_LOG (T7.7), modo %s: frame bytes hash (FNV-1a 64 de los bytes BE del frame; "
                         "- sin modo búfer). frame = frame lógico del gancho de HSD_PadRenewMasterStatus, como SCON4_PAD_LOG\n",
                    modo == GXFIFO_BUFER ? "bufer" : "descartar");
        else /* T7.10 (A1) */
            fprintf(reg, "# RKO — SCON4_GXFIFO_LOG (T7.10), modo %s, límite copia: frame bytes hash (FNV-1a 64 de los bytes "
                         "BE del frame; - sin modo búfer). frame = número de copia del EFB al XFB desde 0 (GXCopyDisp, como "
                         "los frames del grabador de Dolphin); # inicio = hasta la primera copia\n",
                    modo == GXFIFO_BUFER ? "bufer" : "descartar");
        fflush(reg);
    }
    gxfifo_modo(modo, NULL);
    reg_total0 = gx_fifo.total;
    return 0;
}

int gxfifo_por_frame(void) { return gx_fifo.modo == GXFIFO_BUFER || reg != NULL; }

void gxfifo_limite(uint32_t frame) {
    /* RKO (23/10/26 21:10) — T7.8: con diagnóstico, su texto va al final de la línea del frame (o a stderr sin
     * registro); sin él, la línea es la de T7.7 byte a byte */
    /* RKO (24/10/26 19:22) — T7.10 (A1): cada ranura escribe tras la anterior (con un espacio si las dos dicen algo) y el
     * contexto, si lo hay, va antes que todas; sin contexto y con una sola ranura, la línea es la de T7.9 */
    char extra[512], ctx[128];
    size_t l = 0;

    extra[0] = ctx[0] = '\0';
    for (int i = 0; i < GXFIFO_DIAG_MAX; i++) {
        uint32_t n;
        const uint8_t* p;
        int sp = 0;

        if (!diag[i]) continue;
        p = gxfifo_frame(&n);
        if (l > 0 && l + 2 < sizeof extra) extra[l++] = ' ', extra[l] = '\0', sp = 1;
        if (l + 1 >= sizeof extra) break;
        diag[i](reg_frame, !reg_abierto, p, n, extra + l, sizeof extra - l);
        extra[sizeof extra - 1] = '\0';
        if (sp && extra[l] == '\0') extra[--l] = '\0'; /* no dijo nada: fuera el espacio */
        else l = strlen(extra);
    }
    if (contexto) {
        contexto(ctx, sizeof ctx);
        ctx[sizeof ctx - 1] = '\0';
    }
    if (reg) {
        uint32_t n;
        const uint8_t* p = gxfifo_frame(&n);
        uint64_t bytes = gx_fifo.modo == GXFIFO_BUFER ? (uint64_t)n : gx_fifo.total - reg_total0;

        if (reg_abierto) fprintf(reg, "%" PRIu32 " %" PRIu64, reg_frame, bytes);
        else fprintf(reg, "# inicio %" PRIu64, bytes);
        if (gx_fifo.modo == GXFIFO_BUFER) fprintf(reg, " %016" PRIx64, gxfifo_fnv1a64(p, n));
        else fputs(" -", reg);
        if (ctx[0]) fprintf(reg, " %s", ctx);
        if (extra[0]) fprintf(reg, " %s", extra);
        fputc('\n', reg);
        fflush(reg);
    } else if (extra[0]) {
        if (reg_abierto)
            fprintf(stderr, "scon4: gxfifo frame %" PRIu32 ":%s%s %s\n", reg_frame, ctx[0] ? " " : "", ctx, extra);
        else
            fprintf(stderr, "scon4: gxfifo inicio:%s%s %s\n", ctx[0] ? " " : "", ctx, extra);
    }
    reg_abierto = 1;
    reg_frame = frame;
    reg_total0 = gx_fifo.total;
    gxfifo_nuevo_frame();
}

/* RKO (24/10/26 19:22) — T7.10 (A1): el límite en la copia de pantalla (os/gxfifo_entorno.h). Las condiciones son las del
 * after_frame_event de Dolphin (BPStructs.cpp, BP 0x52 con copy_to_xfb): paso (BP 0x4D << 5) distinto de 0 y, si el
 * rectángulo se sale del EFB (640×528), que su origen caiga dentro; si no, Dolphin no cierra el frame y aquí tampoco.
 * La cola (los BP de GXCopyDisp detrás del BP 0x52) se comprueba en modo búfer contra los bytes, si no es 0: tiene que ser
 * una serie de BP (0x61 + 4 bytes) precedida de un BP 0x52 con el bit 14; si no, se toma 0 y se avisa una vez. */
#define GXFIFO_EFB_ANCHO 640u
#define GXFIFO_EFB_ALTO 528u

static uint32_t cola_comprobada(uint32_t c) {
    uint32_t n, k;
    const uint8_t* p = gxfifo_frame(&n);
    int ok = c % 5 == 0 && c + 5 <= n;

    /* sin cola no hay nada que mover; sin bytes que mirar, tampoco (la cola solo le importa al volcado, que pide búfer) */
    if (c == 0 || gx_fifo.modo != GXFIFO_BUFER) return c;
    for (k = 0; ok && k <= c; k += 5) ok = p[n - c - 5 + k] == 0x61;
    ok = ok && p[n - c - 4] == 0x52 && (p[n - c - 2] & 0x40) != 0; /* BP 0x52, bit 14 (byte 2 de los 24 bits, bit 6) */
    if (ok) return c;
    if (!cola_avisada) {
        cola_avisada = 1;
        fprintf(stderr, "scon4: gxfifo: la copia %" PRIu32 " no acaba en BP 0x52 + %" PRIu32 " bytes de BP; se toma cola 0\n",
                copias, c);
    }
    return 0;
}

void gxfifo_copia_xfb(uint32_t src, uint32_t size, uint32_t stride, uint32_t c) {
    uint32_t izq = src & 0x3FF, arr = (src >> 10) & 0x3FF;
    uint32_t der = izq + (size & 0x3FF) + 1, aba = arr + ((size >> 10) & 0x3FF) + 1;

    if (limite_modo != GXFIFO_LIMITE_COPIA || !gxfifo_por_frame()) return;
    if ((stride & 0x3FF) == 0) return;
    if ((der > GXFIFO_EFB_ANCHO || aba > GXFIFO_EFB_ALTO) && (izq >= GXFIFO_EFB_ANCHO || arr >= GXFIFO_EFB_ALTO)) return;
    cola = cola_comprobada(c);
    gxfifo_limite(copias++);
    cola = 0;
}
