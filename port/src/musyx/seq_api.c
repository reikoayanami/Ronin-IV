/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/seq_api.c (0x801E6CF4-0x801E6EF4, la API del secuenciador). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: B. */
#include "musyx/mx_port.h"
/* RKO (19/11/26 13:15) — T8.14 (B): las 6 funciones del DOL, desde libs/musyx/src/musyx/runtime/seq_api.c (AxioDL, MIT; 2.0.3) comprobado contra el
 * asm (build/G4NJDA/asm/musyx/seq_api.s). Las cuatro sndSeq* son la orden de seq.c entre hwDisableIrq/hwEnableIrq (no las llama el
 * juego, solo seq.c: no miran el interruptor). seqGetMIDIPriority indexa con la dirección del array (8 juegos × 16 canales, sin tope
 * como el asm); seqGetInstanceForVoice recorre 8 veces lo mismo (como libs/musyx y el asm). */
#include "musyx/mx_hw.h"
#include "musyx/mx_stream.h"

/* seq.c (A) */
void seqSpeed(u32 seqId, u16 speed);
void seqContinue(u32 seqId);
void seqMute(u32 seqId, u32 mask1, u32 mask2);
void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode);

extern gu16 seqMIDIPriority[8][16];
extern GPTR(SEQ_INSTANCE) seqActiveRoot; /* RKO (19/11/26 13:37) — T8.14 (B): con el tipo de mx_seq.h (A) */

void sndSeqSpeed(u32 seqId, u16 speed) {
    hwDisableIrq();
    seqSpeed(seqId, speed);
    hwEnableIrq();
}

void sndSeqContinue(u32 seqId) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
}

void sndSeqMute(u32 seqId, u32 mask1, u32 mask2) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
}

void sndSeqVolume(u8 volume, u16 time, u32 seqId, u8 mode) {
    hwDisableIrq();
    seqVolume(volume, time, seqId, mode);
    hwEnableIrq();
}

/* seqMIDIPriority[set][channel] (set·32 + channel·2) */
u16 seqGetMIDIPriority(u8 set, u8 channel) {
    return DP(gu16, GADDR(seqMIDIPriority) + (u32)set * 32u + (u32)channel * 2u)->v;
}

/* el publicId de la primera secuencia activa con una nota de ese id (noteUsed[0], noteUsed[1], noteKeyOff); si no, -1 */
u32 seqGetInstanceForVoice(u32 vid) {
    u32 i, j, seq, n;

    for (i = 0; i < 8; i++) {
        for (seq = seqActiveRoot.v; seq != 0; seq = DP(SEQ_INSTANCE, seq)->next) {
            for (j = 0; j < 2; j++) {
                for (n = DP(SEQ_INSTANCE, seq)->noteUsed[j]; n != 0; n = DP(NOTE, n)->next) {
                    if (DP(NOTE, n)->id == vid) return DP(SEQ_INSTANCE, seq)->publicId;
                }
            }
            for (n = DP(SEQ_INSTANCE, seq)->noteKeyOff; n != 0; n = DP(NOTE, n)->next) {
                if (DP(NOTE, n)->id == vid) return DP(SEQ_INSTANCE, seq)->publicId;
            }
        }
    }
    return 0xFFFFFFFFu;
}
