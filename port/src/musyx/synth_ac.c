/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/synth_ac.c (0x801F07E4-0x801F0904, el tono de las notas). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: B. */
#include "musyx/mx_port.h"
/* RKO (19/11/26 13:15) — T8.14 (B): sndPitchUpOne y sndGetPitch, desde libs/musyx/src/musyx/runtime/synth_ac.c (AxioDL, MIT) comprobado contra el asm
 * (build/G4NJDA/asm/musyx/synth_ac.s): u32 → float con un redondeo a simple (la resta de 2^52 en fsubs), fmuls con los operandos en el
 * orden del asm, fctiwz y __cvt_fp2unsigned (guest/ppcfp.h). Las tablas toneup_tab/tonedown_tab (128 floats cada una, seguidas) se leen
 * con la dirección: con un salto de más de 127 semitonos el asm lee fuera (lfsx sin tope), y aquí igual. Devuelven u16 como las declara
 * synth.c (mx_stream.h); el asm deja el valor entero en r3, pero su único llamador solo usa los 16 bits bajos. */
#include "musyx/mx_stream.h"
#include "musyx/mx_synth.h"
#include "guest/ppcfp.h"

extern gf32 toneup_tab_8021DA50[128];
extern gf32 tonedown_tab_8021DC50[128];
extern const gf32 lbl_8027C408; /* 1,0594631 (un semitono) */
extern const gf32 gsym_8027C418; /* @54 = 4096 */

/* note · 1,0594631 (fctiwz) */
u16 sndPitchUpOne(u16 note) {
    return (u16)PPC_FCTIWZ(PPC_FMULS(lbl_8027C408.v, PPC_FRSP((f64)note)));
}

/* el paso de tono (1.0 = 4096) de la tecla key para una muestra con sInfo (tecla original en el byte alto, frecuencia en los 24 bajos;
 * -1 = 0x40005622, tecla 64 a 22050 Hz): frecuencia · 2^(±semitonos/12) · 4096 / mixFrq */
u16 sndGetPitch(u8 key, u32 sInfo) {
    u32 okey, t;
    f32 frq;

    if (sInfo == 0xFFFFFFFFu) sInfo = 0x40005622u;
    okey = sInfo >> 24;
    if (key != okey) {
        t = okey < key ? GADDR(toneup_tab_8021DA50) + (key - okey) * 4u : GADDR(tonedown_tab_8021DC50) + (okey - key) * 4u;
        frq = PPC_FMULS(PPC_FRSP((f64)(sInfo & 0xFFFFFFu)), DP(gf32, t)->v);
    } else {
        frq = PPC_FRSP((f64)(sInfo & 0xFFFFFFu));
    }
    return (u16)PPC_FP2U(PPC_FDIVS(PPC_FMULS(gsym_8027C418.v, frq), PPC_FRSP((f64)synthInfo.mixFrq)));
}
