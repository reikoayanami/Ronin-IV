/* RKO (14/11/26 09:00) — T8.1 (B): AR y ARQ del SDK en el port (port/src/os/aram.c) con el sonido apagado y encendido, sobre el DOL
 * de la ISO (arranque con boot_from_iso; las variables __AR_* y __ARQ* son las de .sbss del DOL):
 *   - APAGADO (sin gos_sonido_fijar): ARInit, ARQInit, ARAlloc ×3, ARGetBaseAddress, ARGetSize, ARRegisterDMACallback y ARStartDMA
 *     devuelven 0 y no escriben NADA en la RAM de consola (MEM1 entera y GOS_STATE, byte a byte); ARQPostRequest copia y llama al
 *     callback sin tocar el ARQRequest ni la cola;
 *   - ENCENDIDO: la secuencia del juego (SOUND_Init + AudioInit): ARInit(lbl_80241A78 + 0x430, 8) = 0x4000, ARAlloc(0x600000) =
 *     0x4000, ARAlloc(0x100000) = 0x604000, ARAlloc(0x600000) = 0x704000; la tabla de longitudes, __AR_FreeBlocks 8 → 5,
 *     ARGetSize = 16 MiB, ARGetBaseAddress = 0x4000, 0x800000D0, ARInit repetido = 0x4000 sin cambios; ARQInit (bloques de 0x1000,
 *     __AR_Callback = la ISR de ARQ, 0x80178B00);
 *   - ARQ encendido: prioridad alta (como SLIB) con su callback (dirección del ARQRequest), el ARQRequest escrito como en la consola y
 *     la cola vacía al acabar; prioridad baja de 0x1800 B en dos bloques (longitud 0xFFFFF800 y origen/destino + 0x2000 al acabar);
 *     sin callback → __ARQCallbackHack (0x80178AFC); una petición encolada desde el callback de otra (ARAM → RAM) se sirve después. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define G32(a) (((gu32*)gmem_host(a))->v)

/* las del SDK (aram.c), con los tipos del host */
typedef void (*ARCallback)(void);
ARCallback ARRegisterDMACallback(ARCallback callback);
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length);
u32 ARAlloc(u32 length);
u32 ARInit(void* stack_index_addr, u32 num_entries);
u32 ARGetBaseAddress(void);
u32 ARGetSize(void);
void ARQInit(void);

#define MEM1_LO 0x80000000u
#define MEM1_SIZE 0x01800000u
#define GOS_STATE 0x81FF0000u
#define GOS_STATE_SIZE 0x1000u
#define TABLA (0x80241A78u + 0x430u) /* tabla de longitudes que el juego pasa a ARInit */
#define AR_VARS 0x802776C0u          /* __AR_Callback … __ARQ_init_flag */
#define AR_SIZE_V (AR_VARS + 0x04)
#define AR_INTERNAL (AR_VARS + 0x08)
#define AR_EXPANSION (AR_VARS + 0x0C)
#define AR_SP (AR_VARS + 0x10)
#define AR_FREE (AR_VARS + 0x14)
#define AR_BLEN (AR_VARS + 0x18)
#define AR_INIT (AR_VARS + 0x1C)
#define Q_HI (AR_VARS + 0x20)
#define Q_TAIL_HI (AR_VARS + 0x24)
#define Q_LO (AR_VARS + 0x28)
#define Q_TAIL_LO (AR_VARS + 0x2C)
#define P_HI (AR_VARS + 0x30)
#define P_LO (AR_VARS + 0x34)
#define CB_HI (AR_VARS + 0x38)
#define CB_LO (AR_VARS + 0x3C)
#define CHUNK (AR_VARS + 0x40)
#define ARQ_INIT (AR_VARS + 0x44)

#define REQ_A 0x80700000u /* ARQRequest de prueba (0x20 B cada uno) */
#define REQ_B 0x80700020u
#define REQ_C 0x80700040u
#define REQ_D 0x80700060u
#define BUF 0x80701000u   /* datos en MEM1 */
#define BUF2 0x80705000u

static u32 llamadas[8], nllamadas;
static void cb_registro(u32 request) {
    if (nllamadas < 8) llamadas[nllamadas] = request;
    nllamadas++;
}
static void cb_anida(u32 request) { /* desde la ISR: pide otra copia (ARAM → RAM) de baja prioridad */
    cb_registro(request);
    ARQPostRequest(gmem_host(REQ_D), 7, ARQ_TYPE_ARAM_TO_MRAM, 0, 0x604000u, BUF2, 0x40, cb_registro);
}

