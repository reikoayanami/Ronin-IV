/* RKO (15/11/26 14:27) — T8.4 (A): CARDBios.c del SDK (0x801797EC-0x8017ADD4) en C del port, desde zeldaret/tp
 * libs/dolphin/src/card/CARDBios.c (CC0) y el asm del DOL (build/G4NJDA/asm/dolphin/card/CARDBios.s; mismas direcciones en SG4JDA).
 * Contrato y convenciones en os/card.h y card_interno.h. Las 6 bajas de esta TU (__CARDReadStatus, __CARDClearStatus, __CARDStart,
 * __CARDReadSegment, __CARDWritePage, __CARDEraseSector) son del dispositivo virtual de B (port/src/os/card_dispositivo.c).
 * Las 3 que tp no trae, desde el asm: CARDGetWorkArea (= CARDGetEncoding: el u16 de codificación del área de trabajo), CARDGetSize
 * (= CARDGetMemSize: card->size) y fn_8017AD68 (= OnReset, la ResetFunctionInfo de 0x80216EC8). El DOL mete en línea
 * __CARDPutControlBlock en CARDFreeBlocks, CARDGetWorkArea, CARDGetSize y CARDGetSectorSize (card_put_inline).
 * Diferencias a propósito con la consola:
 *  - OSRegisterResetFunction sigue en stub (la cola de reset es de T8.6, con OSResetSystem). RKO (16/11/26 14:58) — T8.5 (B): OSRegisterVersion
 *    (OSReport, mudo sin SCON4_OSREPORT) y DSPInit (sus globales en .sbss) ya tienen C (osreport.c, aram.c). RKO (15/11/26 15:26) —
 *    T8.4 (R): CARDInit llama a OSInitAlarm como el asm: la del port es la del SDK (no-op tras OSInit, gos.c), no vacía la cola. */
#include "card_interno.h"
#include "os/tarjeta.h" /* RKO (17/11/26 14:39) — T8.7 (A): tarjeta_operacion_acabada */

void __CARDDefaultApiCallback(s32 chan, s32 result) { (void)chan, (void)result; }

/* la tarjeta se ha sacado (interrupción EXT del EXI) */
void __CARDExtHandler(s32 chan, void* context) {
    CARDControl* card = NULL;
    u32 callback;

    (void)context;
    card = card_block(chan);
    if (card->attached) {
        card->attached = 0;
        EXISetExiCallback(chan, NULL);
        OSCancelAlarm(&card->alarm);
        callback = card->exiCallback;
        if (callback) {
            card->exiCallback = 0;
            CARD_CB(callback)(chan, CARD_RESULT_NOCARD);
        }
        if (card->result != CARD_RESULT_BUSY) card->result = CARD_RESULT_NOCARD;
        callback = card->extCallback;
        if (callback && CARD_MAX_MOUNT_STEP <= card->mountStep) {
            card->extCallback = 0;
            CARD_CB(callback)(chan, CARD_RESULT_NOCARD);
        }
    }
}

/* fin de una orden de programa o borrado (interrupción EXI del canal) */
void __CARDExiHandler(s32 chan, void* context) {
    CARDControl* card = NULL;
    u32 callback;
    gu32 status = {0}; /* el estado en una palabra (big-endian: el byte 0 es el que escribe __CARDReadStatus), a 0 antes: así el asm (pila a 0) y el C
     * ven lo mismo si el callee no lo escribe (y ppcdiff --outstub puede poner una palabra) */
    s32 result;

    (void)context;
    card = card_block(chan);
    OSCancelAlarm(&card->alarm);
    if (!card->attached) return;
    if (!EXILock(chan, 0, NULL)) {
        result = CARD_RESULT_FATAL_ERROR;
        goto fatal;
    }
    if ((result = __CARDReadStatus(chan, (u8*)&status)) < 0 || (result = __CARDClearStatus(chan)) < 0) goto error;
    if ((result = ((status.v >> 24) & 0x18) ? CARD_RESULT_IOERROR : CARD_RESULT_READY) == CARD_RESULT_IOERROR && --card->retry > 0) {
        result = Retry(chan);
        if (result >= 0) return;
        goto fatal;
    }
error:
    EXIUnlock(chan);
fatal:
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        CARD_CB(callback)(chan, result);
    }
}

/* fin del DMA de una lectura de segmento */
void __CARDTxHandler(s32 chan, void* context) {
    CARDControl* card = NULL;
    u32 callback;
    int err;

    (void)context;
    card = card_block(chan);
    err = !EXIDeselect(chan);
    EXIUnlock(chan);
    callback = card->txCallback;
    if (callback) {
        card->txCallback = 0;
        CARD_CB(callback)(chan, (!err && EXIProbe(chan)) ? CARD_RESULT_READY : CARD_RESULT_NOCARD);
    }
}

