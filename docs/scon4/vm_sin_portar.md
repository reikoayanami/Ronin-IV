<!-- RKO (30/09/26 16:27) — T5.44 (antes T5.43) -->
# Grupos y comandos de la VM SEQ sin C del port

Funciones de la tabla de la VM (`lbl_802103A0`) que en el port siguen siendo stubs UNIMPL (ningún C del port), con su
dirección y tamaño en G4NJDA. Se portan por orden de frontera (`tools/frontier.sh`): el script se para en el primero
que ejecuta. Total: 17 funciones, 0x9D1C B (en T5.43: 43, 0xF774 B). Generada con `nm` de `libscon4_game.a`
contra la lista anterior.

| Función | Dirección | Tamaño |
|---|---|---|
| `SEQ_CmdRGB__FP6_SEQ_TP6SREG_TPUi` | 0x800A188C | 0x8 |
| `SEQ_CmdFM__FP6_SEQ_TP6SREG_TPUi` | 0x800A1894 | 0x3C8 |
| `SEQ_CmdFV__FP6_SEQ_TP6SREG_TPUi` | 0x800A1C5C | 0xAF0 |
| `SEQ_CmdIV__FP6_SEQ_TP6SREG_TPUi` | 0x800A274C | 0x340 |
| `SEQ_CmdIL__FP6_SEQ_TP6SREG_TPUi` | 0x800A3888 | 0x64C |
| `seq_opcode_group_2B` | 0x800B1590 | 0x1C0 |
| `seq_opcode_group_29` | 0x800B214C | 0x34C |
| `seq_opcode_group_33` | 0x800B25D0 | 0xA50 |
| `seq_opcode_group_32` | 0x800B3020 | 0x560 |
| `seq_opcode_group_31` | 0x800B3580 | 0x764 |
| `seq_opcode_group_25` | 0x800B3CE4 | 0x1E0 |
| `seq_opcode_group_5C` | 0x800BE9EC | 0x11C4 |
| `seq_opcode_group_5B` | 0x800BFBB0 | 0x6D8 |
| `seq_opcode_group_26` | 0x800C0288 | 0x404C |
| `seq_opcode_group_44` | 0x800C4688 | 0x944 |
| `seq_opcode_group_43` | 0x800C4FCC | 0x158 |
| `seq_opcode_group_3F` | 0x800C5EDC | 0x34C |

Portados en T5.44: `SEQ_CmdPRT`, grupos 0x17, 0x18, 0x1A, 0x1B, 0x1C, 0x1E, 0x1F, 0x22, 0x23, 0x28, 0x2C-0x30,
0x41, 0x47-0x4D, 0x50 y 0x56 (enteros), más el resto del 0x40 y del 0x46. Grupos con C parcial (subopcodes que faltan
avisan con `SEQ_CASE_UNIMPL`): los cuenta la frontera en «Subopcodes de la VM sin portar».
