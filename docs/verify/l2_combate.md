<!-- RKO (12/11/26 22:42) — T7.22: el L2 de combate (el mismo combate en el port y en Dolphin, frame a frame) -->
# L2 de combate: el port frente a Dolphin, frame a frame (T7.22)

ADR 006 punto 20 y fila T7.22; docs/f7/verificacion.md §4.1 y D7. Hecho por dos agentes (A: la lectura en el T-DOL; B: los guiones y el
comparador) y un revisor, sin el usuario. Commit 97cbc05.

## 1. Qué compara
El mismo combate en el port y en Dolphin, con el mismo mando (guion anclado) y la misma semilla (0x00C0FFEE), y **por frame relativo al
ancla «libres»** (el primer frame en que los dos luchadores son libres, `mem=0x80243A20,1`) **todas las columnas de `SCON4_FRAMEDATA`**
de cada luchador: acción y frame de la acción, posición, vida, guardia, chakra, hitstun, blockstun, temporizadores de la caja de golpe,
entrada interpretada, y las cajas de golpe y esferas de recepción con sus coordenadas.

## 2. Piezas
| Pieza | Qué hace |
|---|---|
| `tools/hookpatch.py` `FUNC@fd[=cajas,esferas]` | en el T-DOL, al entrar en `HSD_PadRenewMasterStatus` (el punto de `SCON4_FRAMEDATA`, detrás del `@pad_replay` anclado), recorre `GameCfg.chr[0..11]` con la misma validación de punteros que `visor_data.c` (nada fuera de MEM1) y la geometría en precisión simple en el orden del C; lo saca por la UART (OSReport), formato **FD1 v1** (en `tools/tdol/fd.hooks`). Varios ganchos sobre la misma función se encadenan (`@pad_replay` primero). Con un gancho por función, los T-DOL de siempre salen iguales byte a byte (34/34 casos) |
| `tools/tdol/fd.hooks`, `fd_geo.hooks` | sin y con cajas y esferas. Coste en Dolphin: +5,3 % y +12,2 %; **anclas, LOCK por frame y mapa XFB, iguales que sin el gancho** |
| `tools/tdol/fd_tdol.py` | log de Dolphin → el **mismo TSV que `SCON4_FRAMEDATA`** (formateo de framedata.c en Python) con las columnas `ancla` y `rel`; `--port` añade ancla/rel al TSV del port |
| `tools/pad/l2/l2_pad.py` y los 12 guiones `l2_{golpe,bloqueo}_{g4,sg4}_{ino,sas,kak}.pad` | guion anclado desde una plantilla `tools/pad/fd_*.pad` y un personaje (menú con márgenes para Dolphin, escenario parado, ancla «libres»; L medido como la primera fila libre + 1) |
| `tools/verify/l2_combate.sh` | port (sin ventana, `SCON4_FRAMEDATA`) y Dolphin (`tdol_anclado.sh --seed 0x00C0FFEE --hooks tools/tdol/fd_geo.hooks --video OGL`) con el mismo guion; `--resembrar` / `--resembrar-frame` (el azar de Dolphin en el port), `--original P.pad`, `--dol DIR` (reutiliza un Dolphin). ~3 min por combate |
| `tools/verify/l2_combate.py` | `comparar` (alinea por ancla, `--desfase D|auto`, campos `l2`/`todos`/lista; IGUAL/DISTINTO con primer frame, hueco y campo, resumen por campo, tramos), `tablas` (dos tablas de framedata.py), `libres` |
| `tools/verify/l2_azar_gdb.py` | por gdb, escribe en el port el azar de Dolphin (HSD_Rand 0x80276EF8 y get_random 0x80277030) en el ancla o en cada frame (las líneas LOCK del T-DOL); solo en el proceso del port que lanza |
| ctest `tdol_fd`, `l2_combate_py`, `l2_pad` | las pruebas de las herramientas (`test_fd.py` ejecuta el stub en un intérprete PowerPC contra el framedata.c real) |

