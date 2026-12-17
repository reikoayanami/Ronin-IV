/* RKO (18/11/26 20:30) — T8.9 (C): la DSP virtual a nivel de buzón, en tiempo virtual (contrato y latencias en include/os/dsp.h).
 *
 * Es lo que en la consola son los registros de la DSP (0xCC005000-0xCC00500B) y el microcódigo AX que corre en ella (el «dspSlave» de MusyX,
 * HashEctor 0x3AD3B7AC), visto solo desde el buzón: la ROM de arranque, el protocolo de arranque de la tarea y la respuesta a cada lista de
 * órdenes. NO produce audio (ADR 007, decisión 7): no lee la IRAM, la DRAM, la lista de órdenes ni los PB, y no escribe nada en la RAM de la
 * consola. Todo su estado está en GOS_STATE + 0x500 (DspVirtual): nada en estáticas del host. Solo existe con gos_musyx() == 1: con 0,
 * gos_dsp_reset no escribe nada y nadie llama a lo demás (DSPInit, la única función del SDK de la DSP que se alcanza con 0, no la toca).
 *
 * Referencias (solo leídas, nada copiado): el protocolo de la ROM y del SDK, en zeldaret/tp libs/dolphin/src/dsp/dsp_task.c (CC0, el C que
 * casa con el DOL); el comportamiento del buzón y las respuestas del AX, en Dolphin (Source/Core/Core/HW/DSP.cpp, DSPHLE/MailHandler.cpp,
 * DSPHLE/UCodes/ROM.cpp y AX.cpp, GPL-2.0-or-later): el buzón CPU→DSP se lee en el acto, la ROM saluda con 0x8071FEED, el AX da DSP_INIT
 * (0xDCD10000) al arrancar y DSP_RESUME (0xDCD10001) al acabar cada lista, siempre con interrupción. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/gmem.h"
#include "os/dsp.h"
#include "os/gos.h"
#include "os/sonido.h"

#define CORREO_ROM    0x8071FEEDu /* la ROM, recién reiniciada */
#define CORREO_INIT   0xDCD10000u /* el AX arrancado (DSP_INIT) */
#define CORREO_RESUME 0xDCD10001u /* lista acabada (DSP_RESUME) */
#define CABECERA_AX   0xBABE0000u /* cabecera de una lista de órdenes (la parte baja, su tamaño) */

/* bits del DSPCR (__DSPRegs[5]) */
#define CR_AIDINT 0x0008u
#define CR_ARINT  0x0020u
#define CR_DSPINT 0x0080u
#define CR_INTS   (CR_AIDINT | CR_ARINT | CR_DSPINT)

/* los 10 correos del arranque de una tarea (__DSP_boot_task): los pares son órdenes de la ROM, los impares sus datos */
static const u32 orden_arranque[5] = {0x80F3A001u, 0x80F3C002u, 0x80F3A002u, 0x80F3B002u, 0x80F3D001u};

DspVirtual* gos_dsp(void) { return DP(DspVirtual, DSP_STATE); }

static void dsp_raro(DspVirtual* d, u32 correo) {
    if (d->raros++ == 0)
        fprintf(stderr, "scon4: dsp virtual: correo 0x%08X inesperado (fase %u, evento %u, cabecera 0x%08X)\n", correo, d->fase, d->evento,
                d->cabecera);
}

/* el correo DSP→CPU (con el bit de lleno) */
static void dsp_dar(DspVirtual* d, u32 correo) {
    d->de_dsp_hi = (u16)((correo >> 16) | 0x8000u);
    d->de_dsp_lo = (u16)correo;
}

static void dsp_alarma(OSAlarm* alarm, void* context);

/* arma la respuesta ev (correo) dentro de lat ticks, atómicamente (lección de T8.1: cancelar, crear y armar sin rehabilitar en medio) */
static void dsp_armar(DspVirtual* d, u8 ev, u32 correo, OSTime lat) {
    int e = OSDisableInterrupts();

    if (d->evento != DSP_EV_NADA) dsp_raro(d, correo); /* la anterior aún sin entregar: MusyX no lo hace (espera a DSP_RESUME) */
    OSCancelAlarm(&d->alarm);
    OSCreateAlarm(&d->alarm);
    d->evento = ev;
    d->correo = correo;
    OSSetAlarm(&d->alarm, lat, dsp_alarma);
    OSRestoreInterrupts(e);
}

