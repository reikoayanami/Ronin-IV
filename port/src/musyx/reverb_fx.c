/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/reverb_fx.c (0x801FC4D4-0x801FC5C8, los callbacks auxiliares de la reverb HI). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: C. */
/* RKO (19/11/26 13:26) — T8.14 (C): las 3 funciones de la TU en el DOL, desde libs/musyx/src/musyx/runtime/StdReverb/reverb_fx.c (AxioDL, MIT)
 * comprobado contra el asm (build/G4NJDA/asm/musyx/reverb_fx.s; sndAuxCallbackShutdownReverbHI no está en el DOL). El juego registra
 * sndAuxCallbackReverbHI como auxiliar A del estudio 0, llama una vez a sndAuxCallbackPrepareReverbHI (fn_800D01C4) y la VM a
 * sndAuxCallbackUpdateSettingsReverbHI (fn_800D0010). Prepare y UpdateSettings, con gos_musyx() == 0, devuelven su shim de T5.58 (mxs_*,
 * os/musyx_shim.c). Los parámetros van a ReverbHICreate/Modify en el orden del asm: coloración (+0x1C8), tiempo (+0x1D0), mezcla (+0x1CC),
 * amortiguación, retardo previo y diafonía. */
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (la junta antes de cambiar los auxiliares) */

/* SND_AUX_REASON_BUFFERUPDATE (0) con tempDisableFX a 0: ReverbHICallback; PARAMETERUPDATE (1) y el resto, nada */
void sndAuxCallbackReverbHI(u8 reason, SND_AUX_INFO* info, u32 user) {
    SND_AUX_REVERBHI* rev = DP(SND_AUX_REVERBHI, user);

    if (reason != 0) return;
    if (rev->tempDisableFX != 0) return;
    ReverbHICallback(DP(gs32, info->data.bufferUpdate.left), DP(gs32, info->data.bufferUpdate.right),
                     DP(gs32, info->data.bufferUpdate.surround), rev);
}

/* tempDisableFX = 1, ReverbHIModify y tempDisableFX = 0; TRUE (no mira lo que devuelve Modify) */
u32 sndAuxCallbackUpdateSettingsReverbHI(SND_AUX_REVERBHI* rev) {
    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) return mxs_sndAuxCallbackUpdateSettingsReverbHI((void*)rev);
    rev->tempDisableFX = 1;
    ReverbHIModify(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
    rev->tempDisableFX = 0;
    return TRUE;
}

/* tempDisableFX = 0 y ReverbHICreate; devuelve lo que devuelva */
u32 sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI* rev) {
    mx_aux_hilo_juntar(); /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4: con el hilo de los auxiliares, lo apuntado acaba antes de cambiarlos */
    if (!gos_musyx()) return mxs_sndAuxCallbackPrepareReverbHI((void*)rev);
    rev->tempDisableFX = 0;
    return ReverbHICreate(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay, rev->crosstalk);
}
