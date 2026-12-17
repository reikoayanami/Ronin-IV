/* RKO (23/10/26 19:32) — T7.7: la FIFO de GX del port (include/guest/gxfifo.h, port/src/os/gxfifo.c): los tres modos
 * (descartar, búfer, gancho), el orden de bytes de cada tipo (u8/s8/u16/s16/u32/s32 con negativos y extremos, f32 con −0,
 * NaN con y sin carga, subnormales e infinitos), el búfer que crece por duplicación con frames grandes (y los abort por
 * pasar de 4 GiB o quedarse sin memoria), gxfifo_nuevo_frame, el gancho en orden, el cambio de modo, SCON4_GXFIFO y
 * SCON4_GXFIFO_LOG («frame bytes hash», os/gxfifo_entorno.h) y GXPosition2f32/GXColor4u8 de os/gx.c, que escriben por
 * la FIFO como el inline del SDK. Argumento: carpeta para los registros de prueba (dentro de build/). */
/* RKO (24/10/26 19:29) — T7.10 (A1): + el límite de frame en la copia de pantalla (SCON4_GXFIFO_LIMITE, gxfifo_copia_xfb desde el
 * GXCopyDisp de verdad con la RAM de consola: numeración desde 0, «# inicio», la cola tras el BP 0x52, las condiciones de
 * Dolphin, la cola que no cuadra, el modo pad, descartar sin registro y el gancho sin nada de más), las ranuras de diagnóstico
 * (gxfifo_diag_anadir) y el contexto de la línea. */
#include <inttypes.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __linux__
#include <sys/prctl.h>
#endif
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "game/sdk.h"
#include "guest/gxfifo.h"
#include "os/gxfifo_entorno.h"
#include "dolvars.h"  /* T7.10 (A1): DV_ADDR_guest___GXData */
#include "guestmem.h" /* T7.10 (A1): gmem_init, para GXCopyDisp */

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static float f32_de(uint32_t b) {
    float f;
    memcpy(&f, &b, 4);
    return f;
}

/* el frame en curso tiene exactamente estos bytes */
static void frame_es(const uint8_t* esp, uint32_t n, int linea) {
    uint32_t len;
    const uint8_t* p = gxfifo_frame(&len);

    if (len != n || memcmp(p, esp, n) != 0) {
        fprintf(stderr, "FALLO %s:%d: frame de %" PRIu32 " bytes, se esperaban %" PRIu32 ":", __FILE__, linea, len, n);
        for (uint32_t i = 0; i < len && i < 64; i++) fprintf(stderr, " %02x", p[i]);
        fputc('\n', stderr);
        fallos++;
    }
}
#define FRAME_ES(...)                                                     \
    do {                                                                  \
        static const uint8_t esp_[] = {__VA_ARGS__};                      \
        frame_es(esp_, (uint32_t)sizeof(esp_), __LINE__);                 \
    } while (0)

/* --------------------------------------------------------------- gancho ---- */
static uint32_t g_v[256], g_n[256], g_cuenta;
static void gancho(uint32_t v, uint32_t n) {
    if (g_cuenta < 256) g_v[g_cuenta] = v, g_n[g_cuenta] = n;
    g_cuenta++;
}

/* la misma secuencia de todos los tipos, para el modo búfer y el gancho */
static const uint32_t nan_bits[] = {0x7FC00000u, 0x7FA12345u, 0xFFC00001u, 0xFF800001u};
static void escribir_todo(void) {
    gxfifo_u8(0xAB), gxfifo_u8(0x00), gxfifo_u8(0xFF);
    gxfifo_s8(-1), gxfifo_s8(-128), gxfifo_s8(127), gxfifo_s8(0x12);
    gxfifo_u16(0x1234), gxfifo_u16(0xFFFF), gxfifo_u16(0x8000);
    gxfifo_s16(-2), gxfifo_s16(-32768), gxfifo_s16(32767), gxfifo_s16(0x0102);
    gxfifo_u32(0xDEADBEEFu), gxfifo_u32(0x00000001u);
    gxfifo_s32(-1), gxfifo_s32(INT32_MIN), gxfifo_s32(0x01020304), gxfifo_s32(-0x01020304);
    gxfifo_f32(1.0f), gxfifo_f32(-0.0f), gxfifo_f32(0.0f), gxfifo_f32(-1.5f);
    for (unsigned i = 0; i < sizeof(nan_bits) / sizeof(nan_bits[0]); i++) gxfifo_f32(f32_de(nan_bits[i]));
    gxfifo_f32(f32_de(0x00000001u)), gxfifo_f32(f32_de(0x807FFFFFu)); /* subnormales: sin FTZ/DAZ, bits intactos */
    gxfifo_f32(f32_de(0x7F800000u)), gxfifo_f32(f32_de(0xFF800000u)); /* ±inf */
}
#define TODO_BYTES                                                                                                  \
    0xAB, 0x00, 0xFF, 0xFF, 0x80, 0x7F, 0x12, 0x12, 0x34, 0xFF, 0xFF, 0x80, 0x00, 0xFF, 0xFE, 0x80, 0x00, 0x7F, 0xFF,  \
        0x01, 0x02, 0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00,    \
        0x01, 0x02, 0x03, 0x04, 0xFE, 0xFD, 0xFC, 0xFC, 0x3F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,    \
        0x00, 0x00, 0xBF, 0xC0, 0x00, 0x00, 0x7F, 0xC0, 0x00, 0x00, 0x7F, 0xA1, 0x23, 0x45, 0xFF, 0xC0, 0x00, 0x01,    \
        0xFF, 0x80, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x80, 0x7F, 0xFF, 0xFF, 0x7F, 0x80, 0x00, 0x00, 0xFF, 0x80,    \
        0x00, 0x00
