/* RKO (15/11/26 14:23) — T8.4 (B): la tarjeta de memoria virtual a nivel de órdenes del EXI, en tiempo virtual (ADR 007, decisiones 12-15;
 * docs/f8/tarjeta.md §3-§4; contrato con el CARD de A en os/card.h; el interruptor y las imágenes en os/tarjeta.h y tarjeta.c).
 *
 * Qué sustituye (REGLAS de T8.4): las 7 funciones bajas del CARD (__CARDStart, __CARDReadSegment, __CARDWritePage, __CARDEraseSector,
 * __CARDReadStatus, __CARDClearStatus, __CARDUnlock) y lo del EXI que el CARD necesita (EXIProbe, EXIGetID, EXILock, EXIUnlock, EXIAttach,
 * EXIDetach, EXIGetState, EXISetExiCallback, EXISelect, EXIDeselect, EXIImm, EXIImmEx, EXISync, EXIDma). EXIBios.c no casa con el DOL y no se
 * porta entero.
 *  - Las seis primeras del CARD son el C de zeldaret/tp libs/dolphin/src/card/CARDBios.c (CC0), comprobado frente al asm del DOL
 *    (build/G4NJDA/asm/dolphin/card/CARDBios.s: __CARDStart lleva SetupTimeoutAlarm en línea, con el reloj de 0x800000F8): escriben en
 *    __CARDBlock lo mismo que la consola (cmd, cmdlen, mode, retry, callbacks, la alarma de vencimiento con TimeoutHandler) y hablan con el
 *    EXI de aquí. __CARDUnlock no: ver «desbloqueo».
 *  - El EXI, sobre la estructura del DOL (Ecb, 0x8024A3B0, 3 × 0x40: callbacks, state con SELECTED/ATTACHED/LOCKED, dev, id, idTime y la
 *    cola de EXILock), con la lógica de tp EXIBios.c (CC0) simplificada: sin registros ni máscaras de interrupción, sin el tiempo de
 *    inserción de 0x800030C0 (la tarjeta está puesta desde antes del arranque: __EXIProbe no espera los 300 ms del SDK e idTime vale 1),
 *    las transferencias inmediatas acaban en el acto (EXISync = TRUE) y la callback de EXIImm no se usa (el CARD pasa NULL). EXIGetID no
 *    encola UnlockedHandler si el canal está ocupado (devuelve 0, como tras el error).
 *  - El aparato (lo que hay en la ranura): una tarjeta con las órdenes de Dolphin (Source/Core/Core/HW/EXI/EXI_DeviceMemoryCard.cpp,
 *    GPL-2.0-or-later, solo referencia: no se copia nada): 0x00 id (EXIGetID: megabits de la tarjeta, latencia 4, sectores de 8 KiB), 0x52
 *    leer (por DMA), 0x81 interruptor de la interrupción EXI, 0x83 estado, 0x85 fabricante (0xC221, Nintendo: páginas de 128 B), 0x89 borrar
 *    los errores, 0xF1 borrar sector, 0xF2 programar página (por DMA). Estado: 0x80 ocupada, 0x40 desbloqueada, 0x10/0x08 error de borrado/
 *    programa, 0x01 lista. Las lecturas y escrituras del DMA copian en el acto (como Dolphin) y la interrupción de fin de transferencia (TC)
 *    llega cuando acaba el DMA en tiempo virtual; el borrado y el programa acaban (estado lista + interrupción EXI) 5000 ciclos después de
 *    deseleccionar. Los ritmos, en os/tarjeta.h (TARJETA_*): una lectura de segmento (512 B) = 39 509 ticks, una página (128 B) = 52 661 + 417,
 *    un borrado = 417. «Otro aparato»: EXIGetID = 0x0A000000 (un micrófono), el SDK dice WRONGDEVICE.
 *  - Desbloqueo: la tarjeta empieza BLOQUEADA (estado 0x01, como al encenderla; Dolphin la arranca desbloqueada). __CARDUnlock no hace el
 *    protocolo de la consola (lecturas cifradas y una tarea del DSP, que el port no tiene): da en el acto el flashID de la tarjeta (el que
 *    hace válida la serie de su cabecera: tarjeta_flashid_de) y TARJETA_TICKS_DESBLOQUEO después hace lo de DoneCallback de tp (el estado
 *    pasa a 0x41, __CARDReadStatus y __CARDMountCallback(READY) con el EXI aún bloqueado). No escribe card->scramble, card->task ni los
 *    parámetros del DSP en el área de trabajo (los pisa la lectura del bloque 0 del montaje).
 *
 * Tiempo virtual y determinismo: cada orden acaba con la OSAlarm de su ranura (TarjetaDisp.alarm, GOS_STATE+0x480+0x40·chan) a una hora fija
 * desde que empezó (nada del host); su manejador corre en contexto de interrupción (el de las alarmas del SO del port) y llama a las
 * callbacks del SDK como la consola: __CARDTxHandler por la TC y la callback de EXISetExiCallback (__CARDExiHandler) por la interrupción EXI.
 * Rearme atómico (lección de T8.1): cancelar, crear y armar entre OSDisableInterrupts y OSRestoreInterrupts. Si la interrupción EXI llega con
 * el canal bloqueado o sin callback, queda pendiente y se entrega (con una alarma a la hora actual) al quedar libre, como la consola al
 * desenmascararla. Sin SCON4_TARJETA nada de esto se llama (fn_80089244 sigue en stub) y gos_tarjeta_reset no escribe nada. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/gmem.h"
#include "os/card.h"
#include "os/gos.h"
#include "os/tarjeta.h"

#define G32(a) (DP(gu32, a)->v)

/* ------------------------------------------------------------------------------------------------------------- EXI ---- */
#define ECB_ADDR 0x8024A3B0u
#define EST_DMA      1u
#define EST_IMM      2u
#define EST_SELECTED 4u
#define EST_ATTACHED 8u
#define EST_LOCKED   16u
#define ID_TIME      1 /* idTime de la tarjeta puesta antes del arranque (el SDK compara con 0x800030C0[chan], que el port no lleva) */

