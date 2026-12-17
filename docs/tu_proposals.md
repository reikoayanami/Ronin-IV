<!-- RKO (26/09/26 08:40) — generado por tools/tu_heuristics.py; no editar a mano -->
# Fronteras de TU candidatas (heurística de constantes .sdata2)

CodeWarrior deduplica las constantes literales dentro de una TU pero no entre TUs: si una función usa un valor que la TU actual ya tenía **en otra dirección**, empieza una TU nueva (`--strong`).

Validación contra las TU del mapa: **precisión 75%**, **exhaustividad 57%** (52/69 correctas; 52/91 fronteras detectables). Parte de los "falsos positivos" están en `game/seq.c`, que probablemente son varias TU (ver abajo).

**No se aplican a `splits.txt`**: cada frontera se confirma al decompilar la zona (F5). La frontera real está en algún punto del intervalo (última función con constantes de la TU anterior, primera de la nueva].

## Dentro de objetos auto (119)

| Objeto | Después de | Antes de (inclusive) |
|---|---|---|
| auto_01_80011208_text | `fn_80011CBC` 0x80011CBC | `fn_80011EEC` 0x80011EEC |
| auto_01_80011208_text | `MATH_sph2cart` 0x80012498 | `MATH_yaw_pitch_roll` 0x80012528 |
| auto_01_800132A4_text | `print_gt_if_terminal` 0x80013648 | `handle_controller_inputs` 0x80013B98 |
| auto_01_80014894_text | `fn_800199C4` 0x800199C4 | `fn_80019A5C` 0x80019A5C |
| auto_01_80014894_text | `transform_chr_model` 0x8001AE10 | `fn_8001D540` 0x8001D540 |
| auto_01_80014894_text | `fn_8002C868` 0x8002C868 | `fn_800367B4` 0x800367B4 |
| auto_01_80014894_text | `fn_800367B4` 0x800367B4 | `game_display_touch_update` 0x80037D28 |
| auto_01_8003F8F8_text | `fn_800407D8` 0x800407D8 | `fn_800409D8` 0x800409D8 |
| auto_01_8003F8F8_text | `menu_select_strings_task` 0x80047C34 | `menu_mission_display` 0x800486BC |
| auto_01_8003F8F8_text | `fn_800517CC` 0x800517CC | `fn_80051D94` 0x80051D94 |
| auto_01_800561A0_text | `fn_80059988` 0x80059988 | `apply_projectile_flags` 0x8005D6FC |
| auto_01_800561A0_text | `fn_8005F1E0` 0x8005F1E0 | `fn_8005FE04` 0x8005FE04 |
| auto_01_800561A0_text | `fn_80060A80` 0x80060A80 | `fn_80060B8C` 0x80060B8C |
| auto_01_800561A0_text | `fn_80062928` 0x80062928 | `fn_800629E4` 0x800629E4 |
| auto_01_800561A0_text | `get_distance_between_players` 0x80063D18 | `fn_80063E0C` 0x80063E0C |
| auto_01_800561A0_text | `fn_8006428C` 0x8006428C | `correct_forward_movement_towards_opponent` 0x800656E8 |
| auto_01_800561A0_text | `fn_80066C60` 0x80066C60 | `fn_80067098` 0x80067098 |
| auto_01_800561A0_text | `fn_80067FBC` 0x80067FBC | `fn_800681F4` 0x800681F4 |
| auto_01_800561A0_text | `fn_8006B114` 0x8006B114 | `fn_8006B7A0` 0x8006B7A0 |
| auto_01_800561A0_text | `fn_8006B7A0` 0x8006B7A0 | `fn_8006B86C` 0x8006B86C |
| auto_01_800561A0_text | `fn_8006B86C` 0x8006B86C | `fn_8006B900` 0x8006B900 |
| auto_01_800561A0_text | `fn_8006B900` 0x8006B900 | `fn_8006B980` 0x8006B980 |
| auto_01_800561A0_text | `print_mot_flags` 0x8006C60C | `fn_8006C698` 0x8006C698 |
| auto_01_800561A0_text | `fn_8007082C` 0x8007082C | `fn_80070A18` 0x80070A18 |
| auto_01_800561A0_text | `fn_80070C14` 0x80070C14 | `fn_8007112C` 0x8007112C |
| auto_01_800561A0_text | `fn_80077014` 0x80077014 | `fn_8007A8B8` 0x8007A8B8 |
| auto_01_80086478_text | `fn_80086478` 0x80086478 | `fn_80087428` 0x80087428 |
| auto_01_80086478_text | `fn_800883BC` 0x800883BC | `fn_80088510` 0x80088510 |
| auto_01_80099350_text | `fade_background_task` 0x8009965C | `fn_8009A660` 0x8009A660 |
| auto_01_80099350_text | `fn_8009B048` 0x8009B048 | `fn_8009BB8C` 0x8009BB8C |
| auto_01_80099350_text | `fn_8009F5F0` 0x8009F5F0 | `fn_8009F9E0` 0x8009F9E0 |
| auto_01_80099350_text | `fn_8009F9E0` 0x8009F9E0 | `fn_800A0198` 0x800A0198 |
| auto_01_80099350_text | `fn_800A05C8` 0x800A05C8 | `fn_800A07F4` 0x800A07F4 |
| auto_01_800CDB50_text | `get_song` 0x800CEE80 | `fn_800CF48C` 0x800CF48C |
| auto_01_800CDB50_text | `fn_800CF48C` 0x800CF48C | `fn_800D0010` 0x800D0010 |
| auto_01_800CDB50_text | `fn_800D0794` 0x800D0794 | `fn_800D0AD0` 0x800D0AD0 |
| auto_01_800CDB50_text | `fn_800D0AD0` 0x800D0AD0 | `fn_800D117C` 0x800D117C |
| auto_01_800CDB50_text | `fn_800D3714` 0x800D3714 | `fn_800D3B60` 0x800D3B60 |
| auto_01_800CDB50_text | `fn_800D4DDC` 0x800D4DDC | `fn_800D5A50` 0x800D5A50 |
| auto_01_800CDB50_text | `fn_800D64E4` 0x800D64E4 | `fn_800D6A94` 0x800D6A94 |
| auto_01_800CDB50_text | `fn_800D7380` 0x800D7380 | `fn_800D8F54` 0x800D8F54 |
| auto_01_800CDB50_text | `fn_800D9F68` 0x800D9F68 | `fn_800DA1B4` 0x800DA1B4 |
| auto_01_800CDB50_text | `fn_800DA5E8` 0x800DA5E8 | `fn_800DDA34` 0x800DDA34 |
| auto_01_800CDB50_text | `fn_800E156C` 0x800E156C | `fn_800E15E8` 0x800E15E8 |
| auto_01_800CDB50_text | `fn_800E21BC` 0x800E21BC | `fn_800E3440` 0x800E3440 |
| auto_01_800CDB50_text | `fn_800E417C` 0x800E417C | `fn_800E43A8` 0x800E43A8 |
| auto_01_800CDB50_text | `fn_800E4D50` 0x800E4D50 | `fn_800E570C` 0x800E570C |
| auto_01_800E5BC0_text | `fn_800E90CC` 0x800E90CC | `fn_800E9594` 0x800E9594 |
| auto_01_800F7A88_text | `fn_800F9C50` 0x800F9C50 | `fn_800F9F9C` 0x800F9F9C |
| auto_01_800F7A88_text | `fn_800FC160` 0x800FC160 | `fn_800FC924` 0x800FC924 |
| auto_01_800F7A88_text | `fn_800FD1C0` 0x800FD1C0 | `fn_800FDB5C` 0x800FDB5C |
| auto_01_800F7A88_text | `fn_800FE1E8` 0x800FE1E8 | `fn_800FEB00` 0x800FEB00 |
| auto_01_800F7A88_text | `fn_800FF178` 0x800FF178 | `fn_800FFAB8` 0x800FFAB8 |
| auto_01_800F7A88_text | `fn_8010098C` 0x8010098C | `fn_80100C28` 0x80100C28 |
| auto_01_800F7A88_text | `fn_8010197C` 0x8010197C | `fn_80101EC8` 0x80101EC8 |
| auto_01_800F7A88_text | `fn_80103590` 0x80103590 | `fn_8010387C` 0x8010387C |
| auto_01_800F7A88_text | `fn_801048C4` 0x801048C4 | `fn_80104EFC` 0x80104EFC |
| auto_01_800F7A88_text | `fn_80105AA0` 0x80105AA0 | `fn_80105B9C` 0x80105B9C |
| auto_01_800F7A88_text | `fn_801067C4` 0x801067C4 | `fn_8010687C` 0x8010687C |
| auto_01_800F7A88_text | `fn_801095D8` 0x801095D8 | `fn_80109DA8` 0x80109DA8 |
| auto_01_800F7A88_text | `fn_8010CA24` 0x8010CA24 | `fn_8010CD14` 0x8010CD14 |
| auto_01_800F7A88_text | `fn_8010CD14` 0x8010CD14 | `fn_8010DB34` 0x8010DB34 |
| auto_01_800F7A88_text | `fn_8010F804` 0x8010F804 | `fn_8010F8B8` 0x8010F8B8 |
| auto_01_800F7A88_text | `fn_8011048C` 0x8011048C | `fn_80110654` 0x80110654 |
| auto_01_800F7A88_text | `show_atk_hit_gfx` 0x801145AC | `fn_80114B74` 0x80114B74 |
| auto_01_800F7A88_text | `fn_80114C60` 0x80114C60 | `fn_80114F4C` 0x80114F4C |
| auto_01_800F7A88_text | `fn_80115898` 0x80115898 | `fn_80115AE4` 0x80115AE4 |
| auto_01_800F7A88_text | `fn_80115AE4` 0x80115AE4 | `fn_80115DFC` 0x80115DFC |
| auto_01_800F7A88_text | `fn_8011B47C` 0x8011B47C | `fn_8011B6DC` 0x8011B6DC |
| auto_01_800F7A88_text | `fn_8011B6DC` 0x8011B6DC | `fn_8011B930` 0x8011B930 |
| auto_01_800F7A88_text | `fn_8011BB64` 0x8011BB64 | `fn_8011BE70` 0x8011BE70 |
| auto_01_800F7A88_text | `fn_8011BFC0` 0x8011BFC0 | `fn_8011C348` 0x8011C348 |
| auto_01_800F7A88_text | `fn_8011C348` 0x8011C348 | `fn_8011C874` 0x8011C874 |
| auto_01_800F7A88_text | `fn_8011D66C` 0x8011D66C | `fn_8011D8C0` 0x8011D8C0 |
| auto_01_800F7A88_text | `fn_8011E214` 0x8011E214 | `fn_8011E2E4` 0x8011E2E4 |
| auto_01_800F7A88_text | `fn_8011E920` 0x8011E920 | `fn_8011EBDC` 0x8011EBDC |
| auto_01_800F7A88_text | `fn_80121C84` 0x80121C84 | `fn_80122784` 0x80122784 |
| auto_01_800F7A88_text | `fn_801228BC` 0x801228BC | `fn_801232EC` 0x801232EC |
| auto_01_800F7A88_text | `fn_80123730` 0x80123730 | `fn_80123A50` 0x80123A50 |
| auto_01_800F7A88_text | `fn_801244A8` 0x801244A8 | `fn_801246FC` 0x801246FC |
| auto_01_800F7A88_text | `show_chakra_point_atk_hit_gfx` 0x80124A70 | `fn_80124F04` 0x80124F04 |
| auto_01_800F7A88_text | `fn_80128794` 0x80128794 | `fn_801290D0` 0x801290D0 |
| auto_01_800F7A88_text | `fn_801290D0` 0x801290D0 | `fn_80129424` 0x80129424 |
| auto_01_800F7A88_text | `fn_8012969C` 0x8012969C | `fn_801298D4` 0x801298D4 |
| auto_01_800F7A88_text | `fn_8012D214` 0x8012D214 | `fn_8012D320` 0x8012D320 |
| auto_01_800F7A88_text | `fn_80132208` 0x80132208 | `fn_80132300` 0x80132300 |
| auto_01_800F7A88_text | `fn_80132790` 0x80132790 | `fn_801328D4` 0x801328D4 |
| auto_01_800F7A88_text | `fn_80132B74` 0x80132B74 | `fn_80132D00` 0x80132D00 |
| auto_01_800F7A88_text | `fn_80133914` 0x80133914 | `fn_80133AFC` 0x80133AFC |
| auto_01_800F7A88_text | `fn_80133AFC` 0x80133AFC | `fn_80133F34` 0x80133F34 |
| auto_01_800F7A88_text | `fn_801353B0` 0x801353B0 | `fn_801356E8` 0x801356E8 |
| auto_01_800F7A88_text | `fn_80137E34` 0x80137E34 | `fn_8013815C` 0x8013815C |
| auto_01_800F7A88_text | `fn_8013894C` 0x8013894C | `fn_801391A0` 0x801391A0 |
| auto_01_800F7A88_text | `fn_801399D8` 0x801399D8 | `fn_80139E3C` 0x80139E3C |
| auto_01_800F7A88_text | `fn_80139E3C` 0x80139E3C | `fn_8013A50C` 0x8013A50C |
| auto_01_800F7A88_text | `fn_8013A50C` 0x8013A50C | `fn_8013ABE4` 0x8013ABE4 |
| auto_01_800F7A88_text | `fn_8013BC0C` 0x8013BC0C | `fn_8013C0A4` 0x8013C0A4 |
| auto_01_800F7A88_text | `fn_8013D078` 0x8013D078 | `fn_8013E444` 0x8013E444 |
| auto_01_800F7A88_text | `fn_8013FA28` 0x8013FA28 | `fn_8013FE48` 0x8013FE48 |
| auto_01_800F7A88_text | `fn_80140B50` 0x80140B50 | `fn_8014122C` 0x8014122C |
| auto_01_800F7A88_text | `fn_801421C8` 0x801421C8 | `fn_8014283C` 0x8014283C |
| auto_01_800F7A88_text | `fn_801430E8` 0x801430E8 | `fn_801440E8` 0x801440E8 |
| auto_01_800F7A88_text | `fn_80144E14` 0x80144E14 | `fn_80145AE8` 0x80145AE8 |
| auto_01_800F7A88_text | `fn_80147F94` 0x80147F94 | `fn_8014849C` 0x8014849C |
| auto_01_800F7A88_text | `fn_80149B60` 0x80149B60 | `fn_80149CC0` 0x80149CC0 |
| auto_01_800F7A88_text | `fn_8014AAB0` 0x8014AAB0 | `fn_8014AC2C` 0x8014AC2C |
| auto_01_800F7A88_text | `fn_8014C994` 0x8014C994 | `fn_8014CB78` 0x8014CB78 |
| auto_01_800F7A88_text | `fn_8014E818` 0x8014E818 | `fn_8014E9E8` 0x8014E9E8 |
| auto_01_800F7A88_text | `fn_8014FCA0` 0x8014FCA0 | `fn_8014FDF0` 0x8014FDF0 |
| auto_01_800F7A88_text | `fn_80150DEC` 0x80150DEC | `fn_80150FA0` 0x80150FA0 |
| auto_01_800F7A88_text | `fn_80151A70` 0x80151A70 | `fn_80151C50` 0x80151C50 |
| auto_01_800F7A88_text | `fn_8015376C` 0x8015376C | `fn_80153844` 0x80153844 |
| auto_01_800F7A88_text | `fn_80154B18` 0x80154B18 | `fn_80154CD0` 0x80154CD0 |
| auto_01_800F7A88_text | `fn_801571C4` 0x801571C4 | `fn_80157554` 0x80157554 |
| auto_01_800F7A88_text | `fn_80157B84` 0x80157B84 | `fn_80158348` 0x80158348 |
| auto_01_800F7A88_text | `fn_8015F048` 0x8015F048 | `fn_8015F3A4` 0x8015F3A4 |
| auto_01_800F7A88_text | `fn_80160BA8` 0x80160BA8 | `fn_80160F2C` 0x80160F2C |
| auto_01_800F7A88_text | `fn_80161AF8` 0x80161AF8 | `fn_80161E70` 0x80161E70 |
| auto_01_800F7A88_text | `fn_801623B8` 0x801623B8 | `fn_8016292C` 0x8016292C |