static void apagado(void) {
    u8* antes = malloc(MEM1_SIZE);
    u8* est = malloc(GOS_STATE_SIZE);
    memcpy(antes, gmem_host(MEM1_LO), MEM1_SIZE);
    memcpy(est, gmem_host(GOS_STATE), GOS_STATE_SIZE);

    CHECK(gos_sonido() == 0);
    CHECK(ARInit(gmem_host(TABLA), 8) == 0);
    ARQInit();
    CHECK(ARAlloc(0x600000) == 0 && ARAlloc(0x100000) == 0 && ARAlloc(0x600000) == 0);
    CHECK(ARGetBaseAddress() == 0 && ARGetSize() == 0);
    CHECK(ARRegisterDMACallback((ARCallback)cb_registro) == NULL);
    ARStartDMA(ARQ_TYPE_MRAM_TO_ARAM, BUF, 0, 0x20);
    CHECK(memcmp(antes, gmem_host(MEM1_LO), MEM1_SIZE) == 0); /* nada escrito en MEM1 */
    CHECK(memcmp(est, gmem_host(GOS_STATE), GOS_STATE_SIZE) == 0);

    /* ARQPostRequest: copia y callback, sin escribir el ARQRequest ni la cola */
    for (int i = 0; i < 0x40; i++) ((u8*)gmem_host(BUF))[i] = (u8)(0xA0 + i);
    memcpy(antes, gmem_host(MEM1_LO), MEM1_SIZE);
    nllamadas = 0;
    ARQPostRequest(gmem_host(REQ_A), 1, ARQ_TYPE_MRAM_TO_ARAM, 1, BUF, 0x2000, 0x40, cb_registro);
    CHECK(nllamadas == 1 && llamadas[0] == REQ_A);
    CHECK(memcmp(gos_aram_host(0x2000), gmem_host(BUF), 0x40) == 0);
    CHECK(memcmp(antes, gmem_host(MEM1_LO), MEM1_SIZE) == 0);
    CHECK(memcmp(est, gmem_host(GOS_STATE), GOS_STATE_SIZE) == 0);
    free(antes);
    free(est);
}