typedef struct DISC_STRUCT EXIColaG {
    u32 dev;
    gmem_u32 callback;
} EXIColaG;

typedef struct DISC_STRUCT EXIControlG {
    gmem_u32 exiCallback; /* 0x00 */
    gmem_u32 tcCallback;  /* 0x04 */
    gmem_u32 extCallback; /* 0x08 */
    u32 state;            /* 0x0C */
    s32 immLen;           /* 0x10 */
    gmem_u32 immBuf;      /* 0x14 */
    u32 dev;              /* 0x18 */
    u32 id;               /* 0x1C */
    s32 idTime;           /* 0x20 */
    s32 items;            /* 0x24 */
    EXIColaG queue[3];    /* 0x28 */
} EXIControlG;
GMEM_ASSERT_SIZE(EXIControlG, 0x40);

static EXIControlG* ecb(s32 chan) { return DP(EXIControlG, ECB_ADDR + (u32)chan * 0x40u); }

/* --------------------------------------------------------------------------------------------- el aparato (GOS_STATE) ---- */
#define DISP_STATE 0x81FF0480u /* GOS_STATE + 0x480, hasta 0x81FF04FF (os/tarjeta.h; reparto en os/sonido.h) */

enum { EV_NADA = 0, EV_TC = 1, EV_FIN = 2, EV_DESBLOQUEO = 3, EV_INT = 4 };
#define ST_OCUPADA     0x80u
#define ST_DESBLOQUEADA 0x40u
#define ST_ERR_BORRADO 0x10u
#define ST_ERR_PROGRAMA 0x08u
#define ST_LISTA       0x01u
#define ID_OTRO        0x0A000000u /* lo que da EXIGetID con un micrófono en la ranura */
#define FABRICANTE     0xC221u     /* orden 0x85 (Dolphin: «It's a Nintendo brand memcard») */

