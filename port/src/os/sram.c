/* RKO (15/11/26 14:23) — T8.4 (B): lo del SO que mira el CARD: OSGetFontEncode (OSFont.c del SDK) y la SRAM (OSRtc.c: __OSLockSram,
 * __OSLockSramEx, __OSUnlockSram, __OSUnlockSramEx y su UnlockSram), en C del port desde el asm del DOL (build/G4NJDA/asm/dolphin/os/OSFont.s
 * y OSRtc.s; mismas direcciones en SG4JDA), que casa con zeldaret/tp libs/dolphin/src/os/OSFont.c y OSRtc.c (CC0) salvo lo dicho abajo.
 * El estado es el del DOL: FontEncode (.sdata 0x80276A60, 0xFFFF hasta la primera llamada), ParseString (.sbss 0x802774A0) y Scb
 * (.bss 0x80244760: la copia de la SRAM de 64 B, offset, enabled, locked, sync), que en el port empieza a cero (no corre __OSInitSram; ver
 * OSGetSoundMode en osinit.c).
 *
 * Solo las alcanza el CARD (CARDInit → OSGetFontEncode; DoMount, VerifyID y el formateo → la SRAM), que sin SCON4_TARJETA nadie llama: con la
 * tarjeta apagada nada de esto corre (antes eran stubs UNIMPL que nadie llamaba en los 75 escenarios).
 *
 * Diferencias con la consola (a propósito):
 *  - OSGetFontEncode lee el registro DTV del VI (0xCC00206E): el port no tiene MMIO, así que es gos_vi_dtv() = 0x0002 (consola NTSC-J: las dos
 *    ISO son japonesas → Shift-JIS). 0x800000CC (formato de TV de la consola) lo deja boot.c a 0 = NTSC, como en una consola japonesa.
 *  - UnlockSram con commit: WriteSram (en la consola, por EXI al reloj RTC, canal 0 dispositivo 1, y con la cola de EXILock si el canal está
 *    ocupado) se da por hecho en el acto: Scb.sync = 1 y Scb.offset = 0x40. El port no tiene RTC ni guarda la SRAM entre ejecuciones (cada
 *    arranque empieza con la SRAM a cero, como una consola con la pila agotada; el primer montaje desbloquea la tarjeta y escribe su flashID). */
#include <string.h>

#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "os/card.h"
#include "os/gos.h"
#include "os/sonido.h"
#include "os/tarjeta.h"
#include "guestfn.h"

#define G32(a) (DP(gu32, a)->v)
#define G16(a) (DP(gu16, a)->v)
#define G8(a)  (DP(gu8, a)->v)

#define FONT_ENCODE  0x80276A60u /* FontEncode (u16) */
#define PARSE_STRING 0x802774A0u /* ParseString (puntero a función) */
#define PARSE_STRING_S 0x80169054u /* ParseStringS: lo que guarda el asm (la dirección de la función del DOL) */
#define OS_TV_MODE   0x800000CCu
#define SCB          0x80244760u /* Scb */
#define SCB_SRAM     (SCB + 0x00)
#define SCB_OFFSET   (SCB + 0x40)
#define SCB_ENABLED  (SCB + 0x44)
#define SCB_LOCKED   (SCB + 0x48)
#define SCB_SYNC     (SCB + 0x4C)
#define SRAM_SIZE    0x40u

u16 gos_vi_dtv(void) { return 0x0002u; }

/* RKO (24/11/26 13:09) — T8.26 (A): EL RTC DEL PORT (la SRAM «de verdad», la que en la consola vive en el reloj y sobrevive a un reinicio en caliente;
 * Scb.sram es su copia en la RAM). Solo con el sonido encendido: gos_sram_arranque lo llena la primera vez (la SRAM de Dolphin) y desde entonces
 * vale; WriteSram (UnlockSram con commit) copia en él [offset, 0x40) de Scb.sram, y tras un reinicio (OSResetSystem → OSInit) gos_sram_arranque
 * vuelve a leer de aquí, como __OSInitSram por EXI: el modo de sonido elegido en el menú (y el flashID del montaje) se conservan. No se guarda
 * entre ejecuciones (el port no tiene pila del RTC). Apagado nunca vale y no se usa: Scb a cero como siempre (lockstep IGUAL a T5.80). */
static struct {
    int vale;
    u8 sram[0x40];
} rtc;