/* el EXI ha quedado libre (lo pidió un EXILock que no pudo) */
void __CARDUnlockedHandler(s32 chan, void* context) {
    CARDControl* card = NULL;
    u32 callback;

    (void)context;
    card = card_block(chan);
    callback = card->unlockCallback;
    if (callback) {
        card->unlockCallback = 0;
        CARD_CB(callback)(chan, EXIProbe(chan) ? CARD_RESULT_UNLOCKED : CARD_RESULT_NOCARD);
    }
}

/* las órdenes van como bytes en el orden de la consola (big-endian): gu32 */
s32 __CARDEnableInterrupt(s32 chan, BOOL enable) {
    BOOL err;
    gu32 cmd;

    if (!EXISelect(chan, 0, EXI_FREQ_16M)) return CARD_RESULT_NOCARD;
    cmd.v = enable ? 0x81010000u : 0x81000000u;
    err = 0;
    err |= !EXIImm(chan, (u8*)&cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/* id: los 2 B del fabricante tal como los da la tarjeta (big-endian: card->vendorID) */
s32 __CARDReadVendorID(s32 chan, u16* id) {
    BOOL err;
    gu32 cmd;

    if (!EXISelect(chan, 0, EXI_FREQ_16M)) return CARD_RESULT_NOCARD;
    cmd.v = 0x85000000u;
    err = 0;
    err |= !EXIImm(chan, (u8*)&cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, id, 2, EXI_READ, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/* la alarma de vencimiento de una orden venció (manejador de OSAlarm: contexto de interrupción) */
void TimeoutHandler(OSAlarm* alarm, void* context) {
    s32 chan;
    CARDControl* card = NULL;
    u32 callback;

    (void)context;
    for (chan = 0; chan < 2; ++chan) {
        card = card_block(chan);
        if (alarm == &card->alarm) break;
    }
    if (!card->attached) return;
    EXISetExiCallback(chan, NULL);
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = 0;
        CARD_CB(callback)(chan, CARD_RESULT_IOERROR);
    }
}

/* reintento de la orden en curso (tras IOERROR o al quedar libre el EXI) */
s32 Retry(s32 chan) {
    CARDControl* card = NULL;

    card = card_block(chan);
    if (!EXISelect(chan, 0, EXI_FREQ_16M)) {
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }
    card_alarma_vencimiento(card);
    if (!EXIImmEx(chan, card->cmd, card->cmdlen, EXI_WRITE)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }
    if (card->cmd[0] == 0x52 && !EXIImmEx(chan, card_wa(card) + sizeof(CARDID), card->latency, EXI_WRITE)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }
    if (card->mode == 0xFFFFFFFFu) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_READY;
    }
    if (!EXIDma(chan, DP(void, card->buffer), (s32)((card->cmd[0] == 0x52) ? 512 : card->pageSize), card->mode,
                __CARDTxHandler)) {
        EXIDeselect(chan);
        EXIUnlock(chan);
        return CARD_RESULT_NOCARD;
    }
    return CARD_RESULT_READY;
}

void UnlockedCallback(s32 chan, s32 result) {
    u32 callback;
    CARDControl* card = NULL;

    card = card_block(chan);
    if (result >= 0) {
        CARD_CB_SET(card->unlockCallback, UnlockedCallback);
        if (!EXILock(chan, 0, __CARDUnlockedHandler)) {
            result = CARD_RESULT_READY;
        } else {
            card->unlockCallback = 0;
            result = Retry(chan);
        }
    }
    if (result < 0) {
        switch (card->cmd[0]) {
        case 0x52:
            callback = card->txCallback;
            if (callback) {
                card->txCallback = 0;
                CARD_CB(callback)(chan, result);
            }
            break;
        case 0xF2:
        case 0xF4:
        case 0xF1:
            callback = card->exiCallback;
            if (callback) {
                card->exiCallback = 0;
                CARD_CB(callback)(chan, result);
            }
            break;
        }
    }
}

void CARDInit(void) {
    int chan;
    CARDControl* card = NULL;

    if (card_block(0)->diskID && card_block(1)->diskID) return;
    CARD_ENCODE = OSGetFontEncode();
    OSRegisterVersion(DP(const char, DP(gu32, CARD_VERSION_ADDR)->v));
    DSPInit();
    OSInitAlarm(); /* no-op tras gos_init, como en la consola tras OSInit */
    for (chan = 0; chan < 2; ++chan) {
        card = card_block(chan);
        card->result = CARD_RESULT_NOCARD;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }
    __CARDSetDiskID(DP(CARDDiskID, 0x80000000u));
    OSRegisterResetFunction(DP(void, CARD_RESETINFO_ADDR));
}

u16 __CARDGetFontEncode(void) { return CARD_ENCODE; }

void __CARDSetDiskID(const CARDDiskID* id) {
    card_block(0)->diskID = id ? GADDR(id) : CARD_DISKNONE_ADDR;
    card_block(1)->diskID = id ? GADDR(id) : CARD_DISKNONE_ADDR;
}

/* pcard: puntero del host a un CARDControl* del host (como en tp; nunca se guarda en RAM de consola) */
s32 __CARDGetControlBlock(s32 chan, CARDControl** pcard) {
    int enabled;
    s32 result;
    CARDControl* card = NULL;

    if (chan < 0 || chan >= 2) return CARD_RESULT_FATAL_ERROR;
    card = card_block(chan);
    if (card->diskID == 0) return CARD_RESULT_FATAL_ERROR;
    enabled = OSDisableInterrupts();
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else if (card->result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_BUSY;
    } else {
        card->result = CARD_RESULT_BUSY;
        result = CARD_RESULT_READY;
        card->apiCallback = 0;
        *pcard = card;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

s32 __CARDPutControlBlock(CARDControl* card, s32 result) {
    int enabled;

    enabled = OSDisableInterrupts();
    if (card->attached) card->result = result;
    else if (card->result == CARD_RESULT_BUSY) card->result = result;
    OSRestoreInterrupts(enabled);
    /* RKO (17/11/26 14:39) — T8.7 (A): fin de una operación: si ha cambiado la imagen, gci:/raw: la vuelcan al host (os/tarjeta.h), fuera de
     * la simulación (no toca la RAM de consola ni el tiempo virtual). No es una llamada del DOL: ppcdiff no la ve. */
    tarjeta_operacion_acabada(card == card_block(0) ? 0 : 1);
    return result;
}

/* RKO (16/11/26 14:57) — T8.5 (B): el juego espera algunas operaciones sondeando esto en un bucle sin tocar las interrupciones
 * (memory_card_mount, 0x8008E944: CARDMountAsync y CARDGetResultCode hasta que deja de dar BUSY). En la consola el EXI y las alarmas
 * siguen llegando mientras la CPU da vueltas; en el port el tiempo virtual solo avanza al rehabilitar interrupciones (busy ticks de
 * gos.c), así que con BUSY cuenta como una espera activa (gos_espera_activa: los busy ticks de una rehabilitación). Sin busy ticks (pruebas) o con
 * las interrupciones ya cerradas por el llamador no cambia nada. Lo midió el híbrido de T8.5: sin esto el arranque se colgaba. */
s32 CARDGetResultCode(s32 chan) {
    s32 result;

    if (chan < 0 || chan >= 2) return CARD_RESULT_FATAL_ERROR;
    /* RKO (16/11/26 15:44) — T8.5 (R): una sola lectura, como el asm (lwz + blr); la espera activa va DESPUÉS, como en __CARDGetControlBlock
     * (decide y luego OSRestoreInterrupts): un sondeo que da BUSY devuelve BUSY aunque la orden acabe en sus busy ticks */
    result = card_block(chan)->result;
    if (result == CARD_RESULT_BUSY) gos_espera_activa(); /* no es una llamada del DOL: ppcdiff no la ve */
    return result;
}

s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed) {
    CARDControl* card = NULL;
    s32 result;
    u16* fat;
    CARDDir* dir;
    CARDDir* ent;
    u16 fileNo;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    fat = __CARDGetFatBlock(card);
    dir = __CARDGetDirBlock(card);
    if (fat == 0 || dir == 0) return card_put_inline(card, CARD_RESULT_BROKEN);
    if (byteNotUsed) ((gs32*)byteNotUsed)->v = (s32)(card->sectorSize * CU16(fat, CARD_FAT_FREEBLOCKS));
    if (filesNotUsed) {
        ((gs32*)filesNotUsed)->v = 0;
        for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
            ent = &dir[fileNo];
            if (ent->fileName[0] == 0xFF) ++((gs32*)filesNotUsed)->v;
        }
    }
    return card_put_inline(card, CARD_RESULT_READY);
}

/* CARDGetEncoding del SDK (el DOL la tiene con este nombre): el u16 de codificación de la cabecera de la tarjeta */
s32 CARDGetWorkArea(s32 chan, u16* encode) {
    CARDControl* card = NULL;
    s32 result;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    ((gu16*)encode)->v = DP(CARDID, card->workArea)->encode;
    return card_put_inline(card, CARD_RESULT_READY);
}

/* CARDGetMemSize del SDK: el tamaño en megabits */
s32 CARDGetSize(s32 chan, u16* size) {
    CARDControl* card = NULL;
    s32 result;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    ((gu16*)size)->v = card->size;
    return card_put_inline(card, CARD_RESULT_READY);
}

s32 CARDGetSectorSize(s32 chan, u32* size) {
    CARDControl* card = NULL;
    s32 result;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) return result;
    ((gu32*)size)->v = (u32)card->sectorSize;
    return card_put_inline(card, CARD_RESULT_READY);
}

/* OnReset del SDK (ResetFunctionInfo, prioridad 127): sin acabar, desmonta los dos canales si no están ocupados */
BOOL fn_8017AD68(BOOL final) {
    if (!final) {
        if (CARDUnmount(0) == CARD_RESULT_BUSY || CARDUnmount(1) == CARD_RESULT_BUSY) return 0;
    }
    return 1;
}

BOOL CARDGetFastMode(void) { return CARD_FASTMODE ? 1 : 0; }