typedef struct DISC_STRUCT TarjetaDisp {
    OSAlarm alarm;  /* 0x00 fin de la orden en curso */
    u8 que;         /* 0x28 TARJETA_VACIA / MEMORIA / OTRO */
    u8 estado;      /* 0x29 registro de estado de la tarjeta */
    u8 orden;       /* 0x2A primer byte de la selección en curso (0xFF: ninguno) */
    u8 evento;      /* 0x2B EV_*: qué espera la alarma */
    u32 pos;        /* 0x2C bytes transferidos en la selección */
    u32 addr;       /* 0x30 dirección de la orden */
    u8 int_on;      /* 0x34 orden 0x81: la tarjeta da la interrupción EXI */
    u8 int_pend;    /* 0x35 interrupción EXI puesta y aún sin entregar */
    u8 err_iny;     /* 0x36 errores inyectados por las pruebas (próximo programa o borrado) */
    u8 prog;        /* 0x37 1 = la selección 0xF2 ha recibido datos */
    u32 id;         /* 0x38 EXIGetID */
    u32 ordenes;    /* 0x3C órdenes acabadas desde gos_init (diagnóstico) */
} TarjetaDisp;
GMEM_ASSERT_SIZE(TarjetaDisp, 0x40);

static TarjetaDisp* disp(s32 chan) { return DP(TarjetaDisp, DISP_STATE + (u32)chan * 0x40u); }

static void disp_alarma(OSAlarm* alarm, void* context);

/* arma la alarma de la ranura a `cuando` (absoluta), atómicamente (T8.1) */
static void disp_armar(s32 chan, u8 ev, OSTime cuando) {
    TarjetaDisp* d = disp(chan);
    int e = OSDisableInterrupts();

    if (d->evento != EV_NADA && d->evento != EV_INT) {
        fprintf(stderr, "tarjeta: orden nueva (%u) en la ranura %d con otra en curso (%u)\n", ev, (int)chan, d->evento);
        abort();
    }
    OSCancelAlarm(&d->alarm);
    OSCreateAlarm(&d->alarm);
    d->evento = ev;
    OSSetAlarm(&d->alarm, cuando - OSGetTime(), disp_alarma);
    OSRestoreInterrupts(e);
}

static u8* disp_img(s32 chan, u32* len) {
    u8* p = gos_tarjeta_imagen(chan, len);
    if (p == NULL) *len = 0;
    return p;
}

static int presente(s32 chan) { return chan < 2 && gos_tarjeta() != TARJETA_NO && disp(chan)->que != TARJETA_VACIA; }

/* entrega la interrupción EXI pendiente si se puede (canal libre y con callback; la tarjeta con el interruptor 0x81 puesto) */
static int int_entregable(s32 chan) {
    TarjetaDisp* d = disp(chan);
    EXIControlG* x = ecb(chan);
    return d->int_pend && d->int_on && x->exiCallback != 0 && !(x->state & EST_LOCKED);
}

static void int_entregar(s32 chan) {
    if (!int_entregable(chan)) return;
    disp(chan)->int_pend = 0;
    GFNCALL(EXICallback, ecb(chan)->exiCallback)(chan, NULL);
}

/* desde fuera de una interrupción: la entrega llega por la alarma, a la hora actual */
static void int_quiza(s32 chan) {
    if (chan < 2 && presente(chan) && int_entregable(chan) && disp(chan)->evento == EV_NADA) disp_armar(chan, EV_INT, OSGetTime());
}

static void disp_alarma(OSAlarm* alarm, void* context) {
    s32 chan = (alarm == &disp(0)->alarm) ? 0 : 1;
    TarjetaDisp* d = disp(chan);
    u8 ev = d->evento;

    (void)context;
    d->evento = EV_NADA;
    switch (ev) {
    case EV_TC: { /* fin del DMA: TCIntrruptHandler */
        EXIControlG* x = ecb(chan);
        u32 cb = x->tcCallback;
        x->state &= ~(EST_DMA | EST_IMM);
        if (cb) {
            x->tcCallback = 0;
            GFNCALL(EXICallback, cb)(chan, NULL);
        }
        break;
    }
    case EV_FIN: /* fin del borrado o del programa (CmdDone de Dolphin) */
        d->estado = (u8)((d->estado | ST_LISTA | d->err_iny) & ~ST_OCUPADA);
        d->err_iny = 0;
        d->ordenes++;
        d->int_pend = 1;
        break;
    case EV_DESBLOQUEO: { /* DoneCallback de tp, sin las lecturas cifradas */
        u8 st = 0;
        s32 r;
        d->estado |= ST_DESBLOQUEADA;
        d->ordenes++;
        r = __CARDReadStatus(chan, &st);
        if (!EXIProbe(chan)) {
            EXIUnlock(chan);
            __CARDMountCallback(chan, CARD_RESULT_NOCARD);
            break;
        }
        if (r == CARD_RESULT_READY && !(st & ST_DESBLOQUEADA)) {
            EXIUnlock(chan);
            r = CARD_RESULT_IOERROR;
        }
        __CARDMountCallback(chan, r);
        break;
    }
    default:
        break;
    }
    int_entregar(chan);
}