u16 OSGetFontEncode(void) {
    u16 enc = G16(FONT_ENCODE);

    if (enc != 0xFFFFu) return enc;
    if (G32(OS_TV_MODE) == 0) /* VI_NTSC: el bit 1 del DTV dice si la consola es japonesa */
        G16(FONT_ENCODE) = (gos_vi_dtv() & 2) ? CARD_ENCODE_SJIS : CARD_ENCODE_ANSI;
    else
        G16(FONT_ENCODE) = CARD_ENCODE_ANSI;
    G32(PARSE_STRING) = PARSE_STRING_S;
    return G16(FONT_ENCODE);
}

/* LockSram (en línea en las dos del DOL) */
static void* lock_sram(u32 offset) {
    int e = OSDisableInterrupts();

    if (G32(SCB_LOCKED) != 0) {
        OSRestoreInterrupts(e);
        return NULL;
    }
    G32(SCB_ENABLED) = (u32)e;
    G32(SCB_LOCKED) = 1;
    return DP(void, SCB_SRAM + offset);
}

OSSram* __OSLockSram(void) { return (OSSram*)lock_sram(0); }
OSSramEx* __OSLockSramEx(void) { return (OSSramEx*)lock_sram(sizeof(OSSram)); }

/* local del DOL (0x8016B350) */
BOOL UnlockSram_8016B350(BOOL commit, u32 offset);
BOOL UnlockSram_8016B350(BOOL commit, u32 offset) {
    if (commit) {
        if (offset == 0) {
            OSSram* sram = DP(OSSram, SCB_SRAM);
            u16 s = 0, si = 0;
            u32 p;
            if ((sram->flags & 3) > 2) sram->flags &= ~3;
            for (p = SCB_SRAM + 0x0C; p < SCB_SRAM + 0x14; p += 2) {
                s = (u16)(s + G16(p));
                si = (u16)(si + (u16)~G16(p));
            }
            sram->checkSum = s;
            sram->checkSumInv = si;
        }
        if (offset < G32(SCB_OFFSET)) G32(SCB_OFFSET) = offset;
        if (G32(SCB_OFFSET) <= 0x14) {
            OSSramEx* ex = DP(OSSramEx, SCB_SRAM + sizeof(OSSram));
            if ((ex->gbs & 0x7C00u) == 0x5000u || (ex->gbs & 0xC0u) == 0xC0u) ex->gbs = 0;
        }
        /* WriteSram: sin RTC en el port, escrita en el acto (ver la cabecera) */
        if (rtc.vale) /* RKO (24/11/26 13:09) — T8.26 (A): al RTC del port, desde Scb.offset como WriteSram */
            memcpy(rtc.sram + G32(SCB_OFFSET), DP(u8, SCB_SRAM + G32(SCB_OFFSET)), SRAM_SIZE - G32(SCB_OFFSET));
        G32(SCB_SYNC) = 1;
        G32(SCB_OFFSET) = SRAM_SIZE;
    }
    G32(SCB_LOCKED) = 0;
    OSRestoreInterrupts((int)G32(SCB_ENABLED));
    return (BOOL)G32(SCB_SYNC);
}

BOOL __OSUnlockSram(BOOL commit) { return UnlockSram_8016B350(commit, 0); }
BOOL __OSUnlockSramEx(BOOL commit) { return UnlockSram_8016B350(commit, sizeof(OSSram)); }