#define TODO_N 93u

static void prueba_descartar(void) {
    uint64_t t0;
    uint32_t len = 123;

    CHECK(gx_fifo.modo == GXFIFO_DESCARTAR); /* por defecto, sin llamar a nada */
    CHECK(gx_fifo.buf == NULL && gx_fifo.len == 0 && gx_fifo.cap == 0 && gx_fifo.frames == 0 && gx_fifo.total == 0);
    t0 = gx_fifo.total;
    escribir_todo();
    CHECK(gx_fifo.total - t0 == TODO_N);
    CHECK(gx_fifo.len == 0 && gx_fifo.buf == NULL); /* no guarda nada ni reserva memoria */
    CHECK(gxfifo_frame(&len) != NULL && len == 0);
    CHECK(gxfifo_frame(NULL) != NULL);
}

static void prueba_bufer(void) {
    uint64_t t0 = gx_fifo.total;

    gxfifo_modo(GXFIFO_BUFER, NULL);
    escribir_todo();
    FRAME_ES(TODO_BYTES);
    CHECK(gx_fifo.total - t0 == TODO_N);
    /* cambiar de modo vacía el búfer y no toca total */
    gxfifo_modo(GXFIFO_BUFER, NULL);
    FRAME_ES();
    CHECK(gx_fifo.total - t0 == TODO_N);
    gxfifo_u32(0x11223344u);
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
    {
        uint32_t len = 7;
        gxfifo_frame(&len);
        CHECK(len == 0); /* en descartar, len = 0 */
    }
    gxfifo_modo(GXFIFO_BUFER, NULL);
    FRAME_ES();
}

static void prueba_gancho(void) {
    static const struct { uint32_t v, n; } esp[] = {
        {0xAB, 1}, {0x00, 1}, {0xFF, 1}, {0xFF, 1}, {0x80, 1}, {0x7F, 1}, {0x12, 1},
        {0x1234, 2}, {0xFFFF, 2}, {0x8000, 2}, {0xFFFE, 2}, {0x8000, 2}, {0x7FFF, 2}, {0x0102, 2},
        {0xDEADBEEFu, 4}, {1, 4}, {0xFFFFFFFFu, 4}, {0x80000000u, 4}, {0x01020304u, 4}, {0xFEFDFCFCu, 4},
        {0x3F800000u, 4}, {0x80000000u, 4}, {0, 4}, {0xBFC00000u, 4},
        {0x7FC00000u, 4}, {0x7FA12345u, 4}, {0xFFC00001u, 4}, {0xFF800001u, 4},
        {0x00000001u, 4}, {0x807FFFFFu, 4}, {0x7F800000u, 4}, {0xFF800000u, 4},
    };
    const uint32_t nesp = (uint32_t)(sizeof(esp) / sizeof(esp[0]));
    uint64_t t0 = gx_fifo.total;
    uint32_t len0;

    gxfifo_modo(GXFIFO_BUFER, NULL);
    gxfifo_u8(0x55);
    len0 = gx_fifo.len;
    gxfifo_modo(GXFIFO_GANCHO, gancho);
    CHECK(gx_fifo.len == 0 && len0 == 1);
    g_cuenta = 0;
    t0 = gx_fifo.total;
    escribir_todo();
    CHECK(g_cuenta == nesp);
    for (uint32_t i = 0; i < nesp && i < g_cuenta; i++)
        if (g_v[i] != esp[i].v || g_n[i] != esp[i].n) {
            fprintf(stderr, "FALLO gancho: escritura %" PRIu32 " = (0x%08" PRIx32 ", %" PRIu32 "), se esperaba (0x%08" PRIx32
                            ", %" PRIu32 ")\n", i, g_v[i], g_n[i], esp[i].v, esp[i].n);
            fallos++;
        }
    CHECK(gx_fifo.total - t0 == TODO_N);
    CHECK(gx_fifo.len == 0); /* el gancho no toca el búfer */
    {
        uint32_t len = 9;
        gxfifo_frame(&len);
        CHECK(len == 0);
    }
    /* gancho NULL: no hace nada (ni falla) y sigue contando */
    gxfifo_modo(GXFIFO_GANCHO, NULL);
    t0 = gx_fifo.total;
    gxfifo_u32(1), gxfifo_u8(2);
    CHECK(gx_fifo.total - t0 == 5);
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
}

