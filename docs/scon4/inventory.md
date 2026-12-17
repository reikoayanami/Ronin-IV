<!-- RKO (26/09/26 07:40) — generado por tools/scon4_diff.py; no editar a mano -->
# Inventario de cambios de SCON4 2.1.0 en main.dol

`main.dol` G4NJDA (`0eb4cc3b…`) → SG4JDA (`40bb9529…`): **7902 bytes distintos**, **7902 clasificados** en 247 rangos. Detalle: `inventory.csv`.

| Clase | Rangos | Bytes |
|---|---|---|
| dato | 170 | 6338 |
| cueva | 2 | 1357 |
| hook-C2 | 25 | 105 |
| codigo-no-doc | 32 | 70 |
| escritura-04 | 18 | 32 |

## Código no documentado en codes.json (32 rangos)

| Dirección | Función vanilla | Vanilla → SCON4 |
|---|---|---|
| 0x800057F0 | `fn_800057F0+0x0` | `9421fff0` → `f421fff0` |
| 0x8000AD80 | `get_stg_unlocked+0xC` | `7c031838` → `38600001` |
| 0x8000ADC4 | `get_chr_unlocked_2+0xC` | `7c031838` → `38600001` |
| 0x8000ADD8 | `get_chr_unlocked_1+0xC` | `7c031838` → `38600001` |
| 0x8000B2FC | `GAME_InitSave+0x114` | `b09f0192` → `b07f0192` |
| 0x8000CB14 | `main+0x19C` | `480bf541` → `60000000` |
| 0x8000CB28 | `main+0x1B0` | `480bf52d` → `60000000` |
| 0x8000CB3C | `main+0x1C4` | `480bf519` → `60000000` |
| 0x80014868 | `SLIB_MainPause__Fi+0x40` | `b0650000` → `60000000` |
| 0x80037BF8 | `fn_8003779C+0x45C` | `38000708` → `38000e10` |
| 0x80037C04 | `fn_8003779C+0x468` | `38000e10` → `38001518` |
| 0x80037C10 | `fn_8003779C+0x474` | `38001518` → `38001c20` |
| 0x80037C34 | `fn_8003779C+0x498` | `38002a30` → `38003f48` |
| 0x8003E808 | `damage_handler+0x210` | `3880003c` → `3880000f` |
| 0x8003E884 | `damage_handler+0x28C` | `38800023` → `38800000` |
| 0x8003E8DC | `damage_handler+0x2E4` | `3803ffd6` → `3803ffe0` |
| 0x8003E9AC | `damage_handler+0x3B4` | `2c000004` → `2c000002` |
| 0x8003E9E8 | `damage_handler+0x3F0` | `38030001` → `38030000` |
| 0x8003E9F4 | `damage_handler+0x3FC` | `2c000014` → `2c00005a` |
| 0x80042D4C | `fn_80042C40+0x10C` | `64630080` → `60630001` |
| 0x80042D58 | `fn_80042C40+0x118` | `64630040` → `60630002` |
| 0x80042D64 | `fn_80042C40+0x124` | `64630010` → `60630004` |
| 0x80042D70 | `fn_80042C40+0x130` | `64630020` → `60630008` |
| 0x80044D28 | `training_mode_menu_handler+0x1A8` | `38600000` → `3860ffff` |
| 0x80045380 | `training_mode_set_defaults+0x38` | `b0030040` → `b0a30040` |
| 0x8004712C | `mission_menu_handler+0xF8` | `38600000` → `3860ffff` |
| 0x800477FC | `battle_menu_handler+0xF8` | `38600000` → `3860ffff` |
| 0x80055354 | `chr_update+0x220` | `38800007` → `38800000` |
| 0x80090334 | `fn_80090320+0x14` | `38600080` → `386000a0` |
| 0x800CC054 | `h4m_play+0x0` | `9421ffe0` → `4e800020` |
| 0x800D0538 | `sound_play_c+0x0` | `9421ffe0` → `4e800020` |
| 0x8016FC0C | `DVDPrepareStreamAsync+0x34` | `41820020` → `48000021` |