/* RKO (19/11/26 13:19) — T8.14 (D): EL MODO DE SONIDO (decisión del usuario: en T8.14, SOLO CON EL SONIDO ENCENDIDO; ADR 007 y docs/f8/card.md §10).
 *
 * gos_sram_arranque (la llama OSInit, osinit.c): lo que deja __OSInitSram (OSRtc.c, 8016B15C) en Scb al arrancar la consola, con el contenido
 * de la SRAM de una consola nueva de Dolphin (Source/Core/Core/HW/Sram.cpp, `sram_dump`, GPL-2.0-or-later: solo leído, no se copia código):
 * flags = 0x2C (kStereo 0x04 | kOobeDone 0x08 | 0x20), es decir, ESTÉREO; el resto de los ajustes a cero (Dolphin pone la lengua de su
 * configuración, 0 por defecto, y el sesgo del RTC a 0) y las sumas de comprobación de [counterBias, flags] como FixSRAMChecksums (salen
 * 0x002C / 0xFFD0, las mismas de `sram_dump`). Los flashID de las tarjetas no se tocan: los escribe el montaje de la tarjeta virtual (T8.4).
 * De __OSInitSram: enabled = locked = 0, sync = 1 (la lectura por EXI del RTC sale bien), offset = 0x40; su OSSetGbsMode(OSGetGbsMode()) con
 * gbs = 0 solo bloquea y desbloquea sin escribir (dejaría en enabled el nivel de interrupciones; aquí 0, y lo reescribe la primera
 * OSGetSoundMode). Con el sonido APAGADO no hace nada: Scb a cero y モノラル, como hasta T8.13 (lockstep IGUAL a T5.80).
 * Como el resto de la SRAM del port, no se guarda entre ejecuciones, y tras un reinicio en caliente (OSResetSystem, T8.7) vuelve a estéreo
 * (en la consola la SRAM sobrevive al reinicio: pendiente, junto con el flashID).
 * RKO (24/11/26 13:09) — T8.26 (A): ya no vuelve a estéreo: tras un reinicio en caliente Scb.sram sale del RTC del port (rtc, arriba), con lo que el
 * juego escribió (modo de sonido, flashID), como __OSInitSram en la consola. La primera vez, la SRAM de Dolphin, que pasa también al RTC. */
void gos_sram_arranque(void) {
    OSSram* sram = DP(OSSram, SCB_SRAM);
    u16 s = 0, si = 0;
    u32 p;

    if (!gos_sonido()) return;
    if (rtc.vale) {
        memcpy(DP(u8, SCB_SRAM), rtc.sram, SRAM_SIZE);
    } else {
        sram->flags = 0x2C;
        for (p = SCB_SRAM + 0x0C; p < SCB_SRAM + 0x14; p += 2) {
            s = (u16)(s + G16(p));
            si = (u16)(si + (u16)~G16(p));
        }
        sram->checkSum = s;
        sram->checkSumInv = si;
        memcpy(rtc.sram, DP(u8, SCB_SRAM), SRAM_SIZE);
        rtc.vale = 1;
    }
    G32(SCB_ENABLED) = 0;
    G32(SCB_LOCKED) = 0;
    G32(SCB_SYNC) = 1;
    G32(SCB_OFFSET) = SRAM_SIZE;
}

/* OSSetSoundMode (OSRtc.c, 8016B888), desde el asm (casa con tp salvo que el asm llama a UnlockSram(commit, 0) directamente y lleva
 * __OSLockSram en línea): el bit 2 de Scb.sram.flags = mode & 1; si no cambia, UnlockSram(FALSE, 0); si cambia, UnlockSram(TRUE, 0) (con las
 * sumas: WriteSram en el acto, ver la cabecera). La llaman set_sound_mode (code_800cf300.c, junto a sndOutputMode con el mismo valor: el
 * arranque —update_sound_mode con OSGetSoundMode—, el menú サウンド por la VM SEQ —seq8.c— y la carga de opciones de la tarjeta —save_data.c—).
 * Con el sonido APAGADO es lo de hasta T8.13: el stub UNIMPL (gunimpl_hit con su dirección del DOL: el mismo informe de UNIMPL y la misma
 * guarda seq_handler_check dentro de la VM SEQ; tolerante, vuelve sin hacer nada; estricto, aborta). */
void OSSetSoundMode(u32 mode) {
    u32 m = (mode & 1u) << 2; /* clrlslwi r30, r3, 31, 2 */
    OSSram* sram;

    if (!gos_sonido()) {
        gunimpl_hit(0x8016B888u, "OSSetSoundMode", __builtin_return_address(0));
        return;
    }
    sram = (OSSram*)lock_sram(0); /* NULL si ya estaba bloqueada: el asm lee igual (en la consola, una excepción) */
    /* RKO (24/11/26 13:09) — T8.26 (A): el lbz de NULL+0x13 del asm (una DSI en la consola) como gmem_fault, igual que OSGetSoundMode (DP de 0x13),
     * y no un NULL del host. Inalcanzable: el juego no anida la SRAM (nadie la deja bloqueada entre frames). */
    if (sram == NULL) gmem_fault(0x13, __FILE__, __LINE__);
    if (m == (u32)(sram->flags & 4)) {
        UnlockSram_8016B350(FALSE, 0);
        return;
    }
    sram->flags = (u8)(sram->flags & ~4u);
    sram->flags = (u8)(sram->flags | m);
    UnlockSram_8016B350(TRUE, 0);
}
