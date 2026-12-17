/* RKO (12/11/26 21:35) — T7.22 (A): arnés de referencia de tools/tdol/test_fd.py. Monta RAMs de consola AL AZAR (con los casos límite de
 * vd_ok: ChrP, MotPlayer, nodos, tablas y matrices al borde de MEM1 o fuera) sobre el main.dol cargado, y en cada «frame» llama al
 * framedata.c REAL del port (libscon4_os de build/port-linux-gcc: visor_leer + el formateo del TSV), así que las filas esperadas son
 * las del port byte a byte. Vuelca las zonas que cambia cada frame para que test_fd.py las cargue en su intérprete PowerPC y ejecute
 * allí el stub @fd. No usa nada del juego más que el main.dol que le pasan (nada se versiona: todo va a la carpeta de salida).
 * Uso: test_fd_ref MAIN.DOL SALIDA_DIR N_FRAMES SEMILLA   → SALIDA_DIR/ref.fd.tsv y SALIDA_DIR/ram.bin
 * ram.bin: por frame, 'FRAM' u32 n_zonas, y n × (dir u32, largo u32, bytes) en big-endian. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guestmem.h"

int gos_framedata_init(void);
void gos_framedata_frame(void);

#define ZONA_A 0x80300000u /* luchadores, nodos, tablas, matrices: 128 KiB */
#define ZONA_A_LEN 0x20000u
#define ZONA_B 0x817F0000u /* lo de los bordes: los últimos 64 KiB de MEM1 */
#define ZONA_B_LEN 0x10000u
#define FIN 0x81800000u

static unsigned long long st;
static u32 rnd(void) {
    st = st * 6364136223846793005ull + 1442695040888963407ull;
    return (u32)(st >> 32);
}
static u32 rn(u32 n) { return rnd() % n; }
static void w32(u32 a, u32 v) { DP(gu32, a)->v = v; }
static void wf(u32 a, f32 v) { DP(gf32, a)->v = v; }

/* float «normal» (sin desnormales ni NaN): signo, mantisa al azar y exponente en [−7, 22] (de ~0.01 a ~4e6) */
static f32 fal(void) {
    float m = (float)(rnd() & 0xFFFFFF) / 16777216.0f + 1.0f;
    int e = (int)rn(30) - 7;
    float v = m;

    while (e > 0) v *= 2.0f, e--;
    while (e < 0) v *= 0.5f, e++;
    return (rnd() & 1) ? -v : v;
}

/* palabra de relleno: enteros pequeños, −1, floats, ceros o cualquier cosa (alguna vez NaN o infinito) */
static u32 relleno(void) {
    u32 k = rn(10);
    union { f32 f; u32 u; } x;

    if (k < 3) return rn(400);
    if (k == 3) return 0xFFFFFFFFu;
    if (k < 6) { x.f = fal(); return x.u; }
    if (k == 6) return 0;
    if (k == 7) return rn(256) << 8;
    return rnd();
}

static u32 cursor; /* reparto de ZONA_A */
static u32 pide(u32 n) {
    u32 a = cursor;

    cursor += (n + 0x1F) & ~0x1Fu;
    if (cursor > ZONA_A + ZONA_A_LEN) { cursor = ZONA_A; a = ZONA_A; cursor += (n + 0x1F) & ~0x1Fu; }
    return a;
}

/* puntero a una zona de n bytes: válida, fuera de MEM1, al borde (justo cabe) o al borde + 4 (no cabe) */
static u32 puntero(u32 n, u32* valido) {
    u32 k = rn(20);

    *valido = 1;
    if (k < 14) return pide(n);
    if (k == 14) return FIN - n;           /* cabe justo */
    *valido = 0;
    if (k == 15) return FIN - n + 4;       /* se sale */
    if (k == 16) return 0;
    if (k == 17) return 0x7FFFFFF0u;
    if (k == 18) return 0x81800000u;
    /* RKO (12/11/26 22:36) — T7.22 (R): cualquier dirección, pero alineada a 4: los punteros del juego lo están siempre y el port (vd_u32/vd_f32)
     * lee palabras; desalineada, la build con UBSan (tools/check.sh) aborta en visor_data.c («misaligned address») */
    return rnd() & ~3u;
}

static void matriz(u32 m) {
    int i;

    for (i = 0; i < 12; i++) wf(m + 4u * (u32)i, (i % 5 == 0) ? 1.0f + fal() * 0.001f : fal());
}

static void tabla(u32 node) {
    static const s32 ns[] = {-1, 0, 1, 2, 3, 5, 8, 11, 16, 0x40, 0x41};
    s32 n = ns[rn(sizeof ns / sizeof ns[0])];
    u32 v, tab, i;

    if (rn(4) == 0) n = (s32)rn(13);
    tab = (n > 0 && n <= 0x40) ? puntero((u32)n * 0x40u, &v) : pide(0x40);
    if (rn(12) == 0 && n > 0 && n <= 0x40) tab = FIN - (u32)n * 0x40u + 0x40u; /* la última entrada se sale */
    w32(node + 0x34, (u32)n), w32(node + 0x3C, tab);
    if (!(n > 0 && n <= 0x40)) return;
    for (i = 0; i < (u32)n; i++) {
        u32 e = tab + 0x40u * i, m, mv, k, w;

        if (e + 0x40u > FIN || e < 0x80000000u) break;
        w = (rn(3) == 0 ? 1u + rn(3) : 0) | (rn(2) ? 4u : 0) | (rn(3) == 0 ? 8u : 0) | (rn(2) ? 0x800u : 0) |
            (rn(5) == 0 ? 0x10000u : 0) | (rn(4) == 0 ? (rnd() & 0xFF0F0000u) : 0);
        m = puntero(0x30, &mv);
        if (mv) matriz(m);
        w32(e, w), w32(e + 4, m), w32(e + 8, rn(6) == 0 ? rnd() : rn(40));
        wf(e + 0x2C, rn(8) == 0 ? -fal() : fal());
        for (k = 0; k < 6; k++) wf(e + 0x20 + 4u * k, rn(10) == 0 ? fal() * 1000.0f : fal() * 0.01f);
    }
}

