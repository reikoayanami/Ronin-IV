/* RKO (26/09/26 21:03) — T5.10: OSInit del SDK en el port (lo que afecta al estado del juego), según zeldaret/tp
 * libs/dolphin/src/os/OS.c (CC0) y el asm de G4NJDA:
 *   - BootInfo = 0x80000000; BI2DebugFlag → bi2+0xC (bi2 lo coloca boot_from_iso) y su copia en 0x800030E8/E9;
 *     __PADSpec; __DVDLongFileNameFlag = 1;
 *   - arena: ArenaLo = BootInfo->arenaLo, o __ArenaLo, o (_stack_addr + 0x1F) & ~0x1F si el flag de depuración del
 *     bi2 es < 2 (lo normal); ArenaHi = BootInfo->arenaHi o __ArenaHi (valores del linker del DOL, ldscript.lcf);
 *   - ClearArena: arranque en frío (OSGetResetCode() sin el bit 31) → la arena a cero.
 * Lo demás (excepciones, interrupciones, caché, EXI/SI, SRAM, hilos, audio, protección de memoria, el mensaje
 * "Dolphin OS") no aplica al port o ya lo hace gos_init. Solo se inicializa una vez, como el original. */
#include <string.h>

#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "os/sonido.h" /* RKO (19/11/26 13:19) — T8.14 (D): gos_sram_arranque */

#define ARENA_LO_LINK  0x8028E580u /* __ArenaLo */
#define ARENA_HI_LINK  0x81700000u /* __ArenaHi */
#define STACK_ADDR     0x8028C578u /* _stack_addr */

#define G32(a) (DP(gu32, a)->v)
#define G8(a)  (DP(gu8, a)->v)

static int initialized;

/* RKO (17/11/26 14:44) — T8.7 (C): OSGetResetCode (OSReset.c, 8016AC00) tras el reinicio en caliente del port (OSResetSystem, abajo). El asm: si
 * __OSRebootParams.valid (0x802446F0), restartCode | 0x80000000; si no, el código del registro de reinicio de PI (0xCC003024, (r & ~7) >> 3).
 * En el port, __OSRebootParams es .bss del DOL (nadie lo escribe: siempre 0) y el «registro de PI» es codigo_reinicio: 0 en el arranque en
 * frío y, tras un reinicio, resetCode | 0x80000000 (lo que pide T8.7, REGLAS: el reinicio del port es una vuelta al arranque «como la
 * consola tras OSResetSystem», con el bit 31 de los reinicios). Lo único del juego que lo mira: CheckHotReset (m_main: con el bit 31,
 * DVDCheckDisk, que en el port siempre ve el disco) y ClearArena (OSInit, abajo; con la región guardada a 0, la arena se borra igual).
 * ppcdiff no puede compararla (el asm lee el registro de PI). Lo fija OSResetSystem; estado del juego (tools/estado_host.tsv). */
static u32 codigo_reinicio;

u32 OSGetResetCode(void) {
    if (G32(DV_ADDR_guest___OSRebootParams) != 0) return G32(DV_ADDR_guest___OSRebootParams + 4) | 0x80000000u;
    return codigo_reinicio;
}

