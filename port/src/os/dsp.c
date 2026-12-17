/* RKO (18/11/26 20:32) — T8.9 (C): el SDK de la DSP del DOL en C del port: dsp.c (0x80178D98-0x80178F18), dsp_debug.c (0x80178F18) y dsp_task.c
 * (0x80178F68-0x801797EC), las 12 funciones que trae el DOL. C de zeldaret/tp libs/dolphin/src/dsp/{dsp,
 * dsp_task,dsp_debug}.c (CC0), que casa con el DOL (configure.py, Matching); comprobado frente al asm (build/G4NJDA/asm/dolphin/dsp/dsp*.s; mismas
 * direcciones en SG4JDA). Adaptado al port: las tareas (DSPTaskInfo) en RAM de consola (DSPTaskInfoG, os/dsp.h; punteros de consola), las
 * variables en sus direcciones del DOL (__DSP_*), las callbacks por GFNCALL y los registros de la DSP (__DSPRegs) en la DSP virtual
 * (os/dsp.h, dsp_virtual.c, GOS_STATE + 0x500).
 *
 * El interruptor (os/sonido.h): DSPInit la llama CARDInit siempre; con gos_musyx() == 0 hace exactamente lo de T8.5 (aram.c): colas a 0,
 * __DSP_init_flag y OSRegisterVersion, sin tocar la DSP virtual. Con gos_musyx() == 1, además, las dos escrituras del DSPCR. Las demás solo
 * las llama MusyX (con 0 no se alcanzan) y no miran el interruptor.
 *
 * No se modelan: __OSSetInterruptHandler(7, __DSPHandler) y __OSUnmaskInterrupts(0x01000000) (el port no tiene tabla de interrupciones: la
 * DSP virtual llama a __DSPHandler desde su alarma, como aram.c a __ARHandler), ni OSClearContext/OSSetCurrentContext de __DSPHandler (el
 * port no guarda contextos de la FPU). __DSP_debug_printf no hace nada (en el DOL solo guarda los registros variádicos en su pila); DSPInit y
 * __DSP_boot_task la llaman como el asm. Las esperas del buzón («while (DSPCheckMail…)») son las del asm: la DSP virtual lee
 * en el acto lo que le manda la CPU y su correo ya está puesto cuando llega la interrupción, así que no dan vueltas. */
#include <stdio.h>
#include <stdlib.h>

#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "os/dsp.h"
#include "os/gos.h"
#include "os/sonido.h"

#define V(n) (DV(gu32, n).v)
#define DSP_init_flag      V(guest___DSP_init_flag_80277708)
#define DSP_curr_task      V(guest___DSP_curr_task)
#define DSP_first_task     V(guest___DSP_first_task)
#define DSP_last_task      V(guest___DSP_last_task)
#define DSP_tmp_task       V(guest___DSP_tmp_task)
#define DSP_rude_task      V(guest___DSP_rude_task)
#define DSP_rude_pending   V(guest___DSP_rude_task_pending)

static DSPTaskInfoG* tk(u32 a) { return DP(DSPTaskInfoG, a); }
static void cb(u32 f, u32 task) {
    if (f != 0) GFNCALL(DSPCallback, f)(DP(void, task));
}

void OSRegisterVersion(const char* id);

/* ------------------------------------------------------------------------------------------------------------- dsp.c ---- */
u32 DSPCheckMailToDSP(void) { return (gos_dsp_leer(0) & 0x8000u) >> 15; }

u32 DSPCheckMailFromDSP(void) { return (gos_dsp_leer(2) & 0x8000u) >> 15; }

/* la parte alta primero: leer la baja vacía el buzón */
u32 DSPReadMailFromDSP(void) {
    u32 hi = gos_dsp_leer(2);
    return hi << 16 | gos_dsp_leer(3);
}

void DSPSendMailToDSP(u32 mail) {
    gos_dsp_escribir(0, (u16)(mail >> 16));
    gos_dsp_escribir(1, (u16)mail);
}

/* RKO (16/11/26 14:58) — T8.5 (B), en aram.c hasta T8.9: DSPInit (0x80178DE4, desde el asm; la llaman CARDInit y MusyX). La primera vez:
 * OSRegisterVersion(__DSPVersion), y con las interrupciones cerradas las colas de tareas de la DSP a 0 y __DSP_init_flag = 1.
 * T8.9 (C): con gos_musyx() == 1, también el DSPCR: quita los bits 0xA8 y pone 0x800, y luego quita 0xAC (sin efecto en la DSP virtual). */
