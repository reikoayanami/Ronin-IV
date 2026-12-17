/* RKO (01/10/26 07:58) — T5.46: game/code_80042c40.c (0x80042C40-0x80042DE8, G4NJDA; trozo sin nombre en el hueco entre chr_phys.c y chr_util.c): fn_80042C40 sola, porque SCON4 la parchea (4 palabras en +0x10C, +0x118, +0x124 y +0x130: oris rX, 0x80/0x40/0x10/0x20 → ori rX, 1/2/4/8; ver docs/scon4/inventory.csv) y el resto del hueco tiene más parches. En el DOL, su asm original (G4NJDA; SG4JDA enlaza el asm parcheado); en el port, C con if (SCON4()). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)

void fn_80042C40();

asm void fn_80042C40() {
    nofralloc
    lwz r0, 0x154(r3)
    li r3, 0x0
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80042CE4
    rlwinm. r0, r5, 0, 12, 12
    beq lbl_80042C5C
    ori r3, r3, 0x2
lbl_80042C5C:
    rlwinm. r0, r5, 0, 13, 13
    beq lbl_80042C68
    ori r3, r3, 0x1
lbl_80042C68:
    rlwinm. r0, r5, 0, 15, 15
    beq lbl_80042C74
    ori r3, r3, 0x8
lbl_80042C74:
    rlwinm. r0, r5, 0, 14, 14
    beq lbl_80042C80
    ori r3, r3, 0x4
lbl_80042C80:
    rlwinm. r0, r5, 0, 8, 8
    beq lbl_80042C8C
    oris r3, r3, 0x4
lbl_80042C8C:
    rlwinm. r0, r5, 0, 9, 9
    beq lbl_80042C98
    oris r3, r3, 0x8
lbl_80042C98:
    rlwinm. r0, r5, 0, 11, 11
    beq lbl_80042CA4
    oris r3, r3, 0x2
lbl_80042CA4:
    rlwinm. r0, r5, 0, 10, 10
    beq lbl_80042CB0
    oris r3, r3, 0x1
lbl_80042CB0:
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_80042CBC
    oris r3, r3, 0x40
lbl_80042CBC:
    clrlwi. r0, r5, 31
    beq lbl_80042CC8
    oris r3, r3, 0x80
lbl_80042CC8:
    rlwinm. r0, r5, 0, 28, 28
    beq lbl_80042CD4
    oris r3, r3, 0x20
lbl_80042CD4:
    rlwinm. r0, r5, 0, 29, 29
    beq lbl_80042D74
    oris r3, r3, 0x10
    b lbl_80042D74
lbl_80042CE4:
    rlwinm. r0, r5, 0, 12, 12
    beq lbl_80042CF0
    ori r3, r3, 0x1
lbl_80042CF0:
    rlwinm. r0, r5, 0, 13, 13
    beq lbl_80042CFC
    ori r3, r3, 0x2
lbl_80042CFC:
    rlwinm. r0, r5, 0, 15, 15
    beq lbl_80042D08
    ori r3, r3, 0x4
lbl_80042D08:
    rlwinm. r0, r5, 0, 14, 14
    beq lbl_80042D14
    ori r3, r3, 0x8
lbl_80042D14:
    rlwinm. r0, r5, 0, 8, 8
    beq lbl_80042D20
    oris r3, r3, 0x8
lbl_80042D20:
    rlwinm. r0, r5, 0, 9, 9
    beq lbl_80042D2C
    oris r3, r3, 0x4
lbl_80042D2C:
    rlwinm. r0, r5, 0, 11, 11
    beq lbl_80042D38
    oris r3, r3, 0x1
lbl_80042D38:
    rlwinm. r0, r5, 0, 10, 10
    beq lbl_80042D44
    oris r3, r3, 0x2
lbl_80042D44:
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_80042D50
    oris r3, r3, 0x80
lbl_80042D50:
    clrlwi. r0, r5, 31
    beq lbl_80042D5C
    oris r3, r3, 0x40
lbl_80042D5C:
    rlwinm. r0, r5, 0, 28, 28
    beq lbl_80042D68
    oris r3, r3, 0x10
lbl_80042D68:
    rlwinm. r0, r5, 0, 29, 29
    beq lbl_80042D74
    oris r3, r3, 0x20
lbl_80042D74:
    rlwinm. r0, r5, 0, 22, 22
    beq lbl_80042D84
    lhz r0, 0x0(r4)
    or r3, r3, r0
lbl_80042D84:
    rlwinm. r0, r5, 0, 23, 23
    beq lbl_80042D94
    lhz r0, 0x2(r4)
    or r3, r3, r0
lbl_80042D94:
    rlwinm. r0, r5, 0, 21, 21
    beq lbl_80042DA4
    lhz r0, 0x4(r4)
    or r3, r3, r0
lbl_80042DA4:
    rlwinm. r0, r5, 0, 20, 20
    beq lbl_80042DB4
    lhz r0, 0x6(r4)
    or r3, r3, r0
lbl_80042DB4:
    rlwinm. r0, r5, 0, 25, 25
    beq lbl_80042DC4
    lhz r0, 0x8(r4)
    or r3, r3, r0
lbl_80042DC4:
    rlwinm. r0, r5, 0, 26, 26
    beq lbl_80042DD4
    lhz r0, 0xa(r4)
    or r3, r3, r0
lbl_80042DD4:
    rlwinm. r0, r5, 0, 27, 27
    beqlr
    lhz r0, 0xc(r4)
    or r3, r3, r0
    blr
}

#else
/* RKO (01/10/26 08:27) — T5.46: botones del mando (raw = palabra del pad del frame) → bits de entrada del personaje.
 * La cruceta y los sticks van en espejo según el flag 0x40 de +0x154; los bits de botón (0x10-0x800) añaden las
 * máscaras configuradas del puerto (pad: 7 medias palabras). SCON4 cambia los 4 bits de la cruceta del caso normal:
 * en vez de 0x800000/0x400000/0x100000/0x200000 da 1/2/4/8 (parche de 4 palabras en +0x10C…+0x130). */