void OSInit(void) {
    u32 bi2, flag_addr;

    if (initialized) return;
    initialized = 1;
    PPC_SET_NI(1); /* PPCSetFpNonIEEEMode (ADR 004) */
    G32(DV_ADDR_BI2DebugFlag_8027743C) = 0;
    G32(DV_ADDR_BootInfo_80277438) = 0x80000000u;
    G32(DV_ADDR_guest___DVDLongFileNameFlag) = 0;
    bi2 = G32(0x800000F4u);
    if (bi2) {
        flag_addr = bi2 + 0xC;
        G32(DV_ADDR_BI2DebugFlag_8027743C) = flag_addr;
        G32(DV_ADDR_guest___PADSpec) = G32(bi2 + 0x24);
        G8(0x800030E8u) = (u8)G32(flag_addr);
        G8(0x800030E9u) = (u8)G32(DV_ADDR_guest___PADSpec);
    } else if (G32(0x80000034u)) {
        G32(DV_ADDR_BI2DebugFlagHolder_80277440) = G8(0x800030E8u);
        G32(DV_ADDR_BI2DebugFlag_8027743C) = DV_ADDR_BI2DebugFlagHolder_80277440;
        G32(DV_ADDR_guest___PADSpec) = G8(0x800030E9u);
    }
    G32(DV_ADDR_guest___DVDLongFileNameFlag) = 1;

    u32 lo = G32(0x80000030u);
    OSSetArenaLo(DP(void, lo ? lo : ARENA_LO_LINK));
    flag_addr = G32(DV_ADDR_BI2DebugFlag_8027743C);
    if (!lo && flag_addr && G32(flag_addr) < 2) OSSetArenaLo(DP(void, (STACK_ADDR + 0x1F) & ~0x1Fu));
    u32 hi = G32(0x80000034u);
    OSSetArenaHi(DP(void, hi ? hi : ARENA_HI_LINK));

    /* RKO (17/11/26 14:44) — T8.7 (C): ClearArena entera, como el asm (OSInit, 801653F4-801654F4): sin el bit 31, toda la arena a cero; con él
     * (tras un reinicio), la región guardada de __OSRebootParams (+0xC inicio, +0x10 fin) se respeta: sin región (inicio 0), toda; con la
     * arena empezando en ella o después, nada; si no, hasta su inicio y, si la arena sigue tras su fin, desde ahí. En el port la región es
     * siempre 0 (.bss del DOL recién cargado): la arena se borra entera también tras un reinicio. */
    {
        u32 lo_a = GADDR(OSGetArenaLo()), hi_a = GADDR(OSGetArenaHi());
        u32 ini = G32(DV_ADDR_guest___OSRebootParams + 0xC), fin;

        if (!(OSGetResetCode() & 0x80000000u) || ini == 0) {
            memset(OSGetArenaLo(), 0, hi_a - lo_a);
        } else if (lo_a < ini) {
            if (hi_a <= ini) {
                memset(OSGetArenaLo(), 0, hi_a - lo_a);
            } else {
                memset(OSGetArenaLo(), 0, ini - lo_a);
                fin = G32(DV_ADDR_guest___OSRebootParams + 0x10);
                if (hi_a > fin) memset(DP(void, fin), 0, hi_a - fin);
            }
        }
    }
    gos_sram_arranque(); /* RKO (19/11/26 13:19) — T8.14 (D): __OSInitSram, solo con el sonido encendido (estéreo como Dolphin; sram.c) */
}

/* RKO (04/10/26 09:12) — T5.53: OSGetSoundMode (OSRtc.c del SDK, 8016B808), desde el asm: __OSLockSram en línea
 * (OSDisableInterrupts; si Scb.locked (+0x48) ya estaba puesto, OSRestoreInterrupts y sram = NULL, que el original lee
 * igual: aquí falla en DP como en la consola; si no, Scb.enabled (+0x44) = nivel y locked = 1), el bit 2 de
 * Scb.sram.flags (+0x13) → 1 estéreo / 0 mono, y __OSUnlockSram(FALSE) en línea (UnlockSram con commit = 0: locked = 0
 * y OSRestoreInterrupts(Scb.enabled); su retorno, Scb.sync, no se usa). En el port no corre __OSInitSram: Scb
 * (.bss) está a cero y devuelve 0 (mono), mientras que la SRAM de Dolphin suele traer estéreo.
 * RKO (19/11/26 13:19) — T8.14 (D): con el sonido encendido, OSInit deja Scb como __OSInitSram con la SRAM de Dolphin (gos_sram_arranque, sram.c):
 * devuelve 1 (estéreo) hasta que el juego la cambie con OSSetSoundMode. Apagado, lo de antes.
 * Validado con ppcdiff (--tu port/src/os/osinit.c) con una copia privada del arnés que interpreta el asm de UnlockSram
 * (PD_GO=8016B350): con el arnés de tools/ sale «UNIMPL UnlockSram» frente a OSRestoreInterrupts, porque UnlockSram
 * sigue en stub y el C la lleva en línea. */
#include "os/gos.h"

u32 OSGetSoundMode(void) {
    u32 scb = DV_ADDR_Scb_80244760, sram, mode;
    int e = OSDisableInterrupts();

    if (G32(scb + 0x48) != 0) {
        OSRestoreInterrupts(e);
        sram = 0;
    } else {
        G32(scb + 0x44) = (u32)e;
        G32(scb + 0x48) = 1;
        sram = scb;
    }
    mode = (G8(sram + 0x13) & 4) ? 1 : 0;
    G32(scb + 0x48) = 0;
    OSRestoreInterrupts((int)G32(scb + 0x44));
    return mode;
}

