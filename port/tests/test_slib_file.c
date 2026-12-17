/* RKO (27/09/26 01:35) — T5.1: game/slib_file.c compilada en el port (C) sobre el OSAlloc de port/src/os.
 * - SLIB_OSAlloc/SLIB_OSFree reservan del heap de HSD_GetHeap y llevan la cuenta en lbl_80276FF8 (RAM de consola,
 *   big-endian: se comprueban los bytes);
 * - F_GetMode devuelve el modo que trae el DOL cargado; F_IsFile(NULL) = 0; SLIB_Return_0 = 0;
 * - una función sin portar (SLIB_UnsupportedFileMode) → UNIMPL estricto aborta (en un hijo).
 * RKO (27/09/26 15:31) — T5.38: SLIB_UnsupportedFileMode* ya están portadas (devuelven 0); la sin portar es ahora
 *   display_system_message (dibuja con GX).
 * RKO (30/10/26 09:30) — T5.79 (P4): display_system_message ya tiene C; la sin portar es ahora h4m_play
 *   (vídeo HVQM4, F8: sigue en stub hasta entonces), con el prototipo de include/game/game.h.
 * RKO (22/11/26 23:45) — T8.19 (B): h4m_play ya tiene C (movie_sub_HVQM.c): con SCON4_VIDEOS apagada (por defecto) vuelve sin más, y
 *   encendida, mientras falte el reproductor, se porta como el stub UNIMPL (estricto: aborta). Se prueban los dos caminos, cada uno en un hijo. */
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/videos.h" /* RKO (22/11/26 23:45) — T8.19 (B) */

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

void h4m_play(int movie, int a, int b);
static int heap = -1;
/* RKO (26/09/26 21:37) — T5.13: HSD_GetHeap es la real (HSD initialize.c): se fija su variable del DOL */
#define HSD_HEAP_VAR 0x80276D60u

static u32 be32_at(u32 a) {
    const u8* p = gmem_host(a);
    return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    void* lo = OSInitAlloc(gmem_host(0x80400000u), gmem_host(0x80800000u), 1);
    heap = OSCreateHeap(lo, gmem_host(0x80800000u));
    DP(gs32, HSD_HEAP_VAR)->v = heap;
    CHECK(heap == 0);

    s32 before = lbl_80276FF8.v;
    CHECK((u32)before == be32_at(0x80276FF8u)); /* se lee en big-endian */
    u8* p = SLIB_OSAlloc(0x100);
    CHECK(p && GADDR(p) == GADDR(lo) + 0x20); /* primera celda del heap + cabecera */
    CHECK(lbl_80276FF8.v == before + 1 && be32_at(0x80276FF8u) == (u32)(before + 1));
    u8* q = SLIB_OSAlloc(0x40);
    CHECK(q && q > p);
    SLIB_OSFree(p);
    SLIB_OSFree(q);
    CHECK(lbl_80276FF8.v == before);
    CHECK(SLIB_OSAlloc(0x100) == p); /* el heap vuelve a estar entero (fusión de celdas libres) */

    u32 mode_word = be32_at(0x80276FFCu);
    CHECK(F_GetMode() == (s16)(mode_word >> 16));
    CHECK(F_IsFile(NULL) == 0 && SLIB_Return_0(NULL, NULL, 0) == 0);
    CHECK(SLIB_UnsupportedFileMode((char*)"x") == 0 && SLIB_UnsupportedFileMode_2((char*)"x") == 0);
    /* RKO (26/09/26 20:08) — T5.6: F_SetMode; el modo 1 llamaría a fn_8000ED3C (sin portar) */
    s16 mode = F_GetMode();
    F_SetMode(2);
    CHECK(F_GetMode() == 2 && (be32_at(0x80276FFCu) >> 16) == 2);
    F_SetMode(mode);

    int st;
    pid_t pid = fork();
    if (pid == 0) { /* RKO (22/11/26 23:45) — T8.19 (B): vídeos apagados (por defecto): vuelve, como el blr de SCON4 */
        freopen("/dev/null", "w", stderr);
        h4m_play(0, 1, 0);
        _exit(0);
    }
    waitpid(pid, &st, 0);
    CHECK(WIFEXITED(st) && WEXITSTATUS(st) == 0);
    pid = fork();
    /* RKO (23/11/26 18:55) — T8.23 (B): con H4M_PLAY_ENTERO = 1, encendidos ya no es el stub UNIMPL (h4m_play reproduce de verdad: lo prueba
     * `scon4-core video reproductor` y el juego entero, no esta prueba sin hilos ni SO); aquí, la otra mitad de la puerta: encendidos y
     * SCON4() (el blr de la entrada en SG4JDA) → vuelve sin tocar nada */
    if (pid == 0) {
        freopen("/dev/null", "w", stderr);
        gos_videos_fijar(1);
        gmem_scon4 = 1;
        h4m_play(0, 1, 0);
        _exit(0);
    }
    waitpid(pid, &st, 0);
    CHECK(WIFEXITED(st) && WEXITSTATUS(st) == 0);

    printf("test_slib_file: %s (modo %d, contador %d)\n", fails ? "FALLO" : "OK", F_GetMode(), (int)before);
    gmem_shutdown();
    return fails != 0;
}