/* GXPosition2f32 y GXColor4u8 de os/gx.c: como el inline del SDK (stfs x, stfs y; stb r, g, b, a) */
static void prueba_gx(void) {
    gxfifo_modo(GXFIFO_BUFER, NULL);
    GXPosition2f32(1.0f, -2.5f);
    GXColor4u8(0x10, 0x20, 0x30, 0xFF);
    GXPosition2f32(-0.0f, f32_de(0x7FA12345u));
    FRAME_ES(0x3F, 0x80, 0x00, 0x00, 0xC0, 0x20, 0x00, 0x00, 0x10, 0x20, 0x30, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x7F, 0xA1,
             0x23, 0x45);
    gxfifo_modo(GXFIFO_GANCHO, gancho);
    g_cuenta = 0;
    GXColor4u8(1, 2, 3, 4);
    GXPosition2f32(0.5f, 2.0f);
    CHECK(g_cuenta == 6);
    CHECK(g_v[0] == 1 && g_v[1] == 2 && g_v[2] == 3 && g_v[3] == 4 && g_n[0] == 1 && g_n[3] == 1);
    CHECK(g_v[4] == 0x3F000000u && g_n[4] == 4 && g_v[5] == 0x40000000u && g_n[5] == 4);
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
}

/* frames grandes: el búfer crece por duplicación desde 64 KiB y conserva lo escrito; nuevo_frame lo vacía */
static uint32_t patron(uint32_t i) { return i * 0x9E3779B1u ^ 0x5A5A0000u; }
static void prueba_crecer(void) {
    const uint32_t n32 = 5u * 1024u * 1024u + 3u; /* 20 MiB y pico en u32 */
    uint32_t f0, len, cap1, i, malos = 0;
    const uint8_t* p;
    uint64_t t0 = gx_fifo.total;

    gxfifo_modo(GXFIFO_BUFER, NULL);
    f0 = gx_fifo.frames;
    gxfifo_u8(0xEE); /* desalinea: 1 + 4·n */
    for (i = 0; i < n32; i++) gxfifo_u32(patron(i));
    gxfifo_u16(0xBEEF);
    p = gxfifo_frame(&len);
    CHECK(len == 1u + 4u * n32 + 2u);
    CHECK(gx_fifo.cap >= gx_fifo.len);
    CHECK(gx_fifo.cap % (64u * 1024u) == 0 && (gx_fifo.cap & (gx_fifo.cap - 1)) == 0); /* 64 KiB · 2^k */
    CHECK(gx_fifo.cap < 2u * len);                                                    /* no más del doble */
    CHECK(p[0] == 0xEE && p[len - 2] == 0xBE && p[len - 1] == 0xEF);
    for (i = 0; i < n32; i++) {
        const uint8_t* q = p + 1 + 4 * i;
        uint32_t v = patron(i);
        if (q[0] != (uint8_t)(v >> 24) || q[1] != (uint8_t)(v >> 16) || q[2] != (uint8_t)(v >> 8) || q[3] != (uint8_t)v)
            malos++;
    }
    CHECK(malos == 0);
    CHECK(gx_fifo.total - t0 == len);
    cap1 = gx_fifo.cap;
    /* nuevo frame: vacío, frames + 1, el mismo búfer para el siguiente (sin crecer si cabe) */
    gxfifo_nuevo_frame();
    CHECK(gx_fifo.frames == f0 + 1 && gx_fifo.len == 0);
    gxfifo_frame(&len);
    CHECK(len == 0);
    for (i = 0; i < 1000; i++) gxfifo_s16((int16_t)-i);
    p = gxfifo_frame(&len);
    CHECK(len == 2000 && gx_fifo.cap == cap1 && p[2] == 0xFF && p[3] == 0xFF && p[1998] == 0xFC && p[1999] == 0x19);
    /* gxfifo_crecer a mano: con sitio no cambia nada; sin sitio, cabe justo lo pedido */
    gxfifo_crecer(16);
    CHECK(gx_fifo.cap == cap1);
    gxfifo_crecer(cap1);
    CHECK(gx_fifo.cap >= 2000u + cap1 && gx_fifo.len == 2000);
    p = gxfifo_frame(&len);
    CHECK(len == 2000 && p[2] == 0xFF && p[1999] == 0x19); /* realloc conserva lo escrito */
    gxfifo_nuevo_frame();
    gxfifo_nuevo_frame();
    CHECK(gx_fifo.frames == f0 + 3);
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
    CHECK(gx_fifo.frames == f0 + 3); /* cambiar de modo no cuenta frames */
}

