/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ snd_init.c (0x801F7BDC-0x801F7D14). Dueño: B.
 * RKO (18/11/26 20:31) — T8.9 (B): sndInit real (la única función de la TU en el DOL; DoInit va incrustada), desde
 * libs/musyx/src/musyx/runtime/snd_init.c (AxioDL, MIT; 2.0.3: DoInit con dataInitStack(aramGetFirstUserAddress(),
 * aramGetUserBytes(aramSize)) y dataInit(0, aramSize)) y comprobado contra el asm (build/G4NJDA/asm/musyx/snd_init.s). Con
 * gos_musyx() == 0, su shim (mxs_sndInit, os/musyx_shim.c) y nada más. GNT4 la llama una vez desde AudioInit con
 * (0x20, 0, 0x20, 8, 0, 0x600000) y no mira el resultado. */
#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"

extern SynthInfo synthInfo;
extern gu8 sndActive;
extern gu8 synthIdleWaitActive;

/* voces (tope 64) y estudios (tope 8) a synthInfo; hwInit a 32 kHz (su resultado si falla, sin activar nada); si va bien, la pila de
 * grupos y los datos sobre la ARAM de usuario, el secuenciador, el sintetizador (con las voces de synthInfo), streams, muestras
 * virtuales y 3D; sndActive = 1 y 0 */
s32 sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize) {
    gu32 frq;
    s32 ret;
    u32 base, nv;

    if (!gos_musyx()) return mxs_sndInit(voices, music, sfx, studios, flags, aramSize);
    sndActive.v = 0;
    synthInfo.voiceNum = voices <= 64 ? voices : 64;
    synthInfo.studioNum = studios <= 8 ? studios : 8;
    frq.v = 32000;
    synthInfo.maxMusic = music;
    synthInfo.maxSFX = sfx;
    ret = hwInit(&frq, synthInfo.voiceNum, synthInfo.studioNum, flags);
    if (ret != 0) return ret;
    base = aramGetFirstUserAddress();
    nv = synthInfo.voiceNum;
    dataInitStack(base, aramGetUserBytes(aramSize));
    dataInit(0, aramSize);
    seqInit();
    synthIdleWaitActive.v = 0;
    synthInit(32000, nv);
    streamInit();
    vsInit();
    s3dInit(flags);
    sndActive.v = 1;
    return 0;
}
