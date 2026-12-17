/* RKO (18/11/26 20:29) — T8.9 (C): la DSP de la GameCube en el port: el SDK de la DSP (port/src/os/dsp.c: dsp.c, dsp_task.c y dsp_debug.c del
 * DOL) sobre una DSP VIRTUAL A NIVEL DE BUZÓN en tiempo virtual (port/src/os/dsp_virtual.c). ADR 007 (decisión 7: la DSP no produce nada
 * que el juego lea; el audio es del renderizador del host, T8.16) y docs/f8/sonido.md §1.4.
 *
 * La DSP virtual solo existe con el C de MusyX (gos_musyx() == 1: el sonido encendido; hasta T8.14, SCON4_SONIDO=1 SCON4_MUSYX=c). Con gos_musyx() == 0 nadie la llama salvo
 * DSPInit (CARDInit la llama siempre), que entonces hace exactamente lo de antes de T8.9 (aram.c de T8.5): ni registros, ni alarmas, ni
 * GOS_STATE escrito; gos_dsp_reset no escribe nada.
 *
 * Lo que hace (sin audio: no lee los PB ni escribe la RAM de la consola):
 *  - los registros que lee y escribe el SDK (__DSPRegs[0-5]: los dos buzones y el DSPCR) viven en GOS_STATE + 0x500 (DspVirtual);
 *  - el buzón CPU→DSP se lee en el acto (como el HLE de Dolphin): DSPCheckMailToDSP da siempre 0 después de DSPSendMailToDSP;
 *  - tras el reinicio, la ROM de arranque deja su correo de sincronía 0x8071FEED en el buzón DSP→CPU (__DSP_boot_task lo espera); recibe
 *    los 10 correos de arranque de la tarea (0x80F3A001 dirección de la IRAM, 0x80F3C002 dirección en la DSP, 0x80F3A002 longitud,
 *    0x80F3B002 0, 0x80F3D001 vector de inicio) y DSP_LAT_ARRANQUE ticks después el microcódigo AX da 0xDCD10000 (DSP_INIT) con
 *    interrupción → __DSPHandler → init_cb (dspInitCallback de MusyX);
 *  - cada lista de órdenes (0xBABE0000 | tamaño y luego su dirección) se «ejecuta» sin leerla y DSP_LAT_LISTA ticks después da 0xDCD10001
 *    (DSP_RESUME) con interrupción → __DSPHandler → res_cb (dspResumeCallback);
 *  - la interrupción la entrega una OSAlarm (manejador en contexto de interrupción, con las interrupciones cerradas como en la consola):
 *    __DSPHandler(7, NULL). La máscara (DSPINTMSK del DSPCR) no se modela: la interrupción llega siempre (como AIINTMSK en ai.c).
 * Latencias (ticks del reloj del port, 40,5 MHz): un «periodo de DSP» del HLE de Dolphin, 36 000 ciclos de CPU = 3000 ticks ≈ 74 µs
 * (Source/Core/Core/HW/SystemTimers.cpp y DSPHLE/UCodes/AX.cpp, GPL-2.0-or-later: solo referencia, de memoria; no se copia nada). */
#ifndef PORT_OS_DSP_H
#define PORT_OS_DSP_H
#include "guest/gmem.h"
#include "os/gos.h"

/* DSPTaskInfo del SDK (dolphin/dsp.h), en RAM de consola */
typedef struct DISC_STRUCT DSPTaskInfoG {
    u32 state;              /* 0x00 0 nueva, 1 corriendo, 2 cedida, 3 acabada */
    u32 priority;           /* 0x04 */
    u32 flags;              /* 0x08 bit 0 activa, bit 1 cancelada */
    gmem_u32 iram_mmem_addr;/* 0x0C */
    u32 iram_length;        /* 0x10 */
    u32 iram_addr;          /* 0x14 */
    gmem_u32 dram_mmem_addr;/* 0x18 */
    u32 dram_length;        /* 0x1C */
    u32 dram_addr;          /* 0x20 */
    u16 dsp_init_vector;    /* 0x24 */
    u16 dsp_resume_vector;  /* 0x26 */
    gmem_u32 init_cb;       /* 0x28 funciones de consola: void (*)(DSPTaskInfo*) */
    gmem_u32 res_cb;        /* 0x2C */
    gmem_u32 done_cb;       /* 0x30 */
    gmem_u32 req_cb;        /* 0x34 */
    gmem_u32 next;          /* 0x38 */
    gmem_u32 prev;          /* 0x3C */
    u32 t_context[2];       /* 0x40 OSTime */
    u32 t_task[2];          /* 0x48 OSTime */
} DSPTaskInfoG;
GMEM_ASSERT_SIZE(DSPTaskInfoG, 0x50);