void DSPInit(void) {
    int old;

    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", "Apr  5 2004", "04:15:32");
    if ((s32)DSP_init_flag == 1) return;
    OSRegisterVersion(DP(const char, V(guest___DSPVersion)));
    old = OSDisableInterrupts();
    if (gos_musyx()) {
        gos_dsp_escribir(5, (u16)((gos_dsp_leer(5) & ~0xA8u) | 0x800u));
        gos_dsp_escribir(5, (u16)(gos_dsp_leer(5) & ~0xACu));
    }
    DSP_tmp_task = 0;
    DSP_curr_task = 0;
    DSP_last_task = 0;
    DSP_first_task = 0;
    DSP_init_flag = 1;
    OSRestoreInterrupts(old);
}

void* DSPAddTask(void* task) {
    u32 t = GADDR(task);
    int old = OSDisableInterrupts();

    __DSP_insert_task(task);
    tk(t)->state = 0;
    tk(t)->flags = 1;
    OSRestoreInterrupts(old);
    if (t == DSP_first_task) __DSP_boot_task(task);
    return task;
}

/* ------------------------------------------------------------------------------------------------------- dsp_debug.c ---- */
void __DSP_debug_printf(const char* fmt, ...) { (void)fmt; }

/* -------------------------------------------------------------------------------------------------------- dsp_task.c ---- */
static void enviar(u32 mail) {
    DSPSendMailToDSP(mail);
    while (DSPCheckMailToDSP() != 0) {
    }
}

/* la interrupción de la DSP (la llama la DSP virtual desde su alarma): reconoce DSPINT, lee el correo y lleva la máquina de tareas */
void __DSPHandler(s16 intr, void* context) {
    u32 mail, c;
    u16 tmp;

    (void)intr, (void)context;
    tmp = gos_dsp_leer(5);
    tmp = (u16)((tmp & ~0x28u) | 0x80u);
    gos_dsp_escribir(5, tmp);
    while (DSPCheckMailFromDSP() == 0) {
    }
    mail = DSPReadMailFromDSP();
    c = DSP_curr_task;
    if ((tk(c)->flags & 2u) && mail + 0x232F0000u == 2u) mail = 0xDCD10003u;

    switch (mail) {
    case 0xDCD10000u:
        tk(c)->state = 1;
        cb(tk(DSP_curr_task)->init_cb, DSP_curr_task);
        break;
    case 0xDCD10001u:
        tk(c)->state = 1;
        cb(tk(DSP_curr_task)->res_cb, DSP_curr_task);
        break;
    case 0xDCD10002u:
        if (DSP_rude_pending) {
            if (c == DSP_rude_task) {
                enviar(0xCDD10003u);
                DSP_rude_task = 0;
                DSP_rude_pending = 0;
                cb(tk(DSP_curr_task)->res_cb, DSP_curr_task);
            } else {
                enviar(0xCDD10001u);
                __DSP_exec_task(DP(void, DSP_curr_task), DP(void, DSP_rude_task));
                tk(DSP_curr_task)->state = 2;
                DSP_curr_task = DSP_rude_task;
                DSP_rude_task = 0;
                DSP_rude_pending = 0;
            }
        } else if (tk(c)->next == 0) {
            if (c == DSP_first_task) {
                enviar(0xCDD10003u);
                cb(tk(DSP_curr_task)->res_cb, DSP_curr_task);
            } else {
                enviar(0xCDD10001u);
                __DSP_exec_task(DP(void, DSP_curr_task), DP(void, DSP_first_task));
                tk(DSP_curr_task)->state = 2;
                DSP_curr_task = DSP_first_task;
            }
        } else {
            enviar(0xCDD10001u);
            __DSP_exec_task(DP(void, DSP_curr_task), DP(void, tk(DSP_curr_task)->next));
            tk(DSP_curr_task)->state = 2;
            DSP_curr_task = tk(DSP_curr_task)->next;
        }
        break;
    case 0xDCD10003u:
        if (DSP_rude_pending) {
            cb(tk(DSP_curr_task)->done_cb, DSP_curr_task);
            enviar(0xCDD10001u);
            __DSP_exec_task(NULL, DP(void, DSP_rude_task));
            __DSP_remove_task(DP(void, DSP_curr_task));
            DSP_curr_task = DSP_rude_task;
            DSP_rude_task = 0;
            DSP_rude_pending = 0;
        } else if (tk(c)->next == 0) {
            if (c == DSP_first_task) {
                cb(tk(DSP_curr_task)->done_cb, DSP_curr_task);
                enviar(0xCDD10002u);
                tk(DSP_curr_task)->state = 3;
                __DSP_remove_task(DP(void, DSP_curr_task));
            } else {
                cb(tk(DSP_curr_task)->done_cb, DSP_curr_task);
                enviar(0xCDD10001u);
                tk(DSP_curr_task)->state = 3;
                __DSP_exec_task(NULL, DP(void, DSP_first_task));
                DSP_curr_task = DSP_first_task;
                __DSP_remove_task(DP(void, DSP_last_task));
            }
        } else {
            cb(tk(DSP_curr_task)->done_cb, DSP_curr_task);
            enviar(0xCDD10001u);
            tk(DSP_curr_task)->state = 3;
            __DSP_exec_task(NULL, DP(void, tk(DSP_curr_task)->next));
            DSP_curr_task = tk(DSP_curr_task)->next;
            __DSP_remove_task(DP(void, tk(DSP_curr_task)->prev));
        }
        break;
    case 0xDCD10004u:
        cb(tk(DSP_curr_task)->req_cb, DSP_curr_task);
        break;
    default:
        break; /* el SDK de release no avisa (el ASSERTMSG es de debug) */
    }
}