/* RKO (16/11/26 17:38) — T8.6 (B): OSResetSystem (OSReset.c del SDK). En la consola corre la cola de OSRegisterResetFunction y
 * reinicia: con reset ≠ 0 vuelve a arrancar el juego (OSGetResetCode = resetCode | 0x80000000), y con reset = 0 o forceMenu va al menú
 * de la consola. La llaman el estado 11 de la máquina de la tarjeta («本体メモリーカード画面へ»: (1, 0, 1)) y m_sys.c (el reinicio con
 * botones y _terminate), y nunca vuelve: los llamadores se quedan en un for (;;) detrás, así que el stub que volvía colgaba el port.
 * Ninguno de los 75 escenarios de T5.80 la alcanza.
 * RKO (17/11/26 14:44) — T8.7 (C): VUELTA AL ARRANQUE dentro del port, sin cerrar la ventana (decisión del usuario de T8.0, «本体メモリーカード
 * 画面へ»; ADR 007), como un reinicio en caliente de la consola, con CUALQUIER reset (0 = reinicio por el IPL, 1 = en caliente, también
 * con forceMenu, que en la consola iría a su menú: el port no tiene menú de consola). Como el asm (8016AA00): con reset = 1 y forceMenu el
 * código pasa a 0 (el bit 0x40 de la SRAM, «al menú», no se modela: la SRAM del port vive en la RAM de consola y se reconstruye). Tras el
 * reinicio, OSGetResetCode = código | 0x80000000. El reinicio: gos_reiniciar (gos.c) abandona todos los hilos y gos_run_main vuelve a
 * scon4_core.c, que rehace el arranque (port/src/core/reinicio.c: MEM1 desde el DOL, el SO, los estáticos del juego; la tarjeta con su
 * imagen conservada, el reloj virtual sigue) y vuelve a llamar a main. Lo deja dicho en stderr («REINICIO n …», lo determinista que miran
 * las baterías) y en SCON4_PAD_LOG (una línea «# REINICIO»; el frame lógico de la tabla y del registro sigue contando: os/pad.c). Fuera
 * de gos_run_main (las pruebas que la llaman sin el SO arrancado) no hay a dónde volver: acaba con el código 5 como en T8.6. */
#include <stdio.h>
#include <stdlib.h>
u32 VIGetRetraceCount(void); /* vi.c */
u32 gos_pad_reinicio(void);  /* pad.c: el frame lógico continuo del último frame y lo que el mando repone (T8.7) */

static u32 n_reinicios; /* herramienta: para el registro */
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (SCON4_MUSYX_AUX): la junta del hilo de los auxiliares de MusyX */

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) {
    u32 code = (reset == 1 && forceMenu) ? 0u : resetCode;

    mx_aux_hilo_juntar(); /* T9.12b-2 (B): el reinicio vuelve a cargar MEM1 (y exit(5) escribe el registro): antes, el hilo de los auxiliares acaba */
    if (!gos_puede_reiniciar()) {
        fprintf(stderr, "scon4: OSResetSystem(%d, 0x%X, %d) en el retrace %u: la consola reiniciaría; el port acaba (código 5)\n", reset,
                (unsigned)resetCode, (int)forceMenu, (unsigned)VIGetRetraceCount());
        fflush(NULL);
        exit(5);
    }
    {
        u32 f = gos_pad_reinicio();

        fprintf(stderr, "REINICIO %u f=%u retrace=%u OSResetSystem(%d, 0x%X, %d) codigo=0x%08X: vuelta al arranque\n", ++n_reinicios,
                (unsigned)f, (unsigned)VIGetRetraceCount(), reset, (unsigned)resetCode, (int)forceMenu, (unsigned)(code | 0x80000000u));
    }
    codigo_reinicio = code | 0x80000000u;
    initialized = 0; /* el OSInit del arranque siguiente vuelve a hacerlo todo (ClearArena con el bit 31) */
    gos_reiniciar();
}

/* RKO (17/11/26 14:44) — T8.7 (C): DVDCheckDisk (dvd.c del SDK, 80172528): ¿hay disco y la tapa está cerrada? La llama CheckHotReset (m_main) tras un
 * reinicio (con el bit 31 del código; si diera 0, el juego reiniciaría otra vez en caliente) y el reproductor de vídeo (sin C aún). En el
 * SDK: con un error fatal o la unidad en un estado de error, FALSE; con una orden en marcha, TRUE; sin orden (o en pausa), mira el registro
 * de la tapa de DI (0xCC006004: FALSE si la tapa está abierta o ha cambiado). El DVD del port lee la ISO de forma síncrona, sin errores ni
 * tapa: siempre TRUE. ppcdiff no puede compararla (el asm lee el registro de DI).
 * RKO (22/11/26 23:56) — T8.19 (A): repasada para el vídeo (h4m_load_ y fn_800CC884) con las lecturas asíncronas de dvd.c: la tabla de saltos del DOL
 * (jumptable_802166B8, índice = estado + 1) da TRUE con la orden en curso en 1, 2, 9 o 10, FALSE en −1, 3-7 y 11, y mira la tapa en 0 y 8. La
 * unidad del port solo tiene una lectura en curso (1) o ninguna (0, tapa cerrada y sin ResumeFromHere): sigue siendo TRUE siempre. Sin
 * OSDisableInterrupts, como DVDGetDriveStatus (dvd.c: no gasta busy ticks; CheckHotReset la llama en el lockstep). */
BOOL DVDCheckDisk(void) { return TRUE; }
