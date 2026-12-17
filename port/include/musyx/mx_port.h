/* RKO (18/11/26 20:16) — T8.9 (orq): contrato del C de MusyX en el port (port/src/musyx/, un fichero por TU del DOL, como os/card/).
 *
 * - Tipos: musyx/mx_tipos.h (GENERADO desde libs/musyx por tools/musyx/cabeceras.py; campo a campo igual que MWCC: `sonda`).
 * - Variables del DOL (synthVoice, dspVoice, dataSmpSDirs, gs, aramInfo…): por su nombre de symbols.txt con el tipo de mx_tipos.h
 *   (los arrays de punteros, gu32/DISC_PTR); las locales llevan la dirección en el nombre (tools/gen_guest.py, gnames.h).
 * - Punteros de consola: DP()/DP_SET()/GADDR(); punteros a función de consola: GFNCALL. Coma flotante: guest/ppcfp.h.
 * - EL INTERRUPTOR (os/sonido.h): gos_musyx() == 0 → lo de siempre: las entradas que llama el juego y que tenían shim (sndSetHooks,
 *   sndInit, sndPushGroup, sndPopGroup; las demás de la API siguen en os/musyx_shim.c hasta T8.14) devuelven su mxs_* SIN tocar nada
 *   más (lockstep IGUAL a T5.80). gos_musyx() == 1 (el sonido encendido; hasta T8.14, SCON4_SONIDO=1 SCON4_MUSYX=c) → el C del port. Las funciones internas de MusyX
 *   (hw*, data*, aram*, sal*) no miran el interruptor: con 0 nadie las llama.
 *   RKO (19/11/26 15:50) — T8.14 (D): SCON4_MUSYX ya no existe: gos_musyx() es «el sonido está encendido» (SCON4_SONIDO=1, o por defecto
 *   con la ventana visible), así que encendido MusyX es siempre el C del port; apagado, los mxs_* de siempre.
 * - Nada del host: el estado de MusyX vive en su .bss/.sbss del DOL, en el montón de HSD (salMalloc) y en la ARAM; el de la DSP
 *   virtual, en GOS_STATE+0x500 (os/sonido.h). */
#ifndef SCON4_MUSYX_MX_PORT_H
#define SCON4_MUSYX_MX_PORT_H

#include "musyx/mx_tipos.h"
#include "os/sonido.h"

/* los shims de T5.58 (os/musyx_shim.c) de las entradas que pasan al C del port */
void mxs_sndSetHooks(void* hooks);
s32 mxs_sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);
u32 mxs_sndPushGroup(void* prj_data, u16 gid, void* samples, void* sdir, void* pool);
u32 mxs_sndPopGroup(void);
/* RKO (19/11/26 07:23) — T8.12 (B): los de las 8 entradas de snd_synthapi.c (port/src/musyx/snd_synthapi.c) */
u32 mxs_sndFXCtrl(u32 vid, u8 ctrl, u8 value);
u32 mxs_sndFXKeyOff(u32 vid);
u32 mxs_sndFXStartPara(u16 fid, u8 vol, u8 pan, u8 studio, u8 numPara);
u32 mxs_sndFXCheck(u32 vid);
void mxs_sndVolume(u8 volume, u16 time, u8 volgroup);
void mxs_sndMasterVolume(u8 volume, u16 time, u8 music, u8 fx);
void mxs_sndOutputMode(u32 mode);
void mxs_sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB,
                                      u8 midiB, u32 seqIdB);
/* RKO (19/11/26 13:25) — T8.14 (C): los de las 7 de la reverb HI y el eco (port/src/musyx/{reverb,reverb_fx,delay_fx}.c; mx_s3d.h) */
u32 mxs_ReverbHICreate(void* rev, f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross);
u32 mxs_ReverbHIModify(void* rev, f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross);
u32 mxs_sndAuxCallbackPrepareReverbHI(void* rev);
u32 mxs_sndAuxCallbackUpdateSettingsReverbHI(void* rev);
u32 mxs_sndAuxCallbackShutdownDelay(void* del);
u32 mxs_sndAuxCallbackUpdateSettingsDelay(void* del);
u32 mxs_sndAuxCallbackPrepareDelay(void* del);

/* os/musyx_mem.c (hw_memory.c del DOL) */
void* salMalloc(u32 len);
void* salMallocPhysical(u32 len);
void salFree(void* addr);

#endif