## Dentro de TU con nombre del mapa (17) — posibles TU agrupadas de más

| TU | Después de | Antes de |
|---|---|---|
| game/battle.c | `calculate_air_fall_2` | `fn_8003E1B8` |
| game/seq_cmdcmn.c | `SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi` | `SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi` |
| game/seq.c | `SEQ_CmdPRT__FP6_SEQ_TP6SREG_TPUi` | `seq_opcode_group_14` |
| game/seq.c | `seq_opcode_group_55` | `seq_opcode_group_61` |
| game/seq.c | `seq_opcode_group_61` | `seq_opcode_group_28` |
| game/seq.c | `seq_opcode_group_27` | `seq_opcode_group_29` |
| game/seq.c | `seq_opcode_group_29` | `seq_opcode_group_24` |
| game/seq.c | `seq_opcode_group_20` | `fn_800BBA48` |
| game/seq.c | `fn_800C4474` | `seq_opcode_group_41` |
| game/seq.c | `seq_opcode_group_41` | `seq_opcode_group_4D` |
| dolphin/gx/GXTexture.c | `GXInitTexObj` | `GXInitTexObjLOD` |
| sysdolphin/baselib/controller.c | `HSD_PadADConvert` | `HSD_PadRenewMasterStatus` |
| sysdolphin/baselib/spline.c | `splGetHelmite` | `splGetSplinePoint` |
| game/code_801d5ed8.c | `fn_801D6948` | `fn_801D6D54` |
| game/code_801d5ed8.c | `fn_801D6D54` | `fn_801D7214` |
| musyx/synth_adsr.c | `adsrConvertTimeCents` | `adsrStartRelease` |
| musyx/reverb.c | `ReverbHIModify` | `DoCrossTalk` |