static void luchador(u32 c) {
    u32 k, v, mp, nd;

    for (k = 0; k < 0xA08; k += 4) w32(c + k, relleno());
    w32(c + 0x1C, rn(10) == 0 ? (u32)((s32)rn(60) - 10) : rn(42));
    mp = puntero(0x20, &v);
    if (v) w32(mp + 0xC, rn(6) == 0 ? relleno() : *(u32*)&(f32){fal()});
    w32(c + 0x114, mp);
    nd = puntero(0x40, &v);
    if (v) tabla(nd);
    w32(c + 0x168, nd);
    nd = puntero(0x40, &v);
    if (v) tabla(nd);
    w32(c + 0x16C, nd);
    if (rn(3)) w32(c + 0x15C, rn(2) ? 0xFFFFFFFFu : 0);
    for (k = 0; k < 6; k++) { /* temporizadores: −1, múltiplos de 0x100 o con decimales */
        static const u32 off[] = {0x258, 0x2B0, 0x2AC, 0x2B4, 0x238, 0x8CC};
        u32 r = rn(3);

        w32(c + off[k], r == 0 ? 0xFFFFFFFFu : r == 1 ? rn(200) << 8 : rn(60000));
    }
}

static void zona(FILE* f, u32 a, u32 n) {
    unsigned char h[8];

    h[0] = a >> 24, h[1] = a >> 16, h[2] = a >> 8, h[3] = a, h[4] = n >> 24, h[5] = n >> 16, h[6] = n >> 8, h[7] = n;
    fwrite(h, 1, 8, f);
    fwrite(gmem_host(a), 1, n, f);
}

int main(int argc, char** argv) {
    FILE *d, *ram;
    char ruta[1024];
    unsigned char hd[0x100];
    int fr, nfr, i;

    if (argc < 5) {
        fprintf(stderr, "uso: test_fd_ref MAIN.DOL SALIDA_DIR N_FRAMES SEMILLA\n");
        return 2;
    }
    nfr = atoi(argv[3]);
    st = strtoull(argv[4], NULL, 0);
    if (gmem_init() != 0) return 1;
    /* el main.dol: sus secciones en la RAM (la tabla de nombres de 0x80208800 y sus cadenas) */
    if (!(d = fopen(argv[1], "rb")) || fread(hd, 1, 0x100, d) != 0x100) return 1;
    for (i = 0; i < 18; i++) {
        u32 o = (u32)hd[4 * i] << 24 | hd[4 * i + 1] << 16 | hd[4 * i + 2] << 8 | hd[4 * i + 3];
        u32 a = (u32)hd[0x48 + 4 * i] << 24 | hd[0x49 + 4 * i] << 16 | hd[0x4A + 4 * i] << 8 | hd[0x4B + 4 * i];
        u32 n = (u32)hd[0x90 + 4 * i] << 24 | hd[0x91 + 4 * i] << 16 | hd[0x92 + 4 * i] << 8 | hd[0x93 + 4 * i];

        if (!n || a < 0x80000000u || a + n > FIN) continue;
        fseek(d, o, SEEK_SET);
        if (fread(gmem_host(a), 1, n, d) != n) return 1;
    }
    fclose(d);
    snprintf(ruta, sizeof ruta, "%s/ref.fd.tsv", argv[2]);
    setenv("SCON4_FRAMEDATA", ruta, 1);
    if (gos_framedata_init() != 1) return 1;
    snprintf(ruta, sizeof ruta, "%s/ram.bin", argv[2]);
    if (!(ram = fopen(ruta, "wb"))) return 1;
    for (fr = 0; fr < nfr; fr++) {
        u32 k = rn(10), sv;
        unsigned char h[8] = {'F', 'R', 'A', 'M', 0, 0, 0, 4};

        memset(gmem_host(ZONA_A), 0, ZONA_A_LEN);
        memset(gmem_host(ZONA_B), 0, ZONA_B_LEN);
        cursor = ZONA_A;
        w32(0x80223460u, 1u + rn(1000000));
        w32(0x80223470u, k < 6 ? 6u : k < 8 ? 7u : rn(10));
        for (i = 0; i < 12; i++) {
            u32 c = puntero(0xA08, &sv);

            if (rn(4) == 0) c = 0, sv = 0;
            w32(0x802283F8u + 4u * (u32)i, c);
            if (sv) luchador(c);
        }
        fwrite(h, 1, 8, ram);
        zona(ram, 0x80223460u, 0x14);
        zona(ram, 0x802283F8u, 0x30);
        zona(ram, ZONA_A, ZONA_A_LEN);
        zona(ram, ZONA_B, ZONA_B_LEN);
        gos_framedata_frame();
    }
    fclose(ram);
    printf("test_fd_ref: %d frames → %s/ref.fd.tsv, %s/ram.bin\n", nfr, argv[2], argv[2]);
    return 0;
}
