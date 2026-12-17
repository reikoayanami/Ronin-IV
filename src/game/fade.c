/* RKO (27/09/26 11:40) — T5.19: game/fade.c, TU PARCIAL (0x80099BA4-0x8009A044, G4NJDA; nombre propio). Fundidos de
 * pantalla de los scripts: una tarea (fade_background_task, sin portar: dibuja con GX) con su estado de 0x38 B en
 * lbl_802771B0, y los setters que usa el grupo de opcodes 0x3D. Modos por bit de `flags`: 0x02/0x40 (con ventana
 * en 0x10-0x14, 0x24), 0x04/0x08/0x10/0x20 (fundidos con duración 0x1C y colores 0x28/0x2C). C++ en el DOL (las
 * funciones tienen nombre C en el mapa). */
#include "game/game.h"
#include "game/tsk.h"
#include "game/fade.h"


EXTERN_C_BEGIN
extern GPTR(Fade) lbl_802771B0;
extern char lbl_802018D8[];     /* "cmn/0003.txg" */
int fade_background_task(void* data, unsigned int msg);
void* fn_800710B0(char* name, int flags);
void load_texture(void* data, u16 id);
void* fn_80085B2C(int x); /* T5.46: devuelve un puntero (code_800854d0.c) */

#define FD() GVP(Fade, lbl_802771B0)

/* fundido con ventana (bit 0x40), solo si no hay otro en curso */
void fn_80099BA4(s32 a, s32 b, s32 c, s32 d, s32 e) {
    int i;

    if (FD() == NULL) {
        return;
    }
    for (i = 0; i < 7; i++) {
        if (((s32)FD()->flags >> i) & 1) {
            return;
        }
    }
    FD()->unk18 = 0;
    FD()->unk1C = a;
    FD()->unk20 = 0;
    FD()->unk24 = b;
    FD()->unk10 = c;
    FD()->unk14 = d;
    FD()->unk30 = e;
    FD()->unk4 = 0;
    FD()->flags |= 0x40;
}

#define FADE_SET(bit, a, b, c, d)                      \
    if (FD() == NULL) {                                \
        return;                                        \
    }                                                  \
    FD()->unk18 = 0;                                   \
    FD()->unk1C = a;                                   \
    FD()->unk8 = b;                                    \
    FD()->unk4 = c;                                    \
    FD()->unk28 = d;                                   \
    FD()->unk2C = d;                                   \
    FD()->flags |= bit;                                \
    FD()->flags &= ~((0x04 | 0x08 | 0x10 | 0x20 | 0x40) & ~(bit))

void fn_80099C78(s32 a, u32 b, s32 c, s32 d) {
    FADE_SET(0x20, a, b, c, d);
}

void fn_80099CDC(s32 a, u32 b, s32 c, s32 d) {
    FADE_SET(0x10, a, b, c, d);
}

void fn_80099D40(s32 x) {
    FD()->unk30 = x;
}

void fn_80099D4C(s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk20 = 0;
    FD()->unk24 = a;
    FD()->unk10 = b;
    FD()->unk14 = c;
    FD()->unkC = d;
    FD()->unk30 = e;
    FD()->flags |= 0x02;
    FD()->flags &= ~0x40;
}

void fn_80099DAC(s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk20 = 0;
    FD()->unk24 = a;
    FD()->unk10 = b;
    FD()->unk14 = c;
    FD()->unkC = d;
    FD()->unk30 = e;
    FD()->flags |= 0x02;
    FD()->flags &= ~0x40;
    fn_80085B2C(0x12);
}

void fn_80099E2C(s32 a, u32 b, s32 c, s32 d) {
    FADE_SET(0x08, a, b, c, d);
}

void fn_80099E90(s32 a, u32 b, s32 c, s32 d) {
    FADE_SET(0x04, a, b, c, d);
}

s32 fn_80099EF0(void) {
    if (FD() == NULL) {
        return 0;
    }
    return FD()->unk4;
}

u32 fn_80099F0C(void) {
    if (FD() == NULL) {
        return 0;
    }
    return FD()->flags;
}

void fn_80099F28(s32 x) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk2C = x;
}

void fn_80099F3C(s32 x) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk28 = x;
}

void fn_80099F50(u32 x) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk8 &= ~x;
}

void fn_80099F6C(u32 x) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk8 = x;
}

void fn_80099F80(s32 x) {
    if (FD() == NULL) {
        return;
    }
    FD()->unk4 = x;
}

void fn_80099F94(int x) {
    if (FD() == NULL) {
        return;
    }
    FD()->flags = x;
}

/* recarga la textura del fundido (id 13) */
void fn_80099FA8(int x) {
    if (FD() != NULL) {
        load_texture(fn_800710B0(lbl_802018D8, 0x10800), 13);
    }
}

/* alta de la tarea de fundido (prioridad 20) y precarga de su textura */
void fn_80099FEC(int x) {
    Fade* f = (Fade*)TskSetPrevMalloc(20, GFNP(fade_background_task), sizeof(Fade));

    DP_SET(GV(lbl_802771B0), f);
    f->flags = 0;
    FD()->unk34 = 0;
    fn_800710B0(lbl_802018D8, 0x10800);
}
EXTERN_C_END