typedef void (*DSPCallback)(void* task);

/* ---- el SDK (port/src/os/dsp.c; prototipos del DOL, los nombres con __ pasan por gnames.h a guest___…) ---- */
u32 DSPCheckMailToDSP(void);
u32 DSPCheckMailFromDSP(void);
u32 DSPReadMailFromDSP(void);
void DSPSendMailToDSP(u32 mail);
void DSPInit(void);
void* DSPAddTask(void* task);
void __DSP_debug_printf(const char* fmt, ...);
void __DSPHandler(s16 intr, void* context);
void __DSP_exec_task(void* curr, void* next);
void __DSP_boot_task(void* task);
void __DSP_insert_task(void* task);
void __DSP_remove_task(void* task);
/* PPCArch.c del SDK (os/gx/gx_init.c): sync, sin efecto */
void PPCSync(void);

/* ---- la DSP virtual (port/src/os/dsp_virtual.c) ---- */
#define DSP_STATE        0x81FF0500u /* GOS_STATE + 0x500, hasta 0x81FF057F (reparto en os/sonido.h) */
#define DSP_LAT_ARRANQUE 3000        /* ticks del último correo de arranque a DSP_INIT */
#define DSP_LAT_LISTA    3000        /* ticks de la dirección de una lista de órdenes a DSP_RESUME */

/* Los registros de la DSP que usa el SDK: __DSPRegs[i] (0xCC005000 + 2·i), i = 0-5. Leer el 3 (buzón DSP→CPU, parte baja) lo vacía;
 * escribir el 1 (buzón CPU→DSP, parte baja) entrega el correo a la DSP virtual; en el 5 (DSPCR) los bits de interrupción (0x08, 0x20,
 * 0x80) se borran escribiendo 1 y lo demás se guarda sin efecto (la DSP virtual empieza en la ROM al encender: gos_dsp_reset). */
u16 gos_dsp_leer(int reg);
void gos_dsp_escribir(int reg, u16 v);
/* Lo llama gos_init: con gos_musyx() == 0 no hace nada; si no, la DSP recién encendida (en la ROM, con 0x8071FEED en el buzón). */
void gos_dsp_reset(void);

/* Para las pruebas y el registro: el estado de la DSP virtual */
typedef struct DISC_STRUCT DspVirtual {
    OSAlarm alarm;      /* 0x00 la próxima respuesta */
    u16 a_dsp_hi;       /* 0x28 buzón CPU→DSP (__DSPRegs[0], bit 15 = lleno) */
    u16 a_dsp_lo;       /* 0x2A __DSPRegs[1] */
    u16 de_dsp_hi;      /* 0x2C buzón DSP→CPU (__DSPRegs[2], bit 15 = lleno) */
    u16 de_dsp_lo;      /* 0x2E __DSPRegs[3] */
    u16 dspcr;          /* 0x30 __DSPRegs[5] */
    u8 fase;            /* 0x32 DSP_FASE_* */
    u8 evento;          /* 0x33 qué entrega la alarma: DSP_EV_* */
    u32 correo;         /* 0x34 el correo que dará la alarma */
    u32 n_arranque;     /* 0x38 correos de arranque recibidos */
    u32 cabecera;       /* 0x3C 0xBABE0000 | tamaño de la lista en curso (0: se espera una cabecera) */
    u32 lista;          /* 0x40 dirección de la última lista */
    u32 listas;         /* 0x44 listas recibidas desde gos_init */
    u32 iram;           /* 0x48 arranque: dirección de la IRAM en la RAM */
    u32 iram_len;       /* 0x4C */
    u32 vector;         /* 0x50 */
    u32 raros;          /* 0x54 correos que la DSP virtual no esperaba (diagnóstico; 0 en la consola) */
    u32 interrupciones; /* 0x58 interrupciones entregadas */
    u32 ultimo;         /* 0x5C el último correo recibido */
    u32 hora_lista[2];  /* 0x60 OSTime de la última lista */
} DspVirtual;
GMEM_ASSERT_SIZE(DspVirtual, 0x68);
enum { DSP_FASE_APAGADA = 0, DSP_FASE_ROM = 1, DSP_FASE_AX = 2 };
enum { DSP_EV_NADA = 0, DSP_EV_INIT = 1, DSP_EV_RESUME = 2 };
DspVirtual* gos_dsp(void);
#endif