/* ------------------------------------------------------------------------------------- el protocolo de órdenes ---- */
static void cable_escribir(s32 chan, u8 b) {
    TarjetaDisp* d = disp(chan);
    u32 p = d->pos++;

    if (p == 0) { /* la orden (también para «otro aparato», que solo contesta a la del id) */
        d->orden = b;
        d->addr = 0;
        d->prog = 0;
        return;
    }
    if (d->que != TARJETA_MEMORIA) return;
    switch (d->orden) {
    case 0x52: case 0xF2:
        if (p == 1) d->addr = (u32)(b & 0x7F) << 17;
        else if (p == 2) d->addr |= (u32)b << 9;
        else if (p == 3) d->addr |= (u32)(b & 3) << 7;
        else if (p == 4) d->addr |= (u32)(b & 0x7F);
        else if (d->orden == 0xF2) { /* datos por transferencia inmediata: al búfer de la página */
            u32 len;
            u8* img = disp_img(chan, &len);
            if (img && len) img[(d->addr + p - 5) & (len - 1)] = b;
            d->prog = 1;
        }
        break;
    case 0xF1:
        if (p == 1) d->addr = (u32)(b & 0x7F) << 17;
        else if (p == 2) d->addr |= (u32)b << 9;
        break;
    case 0x81:
        if (p == 1) d->int_on = b & 1;
        break;
    default:
        break;
    }
}

static u8 cable_leer(s32 chan) {
    TarjetaDisp* d = disp(chan);
    u32 p = d->pos++;

    if (d->que == TARJETA_VACIA) return 0xFF;
    if (p == 0) return 0xFF;
    switch (d->orden) {
    case 0x00: /* id: un ciclo vacío y los 4 bytes */
        if (p < 2) return 0x80;
        return (u8)(d->id >> (24 - ((p - 2) & 3) * 8));
    }
    if (d->que != TARJETA_MEMORIA) return 0xFF;
    switch (d->orden) {
    case 0x83: return d->estado;
    case 0x85: return (u8)((p & 1) ? FABRICANTE : FABRICANTE >> 8);
    default: return 0xFF;
    }
}

/* al deseleccionar: la orden empieza (borrado, programa) o se aplica (borrar errores) */
static void cable_fin(s32 chan) {
    TarjetaDisp* d = disp(chan);
    u32 len;
    u8* img;

    if (d->que != TARJETA_MEMORIA) return;
    switch (d->orden) {
    case 0xF1:
        if (d->pos > 2) {
            img = disp_img(chan, &len);
            if (img && len) memset(img + (d->addr & (len - 1) & ~(TARJETA_BLOQUE - 1)), 0xFF, TARJETA_BLOQUE);
            tarjeta_marcar_sucia(chan); /* RKO (17/11/26 14:39) — T8.7 (A): la imagen ha cambiado: se vuelca al acabar la operación */
            d->estado = (u8)((d->estado | ST_OCUPADA) & ~ST_LISTA);
            disp_armar(chan, EV_FIN, OSGetTime() + TARJETA_TICKS(TARJETA_CICLOS_FIN_ORDEN));
        }
        break;
    case 0xF2:
        if (d->pos >= 5) {
            if (d->prog) tarjeta_marcar_sucia(chan); /* RKO (17/11/26 14:39) — T8.7 (A): la página ya está en la imagen (DMA o inmediata) */
            d->estado = (u8)((d->estado | ST_OCUPADA) & ~ST_LISTA);
            disp_armar(chan, EV_FIN, OSGetTime() + TARJETA_TICKS(TARJETA_CICLOS_FIN_ORDEN));
        }
        break;
    case 0x89:
        d->estado &= (u8)~(ST_ERR_BORRADO | ST_ERR_PROGRAMA);
        break;
    default:
        break;
    }
    d->orden = 0xFF;
}

