/* RKO (26/09/26 20:34) — T5.8: game/m_main.c (0x8000C978-0x8000CBF4, G4NJDA). `main`: inicializa todo y ejecuta el
 * bucle de escenas (GameState.scene) hasta SCENE_EXIT. C++ en el DOL (main no se manglea).
 * SCON4 toca 4 sitios: el hook C2 «Unlock Everything v2» sustituye el `li r3,0` de menu_values_init(0) y las 3
 * llamadas a h4m_play de la intro pasan a `nop` (sin vídeos). */
#include "game/game.h"
#include "game/slib.h"
#include "scon4/cave.h"

#if !defined(__MWERKS__)
#define main guest_main /* en el port `main` es el del host (tools/gen_guest.py: nombres reservados → guest_) */
#endif

void main(void) {
    int scene;

    CheckHotReset();
    OS_VI_DVD_Init();
    Pad_Init();
    init_heap(0xE4B000);
    HSD_GX_Init();
    seed_random(OSGetTick());
    SomethingDisplay();
    MATH_Init();
    fn_80014D2C();
    fn_8000F714(0);
    fn_8000EAA4(0, 0);
    FPACK_Init(0x1C);
    fn_80010A1C(200);
    fn_80010E9C(0x30);
    SOUND_Init(1, 100, 100, 0);
    SEQ_InitWork00(200);
    fn_8006C538();
    fn_800680E0(lbl_80228F28, 8);
    GAME_InitSave(lbl_802231E8);
    fn_8000B0EC((void*)&lbl_802233A8);
    InitUnused(0);
    fn_8003FFE0(0x18, 0x16, 0x1E);
    fn_800CE7BC(0x13);
    lbl_802233A8.unk0 = 0;
    lbl_802233A8.unk24 = 0;
    lbl_802233A8.unk26 = 0;
    lbl_802233A8.unkC = 1;
    lbl_802233A8.unkE = 1;
    fn_8000CF20(0);
    if (SCON4()) {
        scon4_c2_unlock_everything_v2_1();
    }
    menu_values_init(0);
    fn_8002B9E0();
    menu_values_init(1);
    lbl_8022342C.scene = SCENE_BOOT;
    fn_8009B4C8();
    fn_800D686C();
    fn_80034768();
    lbl_8022342C.unk5C = 0;
    while ((scene = lbl_8022342C.scene) != SCENE_EXIT) {
        switch (scene) {
        case SCENE_BOOT:
            fn_80099F94(0);
            lbl_802261D8.flags |= 0x200;
            if (!SCON4()) {
                h4m_play(0, 1, 0);
            }
            fn_800116D0();
            if (!SCON4()) {
                h4m_play(3, 1, 0);
            }
            fn_800116D0();
            if (!SCON4()) {
                h4m_play(1, 0, 0);
            }
            lbl_8022342C.scene = SCENE_MENU;
            break;
        case SCENE_TITLE0:
            lbl_8022342C.scene = SCENE_MENU;
            break;
        case SCENE_MENU:
            GAME_Main(0);
            break;
        case SCENE_MAIN2:
            GAME_Main(2);
            break;
        case SCENE_MAIN1:
            GAME_Main(1);
            break;
        case SCENE_MISSION:
            lbl_8022342C.scene = SCENE_BATTLE2;
            lbl_802261D8.unk10 = 12;
            GAME_Mission(0);
            break;
        case SCENE_BATTLE:
        case SCENE_BATTLE2:
            GAME_Battle(-1);
            if (lbl_8022342C.flagsC74 & 0x20) {
                fn_800D6830(0x12, 1);
                lbl_8022342C.scene = SCENE_MENU;
            }
            break;
        case 9:
        case 10:
            break;
        }
    }
    terminate();
    exit(0);
}
