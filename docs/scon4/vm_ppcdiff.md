<!-- RKO: generado por tools/ppcdiff_all.py -->
# Validación diferencial de la VM (tools/ppcdiff.py)

77 funciones con C del port; 5 sin C (stubs UNIMPL). «Sin portar» = subopcodes que existen en el asm y el C aún resuelve con `SEQ_CASE_UNIMPL`.

| Función | Casos | Iguales | Distintos | Cobertura | Sin portar | Nota |
|---|---|---|---|---|---|---|
| `seq_opcode_group_3E` | 360 | 50 | **0** | 211/212 (99 %) | — |  |
| `seq_opcode_group_3A` | 480 | 82 | **0** | 559/593 (94 %) | — | 1 casos C > 4 GB |
| `seq_opcode_group_3C` | 4000 | 1854 | **0** | 418/448 (93 %) | — |  |
| `seq_opcode_group_3B` | 1400 | 846 | **0** | 145/153 (94 %) | — |  |
| `seq_opcode_group_39` | 4000 | 125 | **0** | 1873/1933 (96 %) | — | 2 casos C > 4 GB |
| `seq_opcode_group_38` | 4000 | 37 | **0** | 1002/1012 (99 %) | — | 1 casos C > 4 GB |
| `seq_opcode_group_37` | 4000 | 142 | **0** | 761/880 (86 %) | — |  |
| `seq_opcode_group_36` | 640 | 426 | **0** | 421/421 (100 %) | — |  |
| `SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi` | 480 | 293 | **0** | 242/242 (100 %) | — |  |
| `SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi` | 1160 | 687 | **0** | 700/700 (100 %) | — |  |
| `SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi` | 480 | 210 | **0** | 208/208 (100 %) | — |  |
| `SEQ_CmdP__FP6_SEQ_TP6SREG_TPUi` | 1600 | 1287 | **0** | 525/525 (100 %) | — | 1 casos C > 4 GB |
| `SEQ_CmdF__FP6_SEQ_TP6SREG_TPUi` | 800 | 617 | **0** | 370/370 (100 %) | — |  |
| `SEQ_CmdIS__FP6_SEQ_TP6SREG_TPUi` | 960 | 847 | **0** | 380/380 (100 %) | — |  |
| `SEQ_CmdIC__FP6_SEQ_TP6SREG_TPUi` | 960 | 847 | **0** | 415/415 (100 %) | — |  |
| `SEQ_CmdI__FP6_SEQ_TP6SREG_TPUi` | 1040 | 919 | **0** | 412/412 (100 %) | — |  |
| `SEQ_CmdREG__FP6_SEQ_TP6SREG_TPUi` | 1360 | 1341 | **0** | 81/82 (98 %) | — |  |
| `SEQ_CmdTSK__FP6_SEQ_TP6SREG_TPUi` | 680 | 522 | **0** | 232/232 (100 %) | — |  |
| `SEQ_CmdSEQ2__FP6_SEQ_TP6SREG_TPUi` | 3320 | 2957 | **0** | 612/628 (97 %) | — |  |
| `SEQ_CmdSEQ1__FP6_SEQ_TP6SREG_TPUi` | 400 | 360 | **0** | 111/112 (99 %) | — |  |
| `seq_opcode_group_1C` | 1360 | 65 | **0** | 62/63 (98 %) | — |  |
| `seq_opcode_group_1B` | 1360 | 99 | **0** | 76/77 (98 %) | — |  |
| `seq_opcode_group_1A` | 2040 | 674 | **0** | 433/433 (100 %) | — |  |
| `SEQ_CmdPRT__FP6_SEQ_TP6SREG_TPUi` | 480 | 129 | **0** | 304/334 (91 %) | — |  |
| `seq_opcode_group_18` | 1360 | 63 | **0** | 57/58 (98 %) | — |  |
| `seq_opcode_group_17` | 1360 | 80 | **0** | 48/50 (96 %) | — |  |
| `seq_opcode_group_16` | 880 | 797 | **0** | 239/239 (100 %) | — |  |
| `SEQ_CmdPAUSE__FP6_SEQ_TP6SREG_TPUi` | 1360 | 1327 | **0** | 74/75 (98 %) | — |  |
| `seq_opcode_group_14` | 1040 | 312 | **0** | 888/938 (94 %) | — |  |
| `seq_opcode_group_13` | 1000 | 369 | **0** | 487/565 (86 %) | — |  |
| `seq_opcode_group_12` | 1560 | 737 | **0** | 680/738 (92 %) | — |  |
| `SEQ_CmdOBJ__FP6_SEQ_TP6SREG_TPUi` | 360 | 287 | **0** | 139/139 (100 %) | — |  |
| `seq_opcode_group_10` | 2480 | 475 | **0** | 490/490 (100 %) | — |  |
| `SEQ_CmdFILE__FP6_SEQ_TP6SREG_TPUi` | 1360 | 1095 | **0** | 354/354 (100 %) | — |  |
| `SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi` | 480 | 245 | **0** | 172/172 (100 %) | — |  |
| `seq_opcode_group_56` | 1360 | 47 | **0** | 46/47 (97 %) | — |  |
| `seq_opcode_group_55` | 4000 | 111 | **0** | 405/652 (62 %) | — |  |
| `seq_opcode_group_61` | 4000 | 258 | **0** | 3677/4837 (76 %) | 04 05 09 0E 11 14 1F 20 21 22 23 24 25 26 27 28 2B 2C 2E 32 33 34 3C 3D 46 48 49 4A 4B 4C 4E 50 54 55 56 57 5C 5D 63 66 6A 6E 6F 70 80 81 83 84 86 89 8E 8F 90 92 93 94 95 96 97 98 9A 9B 9E A0 A1 CC CD CE F0 |  |
| `seq_opcode_group_28` | 4000 | 1605 | **0** | 330/407 (81 %) | — |  |
| `seq_opcode_group_27` | 4000 | 482 | **1** | 766/773 (99 %) | — | FALLO SOLO EN EL C: Segmentation fault (dirección 0xC1800000) |
| `seq_opcode_group_2B` | 1360 | 133 | **0** | 111/112 (99 %) | — |  |
| `seq_opcode_group_2A` | 1320 | 672 | **0** | 614/639 (96 %) | — |  |
| `seq_opcode_group_30` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `seq_opcode_group_2F` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `seq_opcode_group_2E` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `seq_opcode_group_2D` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `seq_opcode_group_2C` | 1360 | 0 | **0** | 2/2 (100 %) | — |  |
| `seq_opcode_group_34` | 1360 | 156 | **0** | 68/68 (100 %) | — |  |
| `seq_opcode_group_31` | 1280 | 1120 | **0** | 473/473 (100 %) | — |  |
| `seq_opcode_group_24` | 1360 | 391 | **0** | 1525/3990 (38 %) | — |  |
| `seq_opcode_group_23` | 840 | 441 | **0** | 299/357 (83 %) | — |  |
| `seq_opcode_group_22` | 1720 | 767 | **0** | 1029/1099 (93 %) | — |  |
| `seq_opcode_group_21` | 1360 | 676 | **0** | 777/849 (91 %) | — |  |
| `seq_opcode_group_20` | 2720 | 1333 | **0** | 988/1127 (87 %) | — |  |
| `seq_opcode_group_1F` | 520 | 427 | **0** | 176/176 (100 %) | — |  |
| `seq_opcode_group_1E` | 480 | 284 | **0** | 106/106 (100 %) | — |  |
| `seq_opcode_group_1D` | 1000 | 961 | **0** | 170/170 (100 %) | — |  |
| `seq_opcode_group_5C` | 3640 | 57 | **0** | 392/1137 (34 %) | — |  |
| `seq_opcode_group_5B` | 4000 | 282 | **0** | 368/438 (84 %) | — |  |
| `seq_opcode_group_26` | 4000 | 810 | **0** | 2931/4115 (71 %) | — |  |
| `seq_opcode_group_44` | 400 | 194 | **0** | 128/593 (21 %) | — |  |
| `seq_opcode_group_43` | 1360 | 223 | **0** | 85/86 (98 %) | — |  |
| `seq_opcode_group_42` | 400 | 269 | **0** | 126/126 (100 %) | — |  |
| `seq_opcode_group_41` | 640 | 370 | **0** | 293/296 (98 %) | — |  |
| `seq_opcode_group_40` | 1520 | 1030 | **0** | 452/456 (99 %) | — |  |
| `seq_opcode_group_3F` | 440 | 160 | **0** | 211/211 (100 %) | — |  |
| `seq_opcode_group_3D` | 1360 | 1113 | **0** | 195/195 (100 %) | — |  |
| `seq_opcode_group_50` | 600 | 499 | **0** | 140/142 (98 %) | — |  |
| `seq_opcode_group_4D` | 1360 | 95 | **0** | 100/101 (99 %) | — |  |
| `seq_opcode_group_4C` | 1920 | 1082 | **0** | 707/713 (99 %) | — |  |
| `seq_opcode_group_4B` | 800 | 356 | **0** | 267/526 (50 %) | — |  |
| `seq_opcode_group_4A` | 1360 | 123 | **0** | 48/49 (97 %) | — |  |
| `seq_opcode_group_49` | 560 | 355 | **0** | 181/250 (72 %) | — |  |
| `seq_opcode_group_48` | 1400 | 1360 | **0** | 191/191 (100 %) | — |  |
| `seq_opcode_group_47` | 1360 | 1246 | **0** | 263/297 (88 %) | — |  |
| `seq_opcode_group_46` | 480 | 345 | **0** | 320/322 (99 %) | — |  |

Resumen: 77 validadas, 1 con diferencias.

Sin C del port: `SEQ_CmdIL__FP6_SEQ_TP6SREG_TPUi`, `seq_opcode_group_29`, `seq_opcode_group_33`, `seq_opcode_group_32`, `seq_opcode_group_25`