/* ------------------------------------------------------------------------------------------------- API del EXI ---- */
static int exi_sondear(s32 chan) { /* __EXIProbe */
    EXIControlG* x;

    if (chan == 2) return 1;
    x = ecb(chan);
    if (!presente(chan)) {
        x->idTime = 0;
        return 0;
    }
    return 1;
}

static int exi_conectar(s32 chan, EXICallback cb) { /* __EXIAttach */
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();

    if ((x->state & EST_ATTACHED) || !exi_sondear(chan)) {
        OSRestoreInterrupts(e);
        return 0;
    }
    x->extCallback = cb ? GFNU(cb) : 0;
    x->state |= EST_ATTACHED;
    OSRestoreInterrupts(e);
    return 1;
}

BOOL EXIProbe(s32 chan) {
    gu32 id;
    int rc = exi_sondear(chan);
    if (rc && chan < 2 && ecb(chan)->idTime == 0) rc = EXIGetID(chan, 0, (u32*)&id) ? 1 : 0;
    return rc;
}

BOOL EXIAttach(s32 chan, EXICallback extCallback) {
    int e, rc;

    EXIProbe(chan);
    e = OSDisableInterrupts();
    if (ecb(chan)->idTime == 0) {
        OSRestoreInterrupts(e);
        return 0;
    }
    rc = exi_conectar(chan, extCallback);
    OSRestoreInterrupts(e);
    return rc;
}

BOOL EXIDetach(s32 chan) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();

    if (!(x->state & EST_ATTACHED)) {
        OSRestoreInterrupts(e);
        return 1;
    }
    if ((x->state & EST_LOCKED) && x->dev == 0) {
        OSRestoreInterrupts(e);
        return 0;
    }
    x->state &= ~EST_ATTACHED;
    OSRestoreInterrupts(e);
    return 1;
}

u32 EXIGetState(s32 chan) { return ecb(chan)->state; }

EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();
    u32 prev = x->exiCallback;

    x->exiCallback = exiCallback ? GFNU(exiCallback) : 0;
    OSRestoreInterrupts(e);
    int_quiza(chan);
    return prev ? GFNCALL(EXICallback, prev) : NULL;
}

BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();
    s32 i;

    if (x->state & EST_LOCKED) {
        if (unlockedCallback) {
            for (i = 0; i < x->items; i++) {
                if (x->queue[i].dev == dev) {
                    OSRestoreInterrupts(e);
                    return 0;
                }
            }
            if (x->items < 3) {
                x->queue[x->items].callback = GFNU(unlockedCallback);
                x->queue[x->items].dev = dev;
                x->items++;
            }
        }
        OSRestoreInterrupts(e);
        return 0;
    }
    x->state |= EST_LOCKED;
    x->dev = dev;
    OSRestoreInterrupts(e);
    return 1;
}

BOOL EXIUnlock(s32 chan) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();
    u32 cb;

    if (!(x->state & EST_LOCKED)) {
        OSRestoreInterrupts(e);
        return 0;
    }
    x->state &= ~EST_LOCKED;
    if (x->items > 0) {
        cb = x->queue[0].callback;
        if (--x->items > 0) {
            x->queue[0] = x->queue[1];
            x->queue[1] = x->queue[2];
        }
        GFNCALL(EXICallback, cb)(chan, NULL);
    }
    OSRestoreInterrupts(e);
    int_quiza(chan);
    return 1;
}

BOOL EXISelect(s32 chan, u32 dev, u32 freq) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();

    (void)freq;
    if ((x->state & EST_SELECTED) ||
        (chan != 2 && ((dev == 0 && !(x->state & EST_ATTACHED) && !exi_sondear(chan)) || !(x->state & EST_LOCKED) || x->dev != dev))) {
        OSRestoreInterrupts(e);
        return 0;
    }
    x->state |= EST_SELECTED;
    if (chan < 2 && dev == 0 && presente(chan)) {
        disp(chan)->pos = 0;
        disp(chan)->orden = 0xFF;
    }
    OSRestoreInterrupts(e);
    return 1;
}

