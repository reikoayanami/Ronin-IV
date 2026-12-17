/* RKO (26/09/26 22:05) — T5.16: game/seq_scene.c, TU PARCIAL (0x800D6670-0x800D6A94, G4NJDA; nombre propio). Arranque
 * de las escenas de menú: cada seq_init_* carga su script SEQ (seq_init → cargador TCGSEQ) y monta la tarea de la
 * escena (fn_800D6670); seq_init_choice elige por tabla (0 título, 1 selección de personaje, 2 versus, 3 entrada).
 * SCON4 engancha fn_800D686C+0x10 («Battle Mode is the Default Menu Option»). C++ en el DOL. */
#include "game/game.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "scon4/cave.h"

#include "game/tcgseq.h"   /* seq_init (T5.19: devuelve la tarea) */

EXTERN_C_BEGIN
extern gs16 lbl_80243160[0x38];  /* estado de menú (s16) */
extern gs32 lbl_80242D18[10];
extern gu32 lbl_802110A0[4];     /* seq_init_m_title_, _char_sel_, _m_vs_, _entry_ (direcciones BE) */
extern char lbl_80202190[];      /* "game/entry00" */
extern char lbl_802021A0[];      /* "game/m_vs" */
extern char lbl_802021AC[];      /* "maki/charsel4" */
extern char lbl_802021BC[];      /* "maki/char_sel.s" */
extern char lbl_802021CC[];      /* "maki/m_title" */
void fn_800D65F8(int i, int x);
void fn_800D5F74(void);
void fn_800575A0(int x);
void get_all_unlocks(void);
void* memset(void* dst, int c, GSIZE n);

void fn_800D6670(int layout, int x) {
    void* p;
    u32* w;

    p = F_LoadMalloc(lbl_80222BA8, 0x170);
    DP_SET(lbl_802261D8.sceneWork, p);
    memset(p, 0, 0x170);
    switch (layout) {
    case 0:
        fn_800D65F8(0, x);
        fn_800D65F8(1, x);
        break;
    case 1:
        fn_800D65F8(0, x);
        fn_800D65F8(1, x);
        fn_800D65F8(2, x);
        fn_800D65F8(3, x);
        break;
    case 2:
        fn_800D65F8(0, x);
        fn_800D65F8(1, x);
        fn_800D65F8(2, x);
        fn_800D65F8(3, x);
        fn_800D65F8(4, x);
        fn_800D65F8(5, x);
        break;
    case 16:
        fn_800D65F8(0, x);
        fn_800D65F8(1, x);
        fn_800D65F8(2, x);
        fn_800D65F8(3, x);
        fn_800D65F8(4, x);
        fn_800D65F8(5, x);
        break;
    }
    w = (u32*)TskSetPrevMalloc(5, GFNP(fn_800D5F74), 0x68C);
    if (w != NULL) {
        memset(w, 0, 0x68C);
        ((gu32*)w)[0].v = 0;
        ((gs32*)w)[1].v = -1;
        ((gu32*)w)[0x684 / 4].v = 0;
        ((gu32*)w)[0x688 / 4].v = 0;
    }
}

s16 fn_800D681C(int i) {
    return lbl_80243160[i].v;
}

void fn_800D6830(int i, int v) {
    lbl_80243160[i].v = v;
}

s32 fn_800D6844(int i) {
    return lbl_80242D18[i].v;
}

void fn_800D6858(int i, s32 v) {
    lbl_80242D18[i].v = v;
}

void fn_800D686C(void) {
    lbl_80243160[7].v = 0;
    if (SCON4()) {
        scon4_c2_battle_mode_is_the_default_menu_option_1(); /* sustituye a la línea siguiente */
    } else {
        lbl_80243160[0].v = 0;
    }
    lbl_80243160[1].v = 0;
    lbl_80243160[2].v = 0;
    lbl_80243160[3].v = 0;
    lbl_80243160[4].v = 0;
    lbl_80243160[5].v = 0;
    lbl_80243160[6].v = 0;
    lbl_80243160[8].v = 0;
    lbl_80243160[7].v = 0;
    lbl_80243160[10].v = 0;
    lbl_80243160[11].v = 0;
    lbl_80243160[12].v = 0;
    lbl_80243160[13].v = 0;
    lbl_80243160[14].v = 0;
    lbl_80243160[15].v = 0;
    lbl_80243160[16].v = 0;
    lbl_80243160[17].v = 0;
    lbl_80243160[18].v = 0;
    lbl_80243160[19].v = 0;
    lbl_80243160[20].v = 0;
    lbl_80243160[21].v = 0;
    lbl_80243160[30].v = 0;
    lbl_80243160[31].v = 0;
    lbl_80243160[32].v = 0;
    lbl_80243160[33].v = 0;
}

void seq_init_entry_(void) {
    seq_init(lbl_80202190, 3, 0);
}

void seq_init_m_vs_(void) {
    int mode;

    lbl_802261D8.flags |= 1;
    mode = lbl_802261D8.battleMode;
    if (mode == 5 || mode == 0x13 || (u32)(mode - 0xC) <= 1 || mode == 0x14) {
        ((gs32*)&lbl_80224B58[0x1610])->v++;
    }
    seq_init(lbl_802021A0, 3, 0);
}

void seq_init_char_sel_(void) {
    fn_800575A0(-1);
    if (lbl_802261D8.battleMode == 0x14) {
        seq_init(lbl_802021AC, 3, 0);
        fn_800D6670(1, 0);
        return;
    }
    seq_init(lbl_802021BC, 3, 0);
    fn_800D6670(2, 0);
}

void seq_init_m_title_(void) {
    lbl_802261D8.flags3C &= ~0x20000000;
    seq_init(lbl_802021CC, 3, 0);
    fn_800D6670(0, 0);
    get_all_unlocks();
}

void seq_init_choice(int i) {
    GFNCALL(void (*)(void), lbl_802110A0[i].v)();
}
EXTERN_C_END