/* lo que tiene que acabar en abort: en un hijo, que termine con SIGABRT */
static int hijo_aborta(void (*f)(void)) {
    pid_t pid;
    int st = 0;

    fflush(NULL);
    pid = fork();
    if (pid == 0) {
#ifdef __linux__
        prctl(PR_SET_DUMPABLE, 0, 0, 0, 0); /* sin volcado de memoria (systemd-coredump) por el abort esperado */
#endif
        f();
        _exit(0); /* no abortó */
    }
    if (pid < 0 || waitpid(pid, &st, 0) != pid) return 0;
    return WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT;
}
static void aborta_4gib(void) {
    gxfifo_modo(GXFIFO_BUFER, NULL);
    gxfifo_u32(1);
    gxfifo_crecer(UINT32_MAX - 2u); /* 4 + (2^32 − 3) > 2^32 − 1 */
}
static void aborta_sin_memoria(void) {
    struct rlimit rl = {256u << 20, 256u << 20}; /* 256 MiB de espacio de direcciones: un frame de 1 GiB no cabe */

    if (setrlimit(RLIMIT_AS, &rl) != 0) _exit(3);
    gxfifo_modo(GXFIFO_BUFER, NULL);
    gxfifo_crecer(1u << 30);
}
static void aborta_modo(void) { gxfifo_modo(7, NULL); }
static void prueba_abort(void) {
    fprintf(stderr, "(tres mensajes de abort esperados)\n");
    CHECK(hijo_aborta(aborta_4gib));
    CHECK(hijo_aborta(aborta_sin_memoria));
    CHECK(hijo_aborta(aborta_modo));
}

/* -------------------------------------------- SCON4_GXFIFO y SCON4_GXFIFO_LOG ---- */
static uint64_t fnv_ref(const uint8_t* p, size_t n) {
    uint64_t h = 14695981039346656037ull;
    for (size_t i = 0; i < n; i++) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h;
}

/* lee el registro: las líneas sin la cabecera (la 1.ª, «# RKO …»), unidas con '\n' */
static int leer_registro(const char* path, char* out, size_t cap, char* cabecera, size_t ccap) {
    FILE* f = fopen(path, "r");
    char l[512];
    size_t n = 0;
    int primera = 1;

    if (!f) return -1;
    out[0] = cabecera[0] = 0;
    while (fgets(l, sizeof l, f)) {
        if (primera) {
            snprintf(cabecera, ccap, "%s", l);
            primera = 0;
            continue;
        }
        n += (size_t)snprintf(out + n, cap - n, "%s", l);
        if (n >= cap) break;
    }
    fclose(f);
    return 0;
}