## 3. Resultados (12 combates, desde rel −1)
| guion | filas | port↔Dolphin | azar en el ancla | azar por frame (todas las columnas) | tablas de frame data |
|---|---|---|---|---|---|
| golpe_g4_ino | 44 700 | rel 7237 h11 ent | rel 7237 h11 ent | IGUAL | 16/16 |
| bloqueo_g4_ino | 44 700 | rel 8856 h0 ent | IGUAL | IGUAL | 17/17 |
| golpe_g4_sas | 46 536 | rel 9184 h0 ent | rel 8350 h0 ent | IGUAL | 19/19 |
| bloqueo_g4_sas | 46 536 | rel 7543 h11 ent | rel 7543 h11 ent | IGUAL | 18/18 |
| golpe_g4_kak | 46 128 | rel 5898 h11 ent | rel 5986 h11 ent | IGUAL | 19/19 |
| bloqueo_g4_kak | 46 128 | rel 8128 h0 ent | rel 8128 h0 ent | IGUAL | 16/16 |
| golpe_sg4_ino | 44 826 | rel 7433 h11 ent | IGUAL | IGUAL | 18/18 |
| bloqueo_sg4_ino | 44 826 | rel 9947 h0 ent | IGUAL | IGUAL | 18/18 |
| golpe_sg4_sas | 46 866 | rel 5129 h0 x | IGUAL | IGUAL | 19/19 |
| bloqueo_sg4_sas | 46 866 | IGUAL | IGUAL | IGUAL | 16/16 |
| golpe_sg4_kak | 46 254 | rel 8323 h11 ent | IGUAL | IGUAL | 19/19 |
| bloqueo_sg4_kak | 46 254 | rel 8323 h0 ent | IGUAL | IGUAL | 17/17 |

- **Con el azar de Dolphin por frame: 12/12 IGUALES en todas las columnas (550 620 filas) y 12/12 tablas iguales.** Con el azar solo en el
  ancla: 7/12 (la prueba fuerte: misma lógica y mismo número de llamadas al azar en todo el combate).
- El revisor repitió 3 combates por su cuenta (sin `--dol`): lo mismo, frame a frame y campo a campo. Dolphin es determinista (anclas y
  TSV idénticos entre ejecuciones). Desfase dentro de la escena: 0. Dos ejecuciones del port: IGUAL.

## 4. Las diferencias, con su causa (ninguna es del port)
1. **El azar de las cargas.** Las cargas consumen HSD_Rand y get_random y duran distinto en Dolphin: sin resembrar en el ancla, los
   combates se separan en el primer get_random de un script (Ino G4: rel 7943, dentro de la técnica final 403).
2. **Lo que arranca durante la carga.** Un hilo de la VM SEQ arranca mientras se cargan los luchadores y duerme 230 frames; como la carga
   dura más en Dolphin, arranca 64 frames antes respecto al ancla (rel −119 frente a −55). Su generador de partículas (1, 3, 1) sale en
   rel 109 en Dolphin y en rel 173 en el port y consume 50 HSD_Randf (traza gdb: HSD_Rand igual hasta rel 108, distinto en rel 109). La
   cámara de los agarres (acción 401) elige su ángulo con HSD_Rand; el ángulo decide la orientación del luchador (`fn_80042554`) y con ella
   el espejo del mando: de ahí el bit 0x100 de `ent` («mira a la izquierda») distinto, ya muy tarde (rel 5986-8350). Con el HSD_Rand de
   Dolphin metido en rel 7237, la cámara del port sale 0x589, igual que en Dolphin.
3. **El escenario de SCON4.** Los `fd_*_sg4.pad` eligen el escenario con la ruleta girando y caen en el 0x17 (GameCfg+0x226C); parado con
   el stick, el 0x13. Los guiones l2 reproducen el 0x17 (el de la frame data publicada). En G4NJDA los dos caen en el 0x18.

## 5. La frame data publicada
Las tablas del manual (subpágina de frame data; build/t579/rev/barrido, confirmadas en T5.80) salen **byte a byte** del port de HEAD con
el guion original y la semilla natural (12/12). Frente a Dolphin, todas las diferencias son del azar: con otra semilla el retroceso del
primer golpe ya cambia 0,01-0,2 en x hacia rel 1000, y eso decide después si un golpe conecta, se bloquea o falla (cambian n_aire,
n_golpe, n_bloqueo, algunas ventajas en 1 frame, las X y sus técnicas finales, y los agarres). **Ninguna fila cambia el arranque, los
activos o el total de un movimiento hecho en las mismas condiciones.** En el manual queda dicho que la tabla depende de la semilla en
esas columnas.

## 6. Lo que queda
- **Resembrar HSD_Rand y get_random en las anclas, en los dos lados y sin gdb** (gancho del T-DOL y opción del port): quitaría la causa 1;
  la 2 (lo que arranca en la carga) seguiría.
- El stub `@fd=cajas,esferas` no guarda FPSCR (FPRF y bits pegajosos): no afecta a anclas, LOCK ni XFB; blindarlo con `mffs`/`mtfsf` si
  algún día importa.
- Más personajes y movimientos (proyectiles y agarres: T7.23).
- Disco: cada ejecución de Dolphin copia la ISO por reflink (~1,5 GB aparentes): limpiar build/t722 al cerrar.