BOOL EXIDeselect(s32 chan) {
    EXIControlG* x = ecb(chan);
    int e = OSDisableInterrupts();
    u32 dev = x->dev;

    if (!(x->state & EST_SELECTED)) {
        OSRestoreInterrupts(e);
        return 0;
    }
    x->state &= ~EST_SELECTED;
    if (chan < 2 && dev == 0 && presente(chan)) cable_fin(chan);
    OSRestoreInterrupts(e);
    if (chan != 2 && dev == 0) return exi_sondear(chan) ? 1 : 0;
    return 1;
}

/* el búfer va en el orden del cable (= memoria de la consola) */
static BOOL exi_inmediata(s32 chan, u8* buf, s32 len, u32 type) {
    EXIControlG* x = ecb(chan);
    s32 i;

    if (!(x->state & EST_SELECTED)) return 0;
    if (chan >= 2 || x->dev != 0 || !presente(chan)) { /* nada al otro lado: se lee 0xFF */
        if (type == EXI_READ)
            for (i = 0; i < len; i++) buf[i] = 0xFF;
        return 1;
    }
    for (i = 0; i < len; i++) {
        if (type == EXI_READ) buf[i] = cable_leer(chan);
        else if (type == EXI_WRITE) cable_escribir(chan, buf[i]);
        else { /* EXI_READWRITE */
            u8 o = cable_leer(chan);
            disp(chan)->pos--;
            cable_escribir(chan, buf[i]);
            buf[i] = o;
        }
    }
    return 1;
}

BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    (void)callback; /* el CARD pasa NULL y espera con EXISync */
    if (len <= 0 || len > 4) return 0;
    return exi_inmediata(chan, (u8*)buf, len, type);
}

BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 mode) { return exi_inmediata(chan, (u8*)buf, len, mode); }

BOOL EXISync(s32 chan) { return (ecb(chan)->state & EST_SELECTED) ? 1 : 0; }

BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    EXIControlG* x = ecb(chan);
    TarjetaDisp* d;
    u32 n;
    u8* img;
    u64 ciclos;
    int e = OSDisableInterrupts();

    if (!(x->state & EST_SELECTED) || chan >= 2 || x->dev != 0 || !presente(chan) || disp(chan)->que != TARJETA_MEMORIA) {
        OSRestoreInterrupts(e);
        return 0;
    }
    d = disp(chan);
    img = disp_img(chan, &n);
    x->tcCallback = callback ? GFNU(callback) : 0;
    x->state |= EST_DMA;
    if (type == EXI_READ) {
        u32 a = d->addr & (n - 1);
        if (d->orden == 0x52 && img && a + (u32)len <= n) memcpy(buf, img + a, (size_t)len);
        else memset(buf, 0xFF, (size_t)len);
        ciclos = (u64)len * TARJETA_CICLOS_BYTE_LEER;
    } else {
        u32 a = d->addr & (n - 1);
        if (d->orden == 0xF2 && img && a + (u32)len <= n) {
            memcpy(img + a, buf, (size_t)len);
            d->prog = 1;
        }
        ciclos = (u64)len * TARJETA_CICLOS_BYTE_ESCRIBIR;
    }
    d->pos += (u32)len;
    disp_armar(chan, EV_TC, OSGetTime() + TARJETA_TICKS(ciclos));
    OSRestoreInterrupts(e);
    return 1;
}