static void prueba_entorno(const char* carpeta) {
    char path[1024], esperado[2048], leido[2048], cab[512];
    static const uint8_t a[] = {0x61};
    static const uint8_t foobar[] = {'f', 'o', 'o', 'b', 'a', 'r'};
    uint8_t ini[3] = {0x01, 0x02, 0x03}, fa[7], fb[4 * 300];
    uint32_t i;

    /* FNV-1a 64: vectores conocidos y la referencia */
    CHECK(gxfifo_fnv1a64(a, 0) == 0xCBF29CE484222325ull);
    CHECK(gxfifo_fnv1a64(a, 1) == 0xAF63DC4C8601EC8Cull);
    CHECK(gxfifo_fnv1a64(foobar, 6) == 0x85944171F73967E8ull);

    /* sin variables: descartar, sin límite por frame */
    unsetenv("SCON4_GXFIFO");
    unsetenv("SCON4_GXFIFO_LOG");
    gxfifo_modo(GXFIFO_BUFER, NULL);
    CHECK(gxfifo_entorno() == 0);
    CHECK(gx_fifo.modo == GXFIFO_DESCARTAR && !gxfifo_por_frame());
    setenv("SCON4_GXFIFO", "descartar", 1);
    CHECK(gxfifo_entorno() == 0 && gx_fifo.modo == GXFIFO_DESCARTAR && !gxfifo_por_frame());
    setenv("SCON4_GXFIFO", "bufer", 1);
    CHECK(gxfifo_entorno() == 0 && gx_fifo.modo == GXFIFO_BUFER && gxfifo_por_frame()); /* búfer sin registro */
    setenv("SCON4_GXFIFO", "búfer", 1);
    CHECK(gxfifo_entorno() == 0 && gx_fifo.modo == GXFIFO_BUFER);
    /* errores: valor que no vale y fichero que no se puede crear */
    fprintf(stderr, "(dos mensajes de SCON4_GXFIFO esperados)\n");
    setenv("SCON4_GXFIFO", "gancho", 1);
    CHECK(gxfifo_entorno() == 2);
    setenv("SCON4_GXFIFO", "bufer", 1);
    snprintf(path, sizeof path, "%s/no/existe/registro.txt", carpeta);
    setenv("SCON4_GXFIFO_LOG", path, 1);
    CHECK(gxfifo_entorno() == 2);

    /* búfer + registro: «# inicio», frames con bytes, uno vacío y el abierto al salir (no se escribe) */
    for (i = 0; i < sizeof fa; i++) fa[i] = (uint8_t)(0xA0 + i);
    for (i = 0; i < 300; i++) fb[4 * i] = (uint8_t)(i >> 24), fb[4 * i + 1] = (uint8_t)(i >> 16),
                               fb[4 * i + 2] = (uint8_t)(i >> 8), fb[4 * i + 3] = (uint8_t)i;
    snprintf(path, sizeof path, "%s/bufer.log", carpeta);
    setenv("SCON4_GXFIFO_LOG", path, 1);
    CHECK(gxfifo_entorno() == 0 && gx_fifo.modo == GXFIFO_BUFER && gxfifo_por_frame());
    {
        uint32_t fr0 = gx_fifo.frames;

        gxfifo_u8(1), gxfifo_u16(0x0203);
        gxfifo_limite(100);
        for (i = 0; i < sizeof fa; i++) gxfifo_u8(fa[i]);
        gxfifo_limite(101);
        gxfifo_limite(102);
        for (i = 0; i < 300; i++) gxfifo_s32((int32_t)i);
        gxfifo_limite(0xFFFFFFFFu);
        gxfifo_u32(0x12345678u); /* frame abierto al cerrar: no sale */
        CHECK(gx_fifo.frames == fr0 + 4);
    }
    gxfifo_entorno_cerrar();
    CHECK(gx_fifo.modo == GXFIFO_DESCARTAR && !gxfifo_por_frame());
    snprintf(esperado, sizeof esperado,
             "# inicio 3 %016" PRIx64 "\n100 7 %016" PRIx64 "\n101 0 %016" PRIx64 "\n102 1200 %016" PRIx64 "\n",
             fnv_ref(ini, 3), fnv_ref(fa, sizeof fa), fnv_ref(fa, 0), fnv_ref(fb, sizeof fb));
    CHECK(leer_registro(path, leido, sizeof leido, cab, sizeof cab) == 0);
    CHECK(strncmp(cab, "# RKO", 5) == 0 && strstr(cab, "modo bufer") != NULL);
    if (strcmp(leido, esperado) != 0) {
        fprintf(stderr, "FALLO registro (búfer):\n--- leído\n%s--- esperado\n%s", leido, esperado);
        fallos++;
    }

    /* descartar + registro: bytes contados por total, hash «-» */
    snprintf(path, sizeof path, "%s/descartar.log", carpeta);
    setenv("SCON4_GXFIFO_LOG", path, 1);
    setenv("SCON4_GXFIFO", "descartar", 1);
    CHECK(gxfifo_entorno() == 0 && gx_fifo.modo == GXFIFO_DESCARTAR && gxfifo_por_frame());
    gxfifo_limite(5);
    GXPosition2f32(1.0f, 2.0f);
    GXColor4u8(1, 2, 3, 4);
    gxfifo_limite(6);
    gxfifo_limite(7);
    gxfifo_f32(3.0f);
    gxfifo_limite(8);
    gxfifo_entorno_cerrar();
    CHECK(leer_registro(path, leido, sizeof leido, cab, sizeof cab) == 0);
    CHECK(strstr(cab, "modo descartar") != NULL);
    if (strcmp(leido, "# inicio 0 -\n5 12 -\n6 0 -\n7 4 -\n") != 0) {
        fprintf(stderr, "FALLO registro (descartar):\n%s", leido);
        fallos++;
    }
    unsetenv("SCON4_GXFIFO");
    unsetenv("SCON4_GXFIFO_LOG");
}