u32 fn_80042C40(void* c, void* pad, u32 raw) {
    u32 r = 0;
    u8* pp = (u8*)pad;

    if (((gu32*)((u8*)c + 0x154))->v & 0x40) {
        if (raw & 0x80000) r |= 2;
        if (raw & 0x40000) r |= 1;
        if (raw & 0x10000) r |= 8;
        if (raw & 0x20000) r |= 4;
        if (raw & 0x800000) r |= 0x40000;
        if (raw & 0x400000) r |= 0x80000;
        if (raw & 0x100000) r |= 0x20000;
        if (raw & 0x200000) r |= 0x10000;
        if (raw & 2) r |= 0x400000;
        if (raw & 1) r |= 0x800000;
        if (raw & 8) r |= 0x200000;
        if (raw & 4) r |= 0x100000;
    } else {
        if (raw & 0x80000) r |= 1;
        if (raw & 0x40000) r |= 2;
        if (raw & 0x10000) r |= 4;
        if (raw & 0x20000) r |= 8;
        if (raw & 0x800000) r |= 0x80000;
        if (raw & 0x400000) r |= 0x40000;
        if (raw & 0x100000) r |= 0x10000;
        if (raw & 0x200000) r |= 0x20000;
        if (SCON4()) {
            if (raw & 2) r |= 1;
            if (raw & 1) r |= 2;
            if (raw & 8) r |= 4;
            if (raw & 4) r |= 8;
        } else {
            if (raw & 2) r |= 0x800000;
            if (raw & 1) r |= 0x400000;
            if (raw & 8) r |= 0x100000;
            if (raw & 4) r |= 0x200000;
        }
    }
    if (raw & 0x200) r |= ((gu16*)(pp + 0x0))->v;
    if (raw & 0x100) r |= ((gu16*)(pp + 0x2))->v;
    if (raw & 0x400) r |= ((gu16*)(pp + 0x4))->v;
    if (raw & 0x800) r |= ((gu16*)(pp + 0x6))->v;
    if (raw & 0x40) r |= ((gu16*)(pp + 0x8))->v;
    if (raw & 0x20) r |= ((gu16*)(pp + 0xA))->v;
    if (raw & 0x10) r |= ((gu16*)(pp + 0xC))->v;
    return r;
}
#endif