/* la interrupción de la DSP: en contexto de interrupción (el de las alarmas del SO del port) y con las interrupciones cerradas, como en la
 * consola; __DSPHandler lee el correo, lo reconoce en el DSPCR y llama a la callback de la tarea */
static void dsp_alarma(OSAlarm* alarm, void* context) {
    DspVirtual* d = gos_dsp();
    int e;

    (void)alarm, (void)context;
    if (d->evento == DSP_EV_NADA) return;
    if (d->evento == DSP_EV_INIT) d->fase = DSP_FASE_AX;
    d->evento = DSP_EV_NADA;
    dsp_dar(d, d->correo);
    d->dspcr |= CR_DSPINT;
    d->interrupciones++;
    e = OSDisableInterrupts();
    __DSPHandler(7, NULL);
    OSRestoreInterrupts(e);
}

/* la DSP lee el correo que le acaba de dejar la CPU */
static void dsp_recibir(DspVirtual* d, u32 correo) {
    d->ultimo = correo;
    switch (d->fase) {
    case DSP_FASE_ROM: {
        u32 n = d->n_arranque++;
        if (n >= 10) {
            dsp_raro(d, correo);
            return;
        }
        if ((n & 1) == 0) {
            if (correo != orden_arranque[n / 2]) dsp_raro(d, correo);
            return;
        }
        if (n == 1) d->iram = correo;
        else if (n == 5) d->iram_len = correo;
        else if (n == 9) {
            d->vector = correo;
            dsp_armar(d, DSP_EV_INIT, CORREO_INIT, DSP_LAT_ARRANQUE); /* la ROM copia la IRAM y salta al AX */
        }
        return;
    }
    case DSP_FASE_AX:
        if (d->cabecera == 0) {
            if ((correo & 0xFFFF0000u) == CABECERA_AX) d->cabecera = correo;
            else dsp_raro(d, correo); /* órdenes de tarea (0xCDD1xxxx): MusyX no cede la DSP */
            return;
        }
        d->cabecera = 0;
        d->lista = correo;
        d->listas++;
        {
            OSTime t = OSGetTime();
            d->hora_lista[0] = (u32)((u64)t >> 32);
            d->hora_lista[1] = (u32)t;
        }
        dsp_armar(d, DSP_EV_RESUME, CORREO_RESUME, DSP_LAT_LISTA);
        return;
    default:
        dsp_raro(d, correo);
        return;
    }
}

/* la DSP recién encendida (gos_init: también tras el reinicio en caliente de T8.7): en la ROM, con su correo de sincronía en el buzón. Las
 * alarmas del SO ya están vacías (alarm_reset va antes): basta con poner la estructura a 0 */
void gos_dsp_reset(void) {
    DspVirtual* d;

    if (!gos_musyx()) return;
    d = gos_dsp();
    memset(d, 0, sizeof *d);
    d->fase = DSP_FASE_ROM;
    dsp_dar(d, CORREO_ROM);
}

u16 gos_dsp_leer(int reg) {
    DspVirtual* d = gos_dsp();
    u16 v;

    switch (reg) {
    case 0: return d->a_dsp_hi;
    case 1: return d->a_dsp_lo;
    case 2: return d->de_dsp_hi;
    case 3: /* leer la parte baja vacía el buzón */
        v = d->de_dsp_lo;
        d->de_dsp_hi &= 0x7FFFu;
        return v;
    case 5: return d->dspcr;
    default: return 0;
    }
}

void gos_dsp_escribir(int reg, u16 v) {
    DspVirtual* d = gos_dsp();

    switch (reg) {
    case 0: d->a_dsp_hi = v; return;
    case 1: /* la parte baja completa el correo: la DSP lo lee en el acto y el buzón queda vacío */
        d->a_dsp_lo = v;
        {
            u32 correo = (u32)d->a_dsp_hi << 16 | v;
            d->a_dsp_hi &= 0x7FFFu;
            dsp_recibir(d, correo);
        }
        return;
    case 5:
        /* los bits de interrupción se borran escribiendo 1; lo demás se guarda (el bit 0x800 que pone DSPInit no reinicia nada: la DSP virtual
         * empieza en la ROM al encender, gos_dsp_reset, y DSPInit solo corre una vez por arranque) */
        d->dspcr = (u16)((v & ~CR_INTS) | (d->dspcr & CR_INTS & ~v));
        return;
    default: return;
    }
}