/* ------------------------------------ T7.10 (A1): el límite en la copia y las ranuras ---- */
/* RKO (24/10/26 19:29) — T7.10 (A1) */
#define GXD_PRUEBA 0x80245800u /* __GXData en la RAM de consola (el puntero de DV_ADDR_guest___GXData) */
void GXCopyDisp(void* dst, int clear); /* os/gx/gx_framebuf.c (como la declara src/game/video.c) */
static void wr32(uint32_t a, uint32_t v) { DP(gu32, a)->v = v; }

/* ranuras de prueba: guardan lo que ven y escriben su texto */
static uint32_t d_frame[16], d_n[16], d_cola[16], d_ini[16], d_llamadas;
static void diag_a(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    (void)p;
    if (d_llamadas < 16) d_frame[d_llamadas] = frame, d_n[d_llamadas] = n, d_cola[d_llamadas] = gxfifo_cola(),
                         d_ini[d_llamadas] = (uint32_t)inicio;
    d_llamadas++;
    snprintf(extra, cap, "A%" PRIu32, gxfifo_cola());
}
static void diag_vacio(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    (void)frame, (void)inicio, (void)p, (void)n, (void)extra, (void)cap;
}
static void diag_c(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    (void)frame, (void)inicio, (void)p, (void)n;
    snprintf(extra, cap, "C");
}
static void ctx_prueba(char* t, size_t cap) { snprintf(t, cap, "7 3"); }

/* el estado de la copia en __GXData: zmode 0x40000017 (Z con LEQUAL), cmode0 0x410004A3 (mezcla), peCtrl 0x43000041 (bit 6:
 * Z antes de texturas) y la copia de 640×480 con paso 0x28; con borrado, GXCopyDisp manda 11 BP, 3 de ellos tras el 0x52 */
static void gx_copia_prueba(void) {
    wr32(DV_ADDR_guest___GXData, GXD_PRUEBA);
    wr32(GXD_PRUEBA + 0x1D8, 0x40000017u);
    wr32(GXD_PRUEBA + 0x1D0, 0x410004A3u);
    wr32(GXD_PRUEBA + 0x1DC, 0x43000041u);
    wr32(GXD_PRUEBA + 0x1E0, 0x49000000u);
    wr32(GXD_PRUEBA + 0x1E4, 0x4A077E7Fu);
    wr32(GXD_PRUEBA + 0x1E8, 0x4D000028u);
    wr32(GXD_PRUEBA + 0x1EC, 0x00000000u);
}