static void encendido(void) {
    gos_sonido_fijar(1);
    CHECK(gos_sonido() == 1);
    CHECK(G32(AR_INIT) == 0 && G32(ARQ_INIT) == 0);

    /* SOUND_Init: ARInit, ARQInit, (AIInit), ARAlloc(0x600000), ARAlloc(0x100000) → fn_80010BF8; AudioInit: ARAlloc(0x600000) */
    CHECK(ARInit(gmem_host(TABLA), 8) == 0x4000);
    CHECK(G32(AR_SIZE_V) == 0x1000000 && G32(AR_INTERNAL) == 0x1000000 && G32(AR_EXPANSION) == 0);
    CHECK(G32(0x800000D0u) == 0x1000000);
    CHECK(G32(AR_SP) == 0x4000 && G32(AR_FREE) == 8 && G32(AR_BLEN) == TABLA && G32(AR_INIT) == 1);
    CHECK(G32(AR_VARS) == 0); /* __AR_Callback */
    ARQInit();
    CHECK(G32(ARQ_INIT) == 1 && G32(CHUNK) == 0x1000 && G32(AR_VARS) == 0x80178B00u); /* la ISR de ARQ */
    CHECK(G32(Q_HI) == 0 && G32(Q_LO) == 0 && G32(P_HI) == 0 && G32(P_LO) == 0 && G32(CB_HI) == 0 && G32(CB_LO) == 0);
    CHECK(ARAlloc(0x600000) == 0x4000);
    CHECK(ARAlloc(0x100000) == 0x604000);
    CHECK(ARAlloc(0x600000) == 0x704000);
    CHECK(G32(TABLA) == 0x600000 && G32(TABLA + 4) == 0x100000 && G32(TABLA + 8) == 0x600000 && G32(TABLA + 12) == 0);
    CHECK(G32(AR_SP) == 0xD04000 && G32(AR_FREE) == 5 && G32(AR_BLEN) == TABLA + 12);
    CHECK(ARGetSize() == 0x1000000 && ARGetBaseAddress() == 0x4000);
    CHECK(ARInit(gmem_host(TABLA), 8) == 0x4000 && G32(AR_SP) == 0xD04000 && G32(AR_FREE) == 5); /* ya iniciada */
    ARQInit(); /* ya iniciada: nada */
    CHECK(G32(AR_VARS) == 0x80178B00u && G32(CHUNK) == 0x1000);

    /* ARQ, prioridad alta (SLIB): copia, callback con el ARQRequest, ARQRequest como en la consola, cola vacía */
    u8* b = gmem_host(BUF);
    for (int i = 0; i < 0x2000; i++) b[i] = (u8)(i * 7 + 3);
    memset(gmem_host(REQ_A), 0xEE, 0x80);
    nllamadas = 0;
    ARQPostRequest(gmem_host(REQ_A), 5, ARQ_TYPE_MRAM_TO_ARAM, 1, BUF, 0x604000, 0x60, cb_registro);
    CHECK(nllamadas == 1 && llamadas[0] == REQ_A);
    CHECK(memcmp(gos_aram_host(0x604000), b, 0x60) == 0);
    CHECK(G32(REQ_A) == 0 && G32(REQ_A + 4) == 5 && G32(REQ_A + 8) == 0 && G32(REQ_A + 0xC) == 0xEEEEEEEEu); /* priority sin tocar */
    CHECK(G32(REQ_A + 0x10) == BUF && G32(REQ_A + 0x14) == 0x604000 && G32(REQ_A + 0x18) == 0x60);
    CHECK(G32(REQ_A + 0x1C) >= 0xFFF00000u); /* cb_registro: solo del port → dirección sintética */
    CHECK(G32(Q_HI) == 0 && G32(Q_TAIL_HI) == REQ_A && G32(P_HI) == 0 && G32(CB_HI) == 0);
    CHECK(G32(Q_LO) == 0 && G32(P_LO) == 0 && G32(CB_LO) == 0);
    CHECK(G32(0x81FF0300u) == 0); /* sin interrupción pendiente */

    /* prioridad baja de 0x1800 B: dos bloques (0x1000 + 0x800) y un solo callback */
    nllamadas = 0;
    ARQPostRequest(gmem_host(REQ_B), 2, ARQ_TYPE_MRAM_TO_ARAM, 0, BUF, 0x700000, 0x1800, cb_registro);
    CHECK(nllamadas == 1 && llamadas[0] == REQ_B);
    CHECK(memcmp(gos_aram_host(0x700000), b, 0x1800) == 0);
    CHECK(G32(REQ_B + 0x18) == 0xFFFFF800u && G32(REQ_B + 0x10) == BUF + 0x2000 && G32(REQ_B + 0x14) == 0x702000);
    CHECK(G32(Q_LO) == 0 && G32(Q_TAIL_LO) == REQ_B && G32(P_LO) == 0 && G32(CB_LO) == 0);

    /* sin callback: __ARQCallbackHack del DOL */
    ARQPostRequest(gmem_host(REQ_C), 3, ARQ_TYPE_MRAM_TO_ARAM, 1, BUF, 0x604100, 0x20, NULL);
    CHECK(G32(REQ_C + 0x1C) == 0x80178AFCu && G32(P_HI) == 0 && G32(CB_HI) == 0);

    /* una petición desde el callback de otra: se encola y se sirve al acabar la primera */
    memset(gmem_host(BUF2), 0, 0x40);
    nllamadas = 0;
    ARQPostRequest(gmem_host(REQ_A), 4, ARQ_TYPE_MRAM_TO_ARAM, 1, BUF + 0x100, 0x604000, 0x40, cb_anida);
    CHECK(nllamadas == 2 && llamadas[0] == REQ_A && llamadas[1] == REQ_D);
    CHECK(memcmp(gmem_host(BUF2), b + 0x100, 0x40) == 0); /* ARAM → RAM, con lo que copió la primera */
    CHECK(G32(REQ_D + 8) == 1 && G32(REQ_D + 0x18) == 0x40u - 0x1000u);
    CHECK(G32(P_HI) == 0 && G32(P_LO) == 0 && G32(CB_HI) == 0 && G32(CB_LO) == 0 && G32(Q_HI) == 0 && G32(Q_LO) == 0);
    CHECK(G32(0x81FF0300u) == 0);
    CHECK(ARRegisterDMACallback(NULL) != NULL && G32(AR_VARS) == 0); /* devuelve la ISR (puntero del host) */
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    apagado();
    encendido();
    if (fails) {
        fprintf(stderr, "test_aram: %d fallos\n", fails);
        return 1;
    }
    printf("test_aram: OK\n");
    return 0;
}