/* id: puntero del host a un u32 de la RAM de consola (big-endian; A pasa un gu32) */
s32 EXIGetID(s32 chan, u32 dev, u32* id) {
    EXIControlG* x;
    int e, err;
    u8 cmd[2] = {0, 0}, b[4];

    if (chan >= 2 || dev != 0) return 0; /* ni puerto serie 1 ni otros aparatos en el port */
    x = ecb(chan);
    if (!exi_sondear(chan)) return 0;
    if (x->idTime == ID_TIME) {
        ((gu32*)id)->v = x->id; /* el id va en RAM de consola (A pasa un gu32): big-endian */
        return x->idTime;
    }
    if (!exi_conectar(chan, NULL)) return 0;
    e = OSDisableInterrupts();
    err = !EXILock(chan, dev, NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            err |= !EXIImm(chan, cmd, 2, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, b, 4, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    OSRestoreInterrupts(e);
    EXIDetach(chan);
    if (err) return 0;
    e = OSDisableInterrupts();
    x->id = ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
    ((gu32*)id)->v = x->id;
    x->idTime = ID_TIME;
    OSRestoreInterrupts(e);
    return x->idTime;
}

/* --------------------------------------------------------------------------------------- las bajas del CARD (tp) ---- */
#define AD1(x) ((u8)(((x) >> 17) & 0x7f))
#define AD2(x) ((u8)(((x) >> 9) & 0xff))
#define AD3(x) ((u8)(((x) >> 7) & 0x03))
#define BA(x)  ((u8)((x) & 0x7f))
#define CARD_FREQ EXI_FREQ_16M

s32 __CARDReadStatus(s32 chan, u8* status) {
    BOOL err;
    u8 cmd[4] = {0x83, 0, 0, 0};

    if (!EXISelect(chan, 0, CARD_FREQ)) return CARD_RESULT_NOCARD;
    err = FALSE;
    err |= !EXIImm(chan, cmd, 2, EXI_WRITE, NULL);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, status, 1, EXI_READ, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

s32 __CARDClearStatus(s32 chan) {
    BOOL err;
    u8 cmd[4] = {0x89, 0, 0, 0};

    if (!EXISelect(chan, 0, CARD_FREQ)) return CARD_RESULT_NOCARD;
    err = FALSE;
    err |= !EXIImm(chan, cmd, 1, EXI_WRITE, NULL);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/* RKO (16/11/26 14:57) — T8.5 (B): SetupTimeoutAlarm (en línea en __CARDStart del DOL) es la misma que usa Retry: card_alarma_vencimiento de
 * os/card.h (antes había una copia aquí, alarma_vencimiento, con las mismas cuentas; pendiente de T8.4). */
s32 __CARDStart(s32 chan, CARDCallback txCallback, CARDCallback exiCallback) {
    int e = OSDisableInterrupts();
    CARDControl* card = card_block(chan);
    s32 result;

    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else {
        if (txCallback) card->txCallback = GFNU(txCallback);
        if (exiCallback) card->exiCallback = GFNU(exiCallback);
        card->unlockCallback = GFNU(UnlockedCallback);
        if (!EXILock(chan, 0, __CARDUnlockedHandler)) {
            result = CARD_RESULT_BUSY;
        } else {
            card->unlockCallback = 0;
            if (!EXISelect(chan, 0, CARD_FREQ)) {
                EXIUnlock(chan);
                result = CARD_RESULT_NOCARD;
            } else {
                card_alarma_vencimiento(card);
                result = CARD_RESULT_READY;
            }
        }
    }
    OSRestoreInterrupts(e);
    return result;
}

s32 __CARDReadSegment(s32 chan, CARDCallback callback) {
    CARDControl* card = card_block(chan);
    u8 cmd[5];
    s32 result;

    card->cmd[0] = 0x52;
    card->cmd[1] = AD1(card->addr);
    card->cmd[2] = AD2(card->addr);
    card->cmd[3] = AD3(card->addr);
    card->cmd[4] = BA(card->addr);
    card->cmdlen = 5;
    card->mode = 0;
    card->retry = 0;
    result = __CARDStart(chan, callback, 0);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        memcpy(cmd, card->cmd, 5);
        if (!EXIImmEx(chan, cmd, card->cmdlen, EXI_WRITE) ||
            !EXIImmEx(chan, DP(u8, card->workArea + 0x200u), card->latency, EXI_WRITE) ||
            !EXIDma(chan, DP(void, card->buffer), 512, card->mode, __CARDTxHandler)) {
            card->txCallback = 0;
            EXIDeselect(chan);
            EXIUnlock(chan);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    return result;
}

s32 __CARDWritePage(s32 chan, CARDCallback callback) {
    CARDControl* card = card_block(chan);
    u8 cmd[5];
    s32 result;

    card->cmd[0] = 0xF2;
    card->cmd[1] = (u8)(card->pageSize > 0x80 ? (AD1(card->addr) | 0x80) : AD1(card->addr));
    card->cmd[2] = AD2(card->addr);
    card->cmd[3] = AD3(card->addr);
    card->cmd[4] = BA(card->addr);
    card->cmdlen = 5;
    card->mode = 1;
    card->retry = 3;
    result = __CARDStart(chan, 0, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        memcpy(cmd, card->cmd, 5);
        if (!EXIImmEx(chan, cmd, card->cmdlen, EXI_WRITE) ||
            !EXIDma(chan, DP(void, card->buffer), card->pageSize, card->mode, __CARDTxHandler)) {
            card->exiCallback = 0;
            EXIDeselect(chan);
            EXIUnlock(chan);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    return result;
}

s32 __CARDEraseSector(s32 chan, u32 addr, CARDCallback callback) {
    CARDControl* card = card_block(chan);
    u8 cmd[3];
    s32 result;

    if (card->pageSize > 0x80) {
        if (callback) callback(chan, 0);
        return 0;
    }
    card->cmd[0] = 0xF1;
    card->cmd[1] = AD1(addr);
    card->cmd[2] = AD2(addr);
    card->cmdlen = 3;
    card->mode = (u32)-1;
    card->retry = 3;
    result = __CARDStart(chan, 0, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        memcpy(cmd, card->cmd, 3);
        if (!EXIImmEx(chan, cmd, card->cmdlen, EXI_WRITE)) {
            result = CARD_RESULT_NOCARD;
            card->exiCallback = 0;
        } else {
            result = CARD_RESULT_READY;
        }
        EXIDeselect(chan);
        EXIUnlock(chan);
    }
    return result;
}

s32 __CARDUnlock(s32 chan, u8 flashID[12]) {
    u32 len;
    u8* img = disp_img(chan, &len);

    if (!presente(chan) || disp(chan)->que != TARJETA_MEMORIA || img == NULL) return CARD_RESULT_NOCARD;
    tarjeta_flashid_de(img, flashID);
    disp_armar(chan, EV_DESBLOQUEO, OSGetTime() + TARJETA_TICKS_DESBLOQUEO);
    return CARD_RESULT_READY;
}

/* ------------------------------------------------------------------------------------------- arranque y pruebas ---- */
static void disp_poner(s32 chan) {
    TarjetaDisp* d = disp(chan);
    u32 len = 0;
    int que = tarjeta_ranura(chan, NULL, &len);

    memset(d, 0, sizeof(*d));
    d->que = (u8)que;
    d->orden = 0xFF;
    d->estado = ST_LISTA; /* bloqueada, como al encenderla */
    d->id = que == TARJETA_MEMORIA ? tarjeta_id_de(len) : que == TARJETA_OTRO ? ID_OTRO : 0;
}

void gos_tarjeta_reset(void) {
    if (gos_tarjeta() == TARJETA_NO) return;
    disp_poner(0);
    disp_poner(1);
}

int gos_tarjeta_insertar(s32 chan, int que, const u8* img, u32 len) {
    EXIControlG* x;
    TarjetaDisp* d;
    int e;

    if (chan < 0 || chan > 1 || gos_tarjeta() == TARJETA_NO) return -1;
    if (tarjeta_ranura_poner(chan, que, img, len) != 0) return -1;
    x = ecb(chan);
    d = disp(chan);
    e = OSDisableInterrupts();
    OSCancelAlarm(&d->alarm);
    disp_poner(chan);
    x->idTime = 0;
    if (x->state & EST_ATTACHED) { /* EXTIntrruptHandler: se ha sacado lo que había */
        u32 cb = x->extCallback;
        x->state &= ~EST_ATTACHED;
        if (cb) {
            x->extCallback = 0;
            GFNCALL(EXICallback, cb)(chan, NULL);
        }
    }
    OSRestoreInterrupts(e);
    return 0;
}

void gos_tarjeta_error(s32 chan, u8 bits) {
    if (presente(chan)) disp(chan)->err_iny = bits & (ST_ERR_BORRADO | ST_ERR_PROGRAMA);
}