static void prueba_limite(const char* carpeta) {
    char path[1024], leido[2048], cab[512], esperado[1024];
    uint32_t n0, len, k;

    if (gmem_init() != 0) {
        fprintf(stderr, "FALLO gmem_init\n");
        fallos++;
        return;
    }
    gx_copia_prueba();
    /* SCON4_GXFIFO_LIMITE: por defecto copia; pad; lo que no vale */
    unsetenv("SCON4_GXFIFO_LIMITE");
    unsetenv("SCON4_GXFIFO_LOG");
    setenv("SCON4_GXFIFO", "bufer", 1);
    CHECK(gxfifo_entorno() == 0 && gxfifo_limite_modo() == GXFIFO_LIMITE_COPIA);
    setenv("SCON4_GXFIFO_LIMITE", "pad", 1);
    CHECK(gxfifo_entorno() == 0 && gxfifo_limite_modo() == GXFIFO_LIMITE_PAD);
    setenv("SCON4_GXFIFO_LIMITE", "copia", 1);
    CHECK(gxfifo_entorno() == 0 && gxfifo_limite_modo() == GXFIFO_LIMITE_COPIA);
    fprintf(stderr, "(un mensaje de SCON4_GXFIFO_LIMITE esperado)\n");
    setenv("SCON4_GXFIFO_LIMITE", "retrace", 1);
    CHECK(gxfifo_entorno() == 2);

    /* copia + búfer + registro, con tres ranuras (una vacía) y contexto */
    setenv("SCON4_GXFIFO_LIMITE", "copia", 1);
    snprintf(path, sizeof path, "%s/copia.log", carpeta);
    setenv("SCON4_GXFIFO_LOG", path, 1);
    CHECK(gxfifo_entorno() == 0 && gxfifo_por_frame());
    gxfifo_diag(diag_a);
    CHECK(gxfifo_diag_anadir(diag_vacio) == 0 && gxfifo_diag_anadir(diag_c) == 0 && gxfifo_diag_anadir(diag_c) == 0);
    CHECK(gxfifo_diag_anadir(diag_c) == -1); /* GXFIFO_DIAG_MAX = 4: la 0 y tres más */
    gxfifo_contexto(ctx_prueba);
    d_llamadas = 0;
    gxfifo_u8(0x00), gxfifo_u8(0x00);                    /* dos NOP antes de la primera copia */
    gx_copia_prueba();
    GXCopyDisp(GP_RAW(void, 0x80100000u), 1);           /* copia 0: cierra «# inicio» (2 + 55 bytes) */
    CHECK(gxfifo_copias() == 1 && gxfifo_cola() == 0);  /* la cola solo vale durante el límite */
    for (k = 0; k < 7; k++) gxfifo_u8(0x00);
    GXCopyDisp(GP_RAW(void, 0x80100000u), 1);           /* copia 1: cierra el frame 0 (7 + 55) */
    gx_copia_prueba();
    wr32(GXD_PRUEBA + 0x1DC, 0x43000001u);               /* sin el bit 6 de peCtrl: cola de 10 */
    GXCopyDisp(GP_RAW(void, 0x80100000u), 1);           /* copia 2: cierra el frame 1 (9 BP: 45) */
    gxfifo_u8(0x00);
    GXCopyDisp(GP_RAW(void, 0x80100000u), 0);           /* sin borrado: cola 0 (1 + 5 BP: 26) */
    CHECK(gxfifo_copias() == 4 && d_llamadas == 4);
    CHECK(d_ini[0] == 1 && d_n[0] == 57 && d_cola[0] == 15);
    CHECK(d_ini[1] == 0 && d_frame[1] == 0 && d_n[1] == 62 && d_cola[1] == 15);
    CHECK(d_ini[2] == 0 && d_frame[2] == 1 && d_n[2] == 45 && d_cola[2] == 10);
    CHECK(d_ini[3] == 0 && d_frame[3] == 2 && d_n[3] == 26 && d_cola[3] == 0);
    /* las condiciones de Dolphin: paso 0, o rectángulo fuera con el origen fuera, no cierran; fuera con el origen dentro, sí */
    n0 = gxfifo_copias();
    gxfifo_copia_xfb(0x49000000u, 0x4A077E7Fu, 0x4D000000u, 0);
    gxfifo_copia_xfb(0x49000000u | 640u, 0x4A077E7Fu, 0x4D000028u, 0);           /* izquierda 640 */
    gxfifo_copia_xfb(0x49000000u | (528u << 10), 0x4A077E7Fu, 0x4D000028u, 0);   /* arriba 528 */
    CHECK(gxfifo_copias() == n0);
    gxfifo_copia_xfb(0x49000000u | 600u, 0x4A077E7Fu, 0x4D000028u, 0);           /* se sale por la derecha, origen dentro */
    CHECK(gxfifo_copias() == n0 + 1);
    /* una cola que no cuadra con los bytes (no hay BP 0x52 delante): 0 y un aviso */
    fprintf(stderr, "(un aviso de cola esperado)\n");
    gxfifo_u8(0x61), gxfifo_u32(0x41000000u);
    gxfifo_copia_xfb(0x49000000u, 0x4A077E7Fu, 0x4D000028u, 5);
    CHECK(d_llamadas == 6 && d_cola[5] == 0 && d_n[5] == 5);
    gxfifo_entorno_cerrar();
    CHECK(gxfifo_copias() == 0 && gxfifo_limite_modo() == GXFIFO_LIMITE_COPIA);
    CHECK(leer_registro(path, leido, sizeof leido, cab, sizeof cab) == 0);
    CHECK(strstr(cab, "(T7.10)") != NULL && strstr(cab, "límite copia") != NULL && strstr(cab, "modo bufer") != NULL);
    /* las líneas: frame bytes hash, contexto «7 3» y los textos de las ranuras (la vacía no deja espacio de más) */
    {
        char l0[128];
        int ok = 1;
        const char* q = leido;
        static const char* const esp[] = {"# inicio 57 ", " 7 3 A15 C C\n", "0 62 ", " 7 3 A15 C C\n", "1 45 ", " 7 3 A10 C C\n",
                                          "2 26 ", " 7 3 A0 C C\n",  "3 0 ",  " 7 3 A0 C C\n",  "4 5 ",  " 7 3 A0 C C\n"};

        for (k = 0; k < 12 && ok; k += 2) {
            const char* e = strchr(q, '\n');

            if (!e) { ok = 0; break; }
            snprintf(l0, sizeof l0, "%.*s", (int)(e - q + 1), q);
            ok = strncmp(l0, esp[k], strlen(esp[k])) == 0 && strlen(l0) > strlen(esp[k + 1]) &&
                 strcmp(l0 + strlen(l0) - strlen(esp[k + 1]), esp[k + 1]) == 0;
            if (!ok) fprintf(stderr, "FALLO línea %u del registro de copia: «%s»\n", k / 2, l0);
            q = e + 1;
        }
        CHECK(ok && *q == '\0');
    }

    /* pad: GXCopyDisp no corta y la cabecera es la de T7.7-T7.9 */
    setenv("SCON4_GXFIFO_LIMITE", "pad", 1);
    snprintf(path, sizeof path, "%s/pad.log", carpeta);
    setenv("SCON4_GXFIFO_LOG", path, 1);
    CHECK(gxfifo_entorno() == 0);
    gx_copia_prueba();
    GXCopyDisp(GP_RAW(void, 0x80100000u), 1);
    CHECK(gxfifo_copias() == 0);
    gxfifo_frame(&len);
    CHECK(len == 55);
    gxfifo_limite(9);
    gxfifo_entorno_cerrar();
    CHECK(leer_registro(path, leido, sizeof leido, cab, sizeof cab) == 0);
    CHECK(strstr(cab, "(T7.7)") != NULL && strstr(cab, "HSD_PadRenewMasterStatus") != NULL);
    snprintf(esperado, sizeof esperado, "# inicio 55 ");
    CHECK(strncmp(leido, esperado, strlen(esperado)) == 0 && strchr(leido, '\n') == leido + strlen(leido) - 1);

    /* descartar sin registro (lo de siempre): GXCopyDisp no llama a nada, solo cuenta sus bytes */
    unsetenv("SCON4_GXFIFO");
    unsetenv("SCON4_GXFIFO_LOG");
    unsetenv("SCON4_GXFIFO_LIMITE");
    CHECK(gxfifo_entorno() == 0 && !gxfifo_por_frame());
    {
        uint32_t fr = gx_fifo.frames;
        uint64_t t = gx_fifo.total;

        gx_copia_prueba();
        GXCopyDisp(GP_RAW(void, 0x80100000u), 1);
        CHECK(gx_fifo.frames == fr && gx_fifo.total - t == 55 && gxfifo_copias() == 0);
    }
    /* gancho (ppcdiff --fifo): las 11 escrituras de GXCopyDisp, ni una más */
    g_cuenta = 0;
    gxfifo_modo(GXFIFO_GANCHO, gancho);
    gx_copia_prueba();
    GXCopyDisp(GP_RAW(void, 0x80100000u), 1);
    CHECK(g_cuenta == 22 && gxfifo_copias() == 0); /* 11 BP = 11 × (u8 + u32) */
    CHECK(g_n[14] == 1 && g_v[14] == 0x61 && g_v[15] == 0x52004800u); /* el BP 0x52: borrar (11) y al XFB (14) */
    gxfifo_modo(GXFIFO_DESCARTAR, NULL);
    gmem_shutdown();
}

int main(int argc, char** argv) {
    const char* carpeta = argc > 1 ? argv[1] : ".";

    mkdir(carpeta, 0755);
    prueba_descartar();
    prueba_bufer();
    prueba_gancho();
    prueba_gx();
    prueba_crecer();
    prueba_abort();
    prueba_entorno(carpeta);
    prueba_limite(carpeta); /* T7.10 (A1) */
    if (fallos) {
        fprintf(stderr, "test_gxfifo: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxfifo: OK (total %" PRIu64 " bytes, %" PRIu32 " frames)\n", gx_fifo.total, gx_fifo.frames);
    return 0;
}