void __DSP_exec_task(void* curr, void* next) {
    u32 c = GADDR(curr), n = GADDR(next);

    if (c != 0) {
        enviar(tk(c)->dram_mmem_addr);
        enviar(tk(c)->dram_length);
        enviar(tk(c)->dram_addr);
    } else {
        enviar(0);
        enviar(0);
        enviar(0);
    }
    enviar(tk(n)->iram_mmem_addr);
    enviar(tk(n)->iram_length);
    enviar(tk(n)->iram_addr);
    if (tk(n)->state == 0) {
        enviar(tk(n)->dsp_init_vector);
        enviar(0);
        enviar(0);
        enviar(0);
    } else {
        enviar(tk(n)->dsp_resume_vector);
        enviar(tk(n)->dram_mmem_addr);
        enviar(tk(n)->dram_length);
        enviar(tk(n)->dram_addr);
    }
}

void __DSP_boot_task(void* task) {
    u32 t = GADDR(task);

    while (DSPCheckMailFromDSP() == 0) {
    }
    (void)DSPReadMailFromDSP(); /* 0x8071FEED (el ASSERT que lo comprueba es de debug) */
    enviar(0x80F3A001u);
    enviar(tk(t)->iram_mmem_addr);
    enviar(0x80F3C002u);
    enviar(tk(t)->iram_addr & 0xFFFFu);
    enviar(0x80F3A002u);
    enviar(tk(t)->iram_length);
    enviar(0x80F3B002u);
    enviar(0);
    enviar(0x80F3D001u);
    enviar(tk(t)->dsp_init_vector);
    __DSP_debug_printf("DSP is booting task: 0x%08X\n", t);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", tk(t)->iram_mmem_addr);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", tk(t)->iram_addr);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", tk(t)->iram_length);
    __DSP_debug_printf("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", tk(t)->dram_length);
    __DSP_debug_printf("__DSP_boot_task()  : Start Vector  : 0x%08X\n", tk(t)->dsp_init_vector);
}

void __DSP_insert_task(void* task) {
    u32 t = GADDR(task), temp;

    if (DSP_first_task == 0) {
        DSP_curr_task = t;
        DSP_first_task = DSP_last_task = t;
        tk(t)->next = tk(t)->prev = 0;
        return;
    }
    for (temp = DSP_first_task; temp != 0; temp = tk(temp)->next) {
        if (tk(t)->priority < tk(temp)->priority) {
            tk(t)->prev = tk(temp)->prev;
            tk(temp)->prev = t;
            tk(t)->next = temp;
            if (tk(t)->prev == 0) DSP_first_task = t;
            else tk(tk(t)->prev)->next = t;
            break;
        }
    }
    if (temp == 0) {
        tk(DSP_last_task)->next = t;
        tk(t)->next = 0;
        tk(t)->prev = DSP_last_task;
        DSP_last_task = t;
    }
}

void __DSP_remove_task(void* task) {
    u32 t = GADDR(task);

    tk(t)->flags = 0;
    tk(t)->state = 3;
    if (DSP_first_task == t) {
        if (tk(t)->next != 0) {
            DSP_first_task = tk(t)->next;
            tk(tk(t)->next)->prev = 0;
        } else {
            DSP_first_task = DSP_last_task = DSP_curr_task = 0;
        }
        return;
    }
    if (DSP_last_task == t) {
        DSP_last_task = tk(t)->prev;
        tk(tk(t)->prev)->next = 0;
        DSP_curr_task = DSP_first_task;
        return;
    }
    DSP_curr_task = tk(t)->next;
    tk(tk(t)->prev)->next = tk(t)->next;
    tk(tk(t)->next)->prev = tk(t)->prev;
}
