/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/delay_fx.c (0x801FD43C-0x801FD7E8, los callbacks auxiliares del eco). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: C. */
/* RKO (19/11/26 13:26) — T8.14 (C): las 4 funciones del eco, desde libs/musyx/src/musyx/runtime/Delay/delay_fx.c (AxioDL, MIT) comprobado contra el
 * asm (build/G4NJDA/asm/musyx/delay_fx.s). El juego registra sndAuxCallbackDelay como auxiliar B del estudio 0 (sndSetAuxProcessingCallbacks,
 * fn_800D01C4) y llama una vez a sndAuxCallbackPrepareDelay. Con gos_musyx() == 0 las tres de los ajustes (Prepare/UpdateSettings/Shutdown)
 * devuelven su shim de T5.58 (mxs_*, os/musyx_shim.c: lo de siempre); el callback de cada tic solo lo llama el C de MusyX. Lecturas y
 * escrituras en el orden del asm (los búferes podrían solaparse con la estructura): en el bucle, cada valor de retroalimentación y de salida
 * se relee de la estructura, y el tamaño de los búferes se relee en cada vuelta de la puesta a cero. */
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "guest/ppcint.h"
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (la junta antes de cambiar los auxiliares) */

/* s32·u32 de 32 bits (mullw) y >> 7 aritmético (srawi) */
static inline s32 dly_mul7(s32 a, u32 b) { return (s32)((u32)a * b) >> 7; }

/* SND_AUX_REASON_BUFFERUPDATE (0): 160 muestras por canal; el búfer de cada canal es un anillo de currentSize bloques de 160 s32 */
void sndAuxCallbackDelay(u8 reason, SND_AUX_INFO* info, u32 user) {
    SND_AUX_DELAY* c = DP(SND_AUX_DELAY, user);
    gs32 *lb, *rb, *sb, *left, *right, *sur;
    u32 i;

    if (reason != 0) return; /* PARAMETERUPDATE (1) y el resto: nada */
    lb = DP(gs32, c->left + c->currentPos[0] * 0x280u);
    rb = DP(gs32, c->right + c->currentPos[1] * 0x280u);
    sb = DP(gs32, c->sur + c->currentPos[2] * 0x280u);
    left = DP(gs32, info->data.bufferUpdate.left);
    right = DP(gs32, info->data.bufferUpdate.right);
    sur = DP(gs32, info->data.bufferUpdate.surround);
    for (i = 0; i < 160; i++) {
        s32 l = lb->v, r, s, t;

        t = dly_mul7(l, c->currentFeedback[0]);
        t += left->v;
        r = rb->v;
        s = sb->v;
        (lb++)->v = t;
        t = dly_mul7(r, c->currentFeedback[1]);
        t += right->v;
        (rb++)->v = t;
        t = dly_mul7(s, c->currentFeedback[2]);
        t += sur->v;
        (sb++)->v = t;
        (left++)->v = dly_mul7(l, c->currentOutput[0]);
        (right++)->v = dly_mul7(r, c->currentOutput[1]);
        (sur++)->v = dly_mul7(s, c->currentOutput[2]);
    }
    for (i = 0; i < 3; i++) { /* (pos + 1) % tamaño con divwu (tamaño 0: divwu da 0 y queda pos + 1) */
        u32 p = c->currentPos[i] + 1, n = c->currentSize[i];

        c->currentPos[i] = p - PPC_DIVWU(p, n) * n;
    }
}

/* Shutdown y, por canal, tamaño = ((delay - 5)·32 + 159) / 160 bloques (mulhwu por 0xCCCCCCCD y >> 7: la división sin signo exacta),
 * posición 0, feedback·128/100 y output·128/100 (mulhwu por 0x51EB851F y >> 5: exacta); reserva tamaño·0x280 B por canal y los pone a
 * 0. TRUE. */
u32 sndAuxCallbackUpdateSettingsDelay(SND_AUX_DELAY* delay) {
    gs32 *l, *r, *s;
    u32 i;

    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) return mxs_sndAuxCallbackUpdateSettingsDelay((void*)delay);
    sndAuxCallbackShutdownDelay(delay);
    for (i = 0; i < 3; i++) {
        delay->currentSize[i] = ((delay->delay[i] - 5u) * 32u + 159u) / 160u;
        delay->currentPos[i] = 0;
        delay->currentFeedback[i] = (delay->feedback[i] << 7) / 100u;
        delay->currentOutput[i] = (delay->output[i] << 7) / 100u;
    }
    delay->left = GADDR(salMalloc(delay->currentSize[0] * 0x280u));
    delay->right = GADDR(salMalloc(delay->currentSize[1] * 0x280u));
    delay->sur = GADDR(salMalloc(delay->currentSize[2] * 0x280u));
    l = DP(gs32, delay->left); /* los tres punteros se leen antes de los bucles */
    r = DP(gs32, delay->right);
    s = DP(gs32, delay->sur);
    for (i = 0; i < delay->currentSize[0] * 160u; i++) (l++)->v = 0;
    for (i = 0; i < delay->currentSize[1] * 160u; i++) (r++)->v = 0;
    for (i = 0; i < delay->currentSize[2] * 160u; i++) (s++)->v = 0;
    return TRUE;
}

/* sin búfer izquierdo (nada que liberar) y UpdateSettings. GNT4 la llama una vez (fn_800D01C4) con 250/250/10 ms: 49, 49 y 1 bloques */
u32 sndAuxCallbackPrepareDelay(SND_AUX_DELAY* delay) {
    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) return mxs_sndAuxCallbackPrepareDelay((void*)delay);
    delay->left = 0;
    return sndAuxCallbackUpdateSettingsDelay(delay);
}

/* con búfer izquierdo, libera los tres; TRUE */
u32 sndAuxCallbackShutdownDelay(SND_AUX_DELAY* delay) {
    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) return mxs_sndAuxCallbackShutdownDelay((void*)delay);
    if (delay->left != 0) {
        salFree(DP(void, delay->left));
        salFree(DP(void, delay->right));
        salFree(DP(void, delay->sur));
    }
    return TRUE;
}
