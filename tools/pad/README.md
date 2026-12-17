<!-- RKO (15/10/26 20:48) — T5.66 -->
# Mando inyectado en el port (T5.66)

## En el port
- `SCON4_PAD_REPLAY=tabla.tsv`: una fila por frame lógico con el formato de `tools/tdol/padlog.py` (`FRAME w0 … w12` en
  hexadecimal = `PADStatus[4]` + la palabra que devuelve `PADRead`). Se inyecta donde el `@pad_replay` del T-DOL: al entrar
  en `HSD_PadRenewMasterStatus` (gancho `gos_pad_replay_hook`, `port/src/os/pad.c`), si la cola no está vacía, la entrada
  que se va a consumir pasa a ser la fila del frame (contador `0x80223460`). El juego calcula trigger/release/repeat.
- `SCON4_PAD_LOG=fichero`: una línea por frame (`frame cola fila escena botones hash`; hash rotl5-xor de .data..bss). Desde
  T5.72, una 7.ª columna con el hash del montón (ver «Desde T5.72», abajo).
- Con cualquiera de las dos, stderr lleva `PAD-ESCENA` en cada cambio de escena, modo de combate, personajes
  (`GameCfg.chr[0..5]+0x1C`) o estado de menú (`0x80243160`).
- Sin ninguna, el port no cambia (45/45 tests y la ejecución larga idénticos a HEAD). Dos ejecuciones con la misma
  tabla dan el mismo hash en todos los frames.

## Herramientas
| fichero | qué hace |
|---|---|
| `padgen.py GUION.pad` | tabla desde un guion: `@F`/`+N`, botones y stick (`A,SX+`, `P2:A`), `repeat K … end`, `ports N`, `tail N` |
| `padtab.py show/shift/cut` | ver los segmentos de una tabla, moverla N frames o quitar filas (alinear partidas de Dolphin) |
| `play_alineada.sh` | `build/tdol/G4NJDA/play.tsv` sin las filas 1-1100 (vídeos) y adelantada 889 frames (START del título en el 300) |
| `run.sh ESCENARIO SALIDA [FRAMES]` | ejecución larga con mando (BIN, EXTRA) |
| `hibrido.patch` | **solo árboles privados**: modo híbrido de exploración (`SCON4_HYBRID=1`): stubs y subopcodes sin portar se ejecutan con el intérprete de ppcdiff sobre la RAM del port; el SDK, la tarjeta y el vídeo siguen en stub. Informe `SCON4_HYBRID_REPORT`, textos del menú `SCON4_HYBRID_TEXT` (Shift-JIS en hex). No valida nada |

## Escenarios (ritmo del port)
- `vscom.pad`: título → 1人でプレイ → VS COM → P1 = 25 contra la CPU (8) → combate con entrada variada (escena 6 en el 1676).
- `entreno.pad`: título → 練習 → 技や連弾 → P1 = 9 contra el muñeco (8) → combate (escena 6 en el 1680).
- `play_alineada.sh`: la partida real: historia (tutorial de スリーマンセル) y entrenamiento de スリーマンセル (8,8,1,1,7,7).

Menú principal (stick abajo desde la opción inicial): 0 三人一組, 1 ルール/記録, 2 練習, 3 ナルトの世界, 4 １人から４人,
5 １人でプレイ. Los submenús van con el stick en horizontal. El título acepta START desde el frame ~100.

## Estado (T5.66)
- **Port real (HEAD):** con cualquier entrada, el START del título lleva a `SEQ-UNIMPL seq_opcode_group_61 subopcode F5`
  y el hilo del menú se queda ahí; no hay más stubs nuevos.
- **Híbrido:** los tres escenarios llegan a combate. Lista de lo que alcanzan: `build/t566/pad/stubs_nuevos.tsv`.
- Pendiente: ~~en la selección, el segundo cursor (rival o P2) no se mueve (el rival se queda en 8)~~ (resuelto en T5.71 s2:
  era el guion, ver abajo); en `vscom`, el 2.º combate da `assert` en `HSD_TObjSetup` (tobj.c:1605,
  `imagedesc->image_ptr`) en el frame 24495 (solo híbrido).

<!-- RKO (16/10/26 21:03) — T5.68: stick corregido, guiones nuevos y frame data -->
## Desde T5.68
- **Stick corregido** (handle_stick_movement en pad0.c y fn_80042554 en chr_phys.c): la navegación cambió. Menú principal:
  abajo 1 = １人でプレイ, arriba 2 = 練習; en los submenús, izquierda 1 = VS COM o 技や連弾; la selección es un anillo
  vertical de 20 personajes (8 1 7 3 11 4 25 13 10 24 9 27 16 12 18 14 26 23 32 33). vscom.pad y entreno.pad están rehechos.
- **Guiones nuevos:** chr_vs_*.pad y chr_ent_*.pad (más personajes y escenarios), sg4_*.pad (ISO de SCON4: pasar la ISO a mano,
  run.sh usa G4NJDA), fd_aire/fd_golpe/fd_bloqueo.pad (frame data de Ino) y entreno_opciones.pad (rehecho en T5.69 con
  la navegación buena; ver su cabecera).
- **Frame data:** `tools/framedata/run_fd.sh GUION.pad SALIDA` vuelca con SCON4_FRAMEDATA y saca la tabla con framedata.py
  (ver tools/framedata/README.md). La tabla se publica en la subpágina «Frame data» del manual. Desde T5.69,
  `tools/framedata/fd_pj.py PLANTILLA PJ` adapta un fd_*.pad a cualquier personaje del anillo y `fd_todos.sh SALIDA` hace
  las tres pasadas de los 20 (unos 8 min).
- **Selección de SCON4 (T5.70):** anillo vertical de 39 casillas (fd_pj.py `ANILLOS["sg4"]`); la casilla un paso por encima de
  Naruto hace caer el port al empezar el combate (chr = 28077 en seq_init). En el entrenamiento de SCON4, START abre la pausa
  de depuración (start_menu_debug), no las opciones: fd_bloqueo.pad no sirve con su ISO.
- **Modo híbrido con la ISO de SCON4:** después de `hibrido.patch`, aplicar `hibrido_scon4.diff` (T5.68, scon4): la cueva EXI2 de
  SG4JDA (0x80196824-0x801972DC) se interpreta en lugar de tratarse como stub del SDK. ~~Pendiente: quitar del hash las regiones
  de TLUT de __GXData (0x80245B88-0x80245CC8), que dependen del tamaño de los marcos del host.~~ Hecho en T5.71 s2 (abajo).

<!-- RKO (21/10/26 20:04) — T5.71 s2 (entrada): hash sin los huecos del host, el segundo cursor y la entrada validada -->
## Desde T5.71 s2
- **Hash de SCON4_PAD_LOG** (port/src/os/pad.c, `padr_skip`): .data..bss salvo dos huecos que dependen del tamaño de los
  marcos del host y no del juego: las regiones de TLUT de __GXData (0x80245B88-0x80245CC8: GXLoadTlut copia ahí el objeto
  TLUT, una local del llamador) y `lbl_80241FC8+0x8` (DTKTrack de la música: fileName, la dirección del búfer local con la ruta
  del .trk; dtk.c no la vuelve a leer). En la comparación en contexto de vscom con la entrada interpretada, esa palabra era la
  única distinta del frame 202 al 12 000. Los hashes de antes de T5.71 s2 no se pueden comparar con los nuevos. El trozo de
  pad.c de `hibrido_scon4.diff` (que quitaba todo __GXData) ya no aplica (patch lo rechaza) ni hace falta: basta con sus dos
  trozos de hyb.c (sg4_vscom y sg4_4p en contexto: 0 frames distintos).
- **El segundo cursor sí se mueve** (port real y modo híbrido, con la entrada en C y con su asm interpretado): en VS COM, P1
  mueve el del rival en cuanto confirma el suyo (aunque pulse antes de que salga en pantalla); en 1人から4人 (menú principal
  abajo 2, primera opción: modo 12, equipos de tres: casillas 0/2/4 de P1 y 1/3/5 de P2) se mueve el de P2. **El guion tiene
  que conectar el mando:** `ports 2` (padgen.py conecta solo el 1 por defecto). Sin él, P2 va con err = -1, HSD pone su estado
  a cero y su cursor se queda en 8, el síntoma de T5.66. El del rival (lo mueve P1) se mueve también con el árbol de T5.66
  en híbrido y con el handle_stick_movement de antes de T5.68: no hay fallo de entrada detrás.
- **Entrada validada con ppcdiff** (pad0.c, controller3.c, chr_phys.c; mundos en build/t571/entrada/w/): fn_80041028 (al
  aterrizar ponía también 0x100 en +0x12C), fn_80042960 (con el bit 0x10 de +0x0 no salía), fn_80041FC0/FF8 (fctiwz),
  fn_80042030 (umbral en doble), HSD_PadRenewMasterStatus (el `%` de la cola, PPC_MODW) y floats de C plano a ppcfp.h.
  El atan2 del host coincide con el de MSL tras el frsp en los 65 280 pares de enteros del stick (x ≠ 0).

<!-- RKO (21/10/26 23:04) — T5.72 (herramientas): hash del montón en SCON4_PAD_LOG, volcados y atan2 de MSL en el stick -->
## Desde T5.72
### Formato de SCON4_PAD_LOG
Una línea por frame lógico consumido, separada por espacios (las líneas con `#` son comentarios):

| col. | campo | notas |
|---|---|---|
| 1 | frame | contador de `handle_controller_inputs` (0x80223460) |
| 2 | cola | `qcount` de HSD_PadLibData (0 = cola vacía: la fila no se inyecta) |
| 3 | fila | `R` = fila de SCON4_PAD_REPLAY inyectada, `-` = no |
| 4 | escena | GameState+0x44 |
| 5 | botones | palabra 0 de la entrada de la cola (hex) |
| 6 | hash .data..bss | rotl5-xor de 0x80205C40-0x8027C578 sin los dos huecos del host de T5.71 s2 (hex) |
| 7 | hash del montón | rotl5-xor de 0x8027C578-0x81800000 en 8 carriles (hex), o `-` si ese frame no se calcula |
| 8 | hash de la FIFO | <!-- RKO (07/11/26 10:59) — T7.19 --> solo con `SCON4_PAD_FIFO=1`: FNV-1a de 64 bits (16 cifras hex) de **todos** los bytes que el juego ha escrito en la FIFO de GX desde la fila anterior (la primera fila: desde el arranque), big-endian tal cual |

**El montón** (columna 7) es la arena de OSAlloc con los montones de HSD: ChrP, GameModel, cámara, efectos, modelos y texturas
cargados; lo que la columna 6 no ve. Se salta lo que depende del host: las pilas de las corrutinas y el estado del port
(0x81800000-0x82000000) quedan fuera del rango, y una palabra del montón que **apunta** a esa ventana (la dirección de una
local guardada en una estructura) entra como 0x81800000. Mismo rotl5-xor que la columna 6, pero la palabra i va al carril
i % 8 y los 8 carriles se combinan al final: no se compara con los hashes de los árboles privados de T5.71 s2.

**Coste:** ~2,5 ms por cálculo (22 MB). `SCON4_PAD_HEAP=N` lo calcula en los frames múltiplos de N; **sin la variable, N = 60**
(`-` en los demás); `0` lo quita. Con `SCON4_PAD_HEAP=1` (cada frame), vscom a 36 000 frames pasa de 47 a 133 s: es lo que
hay que usar en la **comparación en contexto** de cambios en personajes, modelos, cámara o efectos (el primer frame distinto
sale exacto). Con N > 1, los dos lados tienen que usar el mismo N.

<!-- RKO (07/11/26 10:59) — T7.19 -->
**La FIFO** (columna 8, T7.19) es lo que el juego manda a la «GPU» en ese frame lógico: como en `m_frame.c` el render va antes
del sondeo del mando, la fila N lleva el render de la lógica del frame N−1. Lleva direcciones físicas, así que sale igual en Linux,
Windows y la Vita, y no depende de la ventana ni del backend (nada del backend vuelve al juego). No depende del límite de frame de
la FIFO (`SCON4_GXFIFO_LIMITE`): se acumula como un flujo (un diagnóstico de gxfifo suma lo que queda de cada frame justo antes de
que se vacíe el búfer); con el límite `pad`, la columna 8 de la fila i es el hash de la línea i de `SCON4_GXFIFO_LOG` («# inicio»
para la primera), comprobado en 2996 de 2996 filas, y pad y copia dan la misma columna. **Necesita `SCON4_GXFIFO=bufer`**
(`--ventana` ya lo pone); sin él, o con un valor que no sea `0` o `1`, sale con 2 y un mensaje. Solo lee el búfer del host: nada
escribe en la RAM de consola. **Coste:** un FNV-1a byte a byte de la FIFO, **unos 0,19 ms por frame (+4,5 %)** en sg4_modo_1p_kumite
(12 000 frames: 50,7 s sin ella, 53,0 s con ella); despreciable frente al hash del montón. Sin la variable (o con `0`), el registro
sale **byte a byte** como antes (7 columnas y la misma cabecera; los 75 escenarios de T5.80 lo comprueban); con ella, la cabecera
acaba en «fifo(FNV-1a 64 de los bytes de la FIFO de GX desde la fila anterior)».

**Volcados:** `SCON4_PAD_DUMP=F1,F2,…` (con SCON4_PAD_LOG) escribe en esos frames `SCON4_PAD_LOG.<F>.ram`: la RAM de
0x80205C40 al fin de MEM1, tal cual (big-endian, 22,5 MB cada uno; dirección = 0x80205C40 + desplazamiento). Para ver qué
palabras cambian el hash entre dos ejecuciones: `cmp -l A.ram B.ram | awk '{printf "%08X\n", 0x80205C40 + $1 - 1}' | uniq`.

**Comprobado** (build/t572/herramientas): dos ejecuciones de vscom (36 000 frames) dan el mismo hash del montón en todos los
frames y lo cambian en cada uno; la columna 6 sale igual que con el binario de HEAD; comparación en contexto (modo híbrido,
con el C de pad0.c/controller3.c frente a su asm interpretado, `SCON4_PAD_HEAP=1`): vscom, entreno (12 000 frames) y sg4_vscom
con la ISO de SCON4: 0 frames distintos en las dos columnas; un cambio provocado en el ChrP del jugador (`+0x2E4 ^= 1` o
`+0x9F0 ^= 0x10000` en el frame 3000 de entreno) sale en la columna 7 desde ese frame y nunca en la 6.
`hibrido.patch` y `hibrido_scon4.diff` aplican sin cambios.

### atan2 del stick
`handle_stick_movement` (pad0.c) y `adc_stick` (controller3.c) llaman ya a `msl_atan2` (`port/src/os/msl_math.c`): el atan2 de
MSL del DOL escrito desde su asm (e_atan2.s y s_atan.s, con los fmadd/fmsub/fnmsub de MWCC por PPC_FMADD/PPC_FMSUB), en lugar
del de la libm del host. Sale bit a bit igual que el asm de MSL (intérprete de ppcdiff) en los 65 536 pares de enteros del
stick (en doble, no solo tras el frsp: el de glibc difiere en 11 213 dobles), en 10 M pares y 10 M argumentos de atan al azar
y con FPSCR.NI a 1 y a 0; ppcdiff de `__ieee754_atan2` y `atan` con 0 DISTINTOS; con el de MSL, la ejecución sale igual:
los 20 guiones, la partida real (p889) y sin mando, a 36 000 frames, dan la columna 6 idéntica frame a frame a la de HEAD y los
mismos stubs (build/t572/herramientas/larga/comparacion.txt).


<!-- RKO (22/10/26 20:41) — T7.3 (entrada): módulo de entrada, mando en vivo por SDL3 y grabación -->
## Desde T7.3: fuentes, mando en vivo y grabación
La tabla (`SCON4_PAD_REPLAY`) ya no vive en `port/src/os/pad.c` sino en el **módulo de entrada** (`port/src/input/`): el
gancho de `HSD_PadRenewMasterStatus` le pide la fila de cada frame lógico a una de tres fuentes y `pad.c` la escribe en la
cola de HSD como antes. Con la tabla o sin nada, el port no cambia (vscom, sg4_vscom y sin mando: `SCON4_PAD_LOG` y el
informe de UNIMPL idénticos a HEAD, con SDL y sin SDL; build/t73/entrada/pruebas). Uso para el usuario y formato de
`mandos.ini`: **docs/f7/mando-uso.md**.

| variable / opción de `scon4-core` | qué hace |
|---|---|
| `SCON4_PAD_REPLAY=tabla.tsv` | fuente «guion», como desde T5.66 (mismos mensajes y errores) |
| `SCON4_PAD_LIVE=1` · `--mando` | fuente «vivo»: los mandos del PC por SDL3 con `mandos.ini`. Con `SCON4_PAD_REPLAY`, «guion y después vivo»: la tabla hasta su último frame y después el mando |
| `SCON4_PAD_RECORD=salida.tsv` · `--grabar salida.tsv` | escribe cada fila inyectada (de la tabla o en vivo) con el formato de padgen.py: se reproduce con `SCON4_PAD_REPLAY` |
| `SCON4_MANDOS=mandos.ini` · `--mandos mandos.ini` | el fichero de mandos (por defecto `~/.config/scon4/mandos.ini`; si no existe, perfiles de serie) |
| `SCON4_MANDO_RITMO=0` | sin el limitador a 59,94 Hz de la fuente viva (con `--ventana` el ritmo es de la ventana) |
| `SCON4_MANDO_VIRTUAL=tabla.tsv` | **pruebas**: mandos virtuales de SDL (VID:PID 5343:0001-0004) reproducen la tabla por SDL y la fuente «vivo» los lee como si fueran de verdad; implica la fuente viva y no abre los mandos reales |

- `SCON4_PAD_LOG`, columna 3: `R` = fila de la tabla, `V` = fila en vivo, `-` = ninguna.
- **La fila viva** lleva los cuatro puertos: el 1 siempre conectado, los de `[jugador.N]` y los que han entrado con START,
  conectados; los demás, sin mando (`err = -1`); la palabra 12 con un bit por puerto conectado, como padgen.py y Dolphin.
  Por eso «vivo» sin ningún mando no es igual que «nada» (PADRead devuelve 0 en esa palabra).
- **L y R digitales** salen con el gatillo analógico a 255 (como Dolphin); padgen.py los deja a 0. Una tabla de padgen.py
  movida por el mando virtual se graba igual salvo esa palabra (vscom: 748 filas de 11 996, todas solo en los gatillos).
- **Comprobado** (`build/t73/entrada/pruebas/comparar.py`): vscom en vivo con el mando virtual, 12 000 frames con el hash del
  montón en todos, y su grabación reproducida: 0 frames distintos en las columnas 6 y 7; lo mismo con «guion y después
  vivo» (la tabla hasta el frame 1900); la tabla de vscom reproducida y grabada sale igual que la tabla. ctest:
  `entrada_vivo` hace lo mismo en 3600 frames.

<!-- RKO (29/10/26 10:50) — T5.76: los modos de juego (40 guiones nuevos), el mapa de menús y la palanca C -->
## Desde T5.76: todos los modos de juego
**40 guiones nuevos** (`modo_*.pad` con la ISO de G4NJDA, `sg4_modo_*.pad` con la de SCON4), uno o más por submodo, con cabecera que dice
qué recorre y qué se midió; los 40 deterministas (columnas 6 y 7 de SCON4_PAD_LOG iguales en dos ejecuciones). Resultados e inventario:
**docs/f5_cierre.md**. Los de la historia usan la palanca C: **padgen.py acepta `CX±`, `CY±`, `CX=`/`CY=`** (sin ellos, las tablas salen
byte a byte iguales que antes: comprobado con los 67 .pad).

**Menú principal** (anillo de 6, igual en las dos versiones sin desbloqueos; stick abajo desde la opción inicial):
0 スリーマンセル / Three Man Cell · 1 シングルプレイ / Single Player · 2 バトルモード / Battle Mode (1人から4人) · 3 ストーリーモード /
Story Mode · 4 しゅぎょう / Practice · 5 (= arriba 1) ゲーム設定 / Options. («ナルトの世界» no es una opción: es un texto de la historia.)
**OJO con SCON4:** el port aún no ejecuta los ganchos C2 de la cueva que lo desbloquean todo y ponen el cursor en Battle Mode (stubs
silenciosos; con ellos el menú tiene 9 entradas): los sg4_* habrá que recalibrarlos cuando tengan C (T5.77).

| submenú | cartas (anillo, SX+ = derecha) | menú → modo |
|---|---|---|
| スリーマンセル | スコアアタック · タイムアタック (+1) · サバイバル (+2) · コンピュータ対戦 (+3) | 0,0 → 4 · 0,3 → 27 · 0,2 → 26 · 0,1 → 13 |
| シングルプレイ | スコアアタック · タイムアタック · サバイバル · コンピュータ対戦 (VS COM) | 1,4 → 2 · 1,7 → 9 · 1,6 → 8 · 1,5 → 19 |
| バトルモード (G4NJDA) | スリーマンセル対戦 · 2人で遊ぶ (+1) · 4人で対戦 (+2, pregunta el número de jugadores) · 2人で対戦 (−1) | 2,9 → 12 · 2,12 → 3 · 2,11 → 20 · 2,10 → 5 |
| Battle Mode (SCON4) | el mismo anillo empezando en 1v1 Fight; 4 Player Battle cuenta los mandos conectados | |
| ストーリーモード | はじめから · つづきから (sin partida guardada, no hace nada) | 3,14 → 18 · 3,15 |
| しゅぎょう | スリーマンセルでしゅぎょう · 1人でしゅぎょう (SCON4: 1P Practice · Debug Practice) | 4,17 → 7 · 4,18 → 6 |
| ゲーム設定 | ゲームオプション · 設定を戻す (+1) · メモリーカード (+2) · サウンド (+3) · ランキング (−1) | 5,26 · 5,30 · 5,29 · 5,28 · 5,27 |

- **Dentro de la historia:** los textos se saltan con START; el tutorial de スリーマンセル avanza con C↑ (次にすすむ); START abre la pausa
  (再開 / 技表 / 終了).
- **Pausa del entrenamiento:** anillo vertical de 11 (再開 … 技表, キャラクターセレクト, 終了); arriba 1 = 終了 (はい/いいえ con el cursor en
  いいえ).
- **ゲームオプション:** むずかしさ 1-3, ラウンド数 1 2 3 5, 試合時間 30 60 90 ∞ (SCON4: 60 90 120 ∞), 3vs3 180 ∞ (SCON4: 270 ∞), 攻撃力
  1-3, 振動. Los valores dan la vuelta: una pulsación por fila. Solo afectan a las スコアアタック.
- **Fin de サバイバル:** sale la ネームエントリー; START lleva el cursor a 終了 y A la cierra.
- **En el port real** (29/10/26): 9 se caen (タイムアタック 1P, サバイバル 1P y 3MC, 2人で遊ぶ), 8 se congelan (la historia de G4NJDA en el
  fin de partida, 振動 = 61/3C, ランキング = 61/63, ロード/セーブ de la tarjeta, la vuelta a Character Select desde Practice en SCON4) y el
  resto llega. Se arreglan en T5.77 (salvo la tarjeta: F8).

<!-- RKO (29/10/26 16:42) — T5.77: el menú real de SCON4 (ganchos C2 de la cueva en C) y los guiones recalibrados -->
## Desde T5.77: SCON4 arranca desbloqueado
Los ganchos C2 de la cueva `scon4_c2_unlock_everything_v2_1` (lo desbloquea todo) y `scon4_c2_battle_mode_is_the_default_menu_option_1`
(cursor inicial en Battle Mode) tienen C (port/src/os/scon4_cave.c): el port arranca SCON4 como el juego real. **Todos los guiones de
SCON4 están recalibrados** (sg4_*.pad, fd_*_sg4.pad, entreno_sg4.pad; build/t577/p5/recal.py) y hay 11 nuevos de los modos
desbloqueados. Con el desbloqueo, el fondo del menú llama a get_random cada frame: cambia todo lo aleatorio (rivales de la CPU, Random
Select, la ruleta de escenarios, la IA), así que los guiones llegan a los mismos menús y modos que antes pero no a los mismos combates.

**Menú principal de SCON4** (anillo vertical de 9; el cursor empieza en Battle Mode; acepta una pulsación cada 16 frames, los submenús
cada 8): 0 Three Man Cell (arriba 2) · 1 Single Player (arriba 1) · **2 Battle Mode** · 3 Story Mode (abajo 1) · 4 Practice (abajo 2) ·
5 **Watch Mode** (abajo 3) · 6 **Extra** (abajo 4) · 7 Options (abajo 5 / arriba 4) · 8 **Missions** (arriba 3).

| submenú | cartas (anillo horizontal) | menú → modo |
|---|---|---|
| Single Player | Score Attack · **Kumite** (+1) · Time Attack (+2) · Survival (−2) · VS Computer (−1) | 1,4 · 1,8 → 22 · 1,7 · 1,6 · 1,5 |
| Battle Mode | 1v1 Fight · **2P Survival** (+1) · 2P vs 2CPU (+2) · 4 Player Battle (−2) · Three Man Cell (−1) | 2,10 · 2,13 → 23 · 2,12 · 2,11 · 2,9 |
| Story Mode | Start Story · **Chapter Select** (+1: Chunin Exams / Hidden Sand Village / Akatsuki / Sasuke Retrieval) · Continue (−1) | 3,14 · 3,16 · 3,15 |
| Watch Mode | Three Man Cell · Single | 5,19 → 11 · 5,20 → 10 |
| Extra (escena 8) | Sound Test · Unlocked Items · Gallery · Nin's Files · Registry | 6,21 · 6,25 · 6,24 · 6,23 · 6,22 |
| Missions | abre la tabla de misiones (rango C); la 1.ª es Score Attack con Naruto | → 2 |

Sin cambios: Three Man Cell, Practice, Options (sus 5 cartas), la pausa del entrenamiento y el anillo de selección de 39 (la casilla 38,
Random Select, ya no tumba el port). **Game Options:** Difficulty 1-4, Rounds, Match Time, Match Time 3v3, Attack Power 1-4, Rumble,
**Menu Background** (nueva) y Back (8.ª fila). **Stage Select** enseña «L/R: Handicap» y tiene más escenarios en la ruleta.

**Guiones nuevos:** sg4_modo_misiones, sg4_modo_ver_3mc, sg4_modo_ver_1v1, sg4_modo_1p_kumite, sg4_modo_4p_superv2p,
sg4_modo_historia_capitulo y sg4_modo_extra_{sonido,objetos,galeria,fichas,registro}.

**En el port real (29/10/26, tras T5.77):** 49 de los 51 guiones de modos llegan; sg4_modo_3mc_score se cae en el frame 7504 (un dato de
SCON4: el relevo de Tayuya salta a relleno 0xCC de su .seq) y sg4_modo_extra_objetos aborta (T5.78). Ver docs/f5_cierre.md.

<!-- RKO (29/10/26 21:41) — T5.78 -->
## Desde T5.78
- **sg4_modo_misiones.pad, más largo** (21 000 frames): la tabla de misiones → la 1.ª misión (Naruto contra Tenten) → P1 se deja ganar →
  «Continue?» → No → vuelve a la tabla (escena 3, menú 8, frame ≈ 19 800). El de T5.77 solo entraba en la misión por casualidad (la A del
  bloque de combate la confirmaba) y se quedaba en el combate.
- **Los 21 de referencia, en SCON4, con tablas regeneradas desde los .pad recalibrados** (receta build/t578/rev/esc.sh): las de T5.75
  (fd_*_sg4, sg4_vscom…) eran de antes del menú desbloqueado y ahora acaban en Extra.
- **En el port real (29/10/26, tras T5.78):** ningún modo de los dos juegos alcanza funciones del juego sin portar (salvo la tarjeta y el
  vídeo, F8); 71 de los 72 escenarios llegan (sg4_modo_3mc_score cae por el dato de Tayuya).

<!-- RKO (30/10/26 15:32) — T5.79 -->
## Desde T5.79
- **sg4_modo_entreno_grabar.pad** (nuevo, `ports 2`, ≈ 6000 frames): la grabación de la entrada del entrenamiento, que **solo existe en
  SCON4** (el mod cambia en hr/<pj>/0010.seq las entradas 0x11/0x12 de la tabla del hilo del muñeco por los bloques de grabación y las
  opciones pasan a «Record» y «Record:Counter»; en G4NJDA ninguna opción llega ahí). Controles, con la palanca C del mando 1: C↓ graba (el
  muñeco lo maneja P1), C↑ cancela, C↓ termina, C↓ reproduce en bucle, C↑ vuelve al principio tras 60 frames, C↓ da «END». El guion recorre
  todo, llena el búfer de 256 palabras («FULL») y acaba con Record:Counter. Comprobado con SCON4_FRAMEDATA: la entrada reproducida es la
  grabada, frame a frame. En el port real (30/10/26) alcanza fn_800836FC (texto, sin C hasta T5.80).
- **Referencia de los 73 escenarios + la grabación para T5.80:** build/t579/rev/esc/*/real y build/t579/rev/lote_real.txt.

<!-- RKO (04/11/26 22:36) — T5.80 -->
## Desde T5.80
- **sg4_modo_misiones_pausa.pad** (nuevo; ejecutar con `SCON4_MAX_FRAMES=3600`): la 1.ª misión de Missions y su pausa entera: START
  (frame 2301), opción 2 técnicas (2358; B cierra), opción 3 condición (2480; A cierra), opción 4 salir «いいえ», opción 1 cierra, y una
  segunda pausa con «はい» vuelve a la tabla de misiones (escena 3, frame 3127).
- **sg4_modo_ver_pausa.pad** (nuevo; con 4000): Watch → Single y su pausa: Strings, Camera (acepta la cámara 1; la segunda vez el menú
  empieza ya en la 1; después cancela con B), Quit (No), opción 1, y una segunda pausa con «Yes» vuelve al menú (frame 3409).
- Los frames de cada paso van en la cabecera de los dos guiones; se sacaron con `dprintf` de gdb (build/t580/p1/traza.gdb).
- **Referencia de los 75 escenarios para F7/F8:** build/t580/rev/esc/*/real, build/t580/rev/lote_real.txt y build/t580/rev/esc.sh (build/t580/rev/esc/resumen.tsv: frames, rc,
  última escena, stubs y md5). Frente a T5.79 cambian 62 por fn_80076C4C/fn_80075F90 (el asm sube al JObj padre; el híbrido lo confirma) y
  la grabación, que ya dibuja su porcentaje (la orden 0x82 del texto). Ojo: el md5 de una tabla de padgen incluye la ruta del .pad en su
  cabecera; comparar sin las líneas `#`.

<!-- RKO (05/11/26 22:06) — T7.15 (A) -->
## Desde T7.15: guion anclado, tabla anclada y semilla forzada
Contrato: `tools/pad/ANCLAS.md`. Para comparar el port con Dolphin (docs/f7/verificacion.md §2.2-§2.3) el mando se escribe relativo
a **anclas** (cambios de escena, modo o menú) y la semilla se fuerza en los dos lados.
- **Guion:** dos órdenes más en los `.pad`: `ancla COND… [tope=T]` y `ancla? COND… [tope=T]` (opcional). COND: `escena=N`
  (0x80223470), `modo=N` (0x802261EC), `menu=I,V` (s16 I de 0x80243160) y (contrato v2) `mem=0xADDR,V` (la u32 en ADDR, alineada
  y en MEM1, una por ancla; p. ej. `mem=0x80243A20,1`, los luchadores ya libres en combate). Tras un ancla, `+N` cuenta desde el frame F en que se
  dispara; `@F` solo antes de la primera. Un ancla se busca desde el final de la última acción anterior (una espera `-` cuenta).
  `tope=T`: si no llega en T frames, ANCLA-FALLO (se para la reproducción) o, si es opcional, se salta; una opcional también se
  salta si ya se cumple la siguiente.
- **padgen:** `padgen.py G.pad --anclada > T.txt` (texto, «# anclada v1»), `padgen.py G.pad --anclada-bin T.bin` (binario ANC2 para
  el @pad_replay del T-DOL; dice anclas, segmentos y bytes) y `--show` (segmentos). Un guion sin anclas da la tabla de siempre byte a
  byte (comprobado con los 81 .pad) y, con `--anclada`, la misma entrada en segmentos (ancla implícita en el frame 0). Con anclas,
  la tabla por frames no existe (padgen sale con 2). `tail` no cuenta: tras la última acción, reposo para siempre.
- **Port:** `SCON4_PAD_REPLAY=T.txt` reconoce la tabla anclada por su cabecera (port/src/input/anclada.c) y escribe en stderr
  `ANCLA k f=F escena=E modo=M`, `ANCLA-SALTADA k` y `ANCLA-FALLO k` (el mismo texto que el T-DOL). `SCON4_SEED=HEX` sustituye
  la semilla de `seed_random` (la única siembra desde el reloj: `seed_random(OSGetTick())` en main; el reloj solo se lee además en
  la fecha de la orden 0x61/CE, que no siembra nada). Con SCON4_SEED o con una tabla anclada, `SEED 0xXXXXXXXX` en cada siembra. La
  semilla natural del port es **0x000A535B** (tiempo virtual). Sin las dos variables, el port no cambia.
- **Comprobado** (build/t715/a/): sg4_vscom con tres anclas (escena 3, 5 y 6; build/t715/a/sg4_vscom_anc.pad) da en el port ANCLA en los
  frames 73, 812 y 1812 y las columnas 6 y 7 de SCON4_PAD_LOG idénticas a las de su tabla por frames mientras dura la tabla; con
  SCON4_SEED=0x000A535B, idéntico a sin ella; otra semilla cambia la columna 6 desde el frame 1, y dos ejecuciones con la misma son
  idénticas. Pruebas: ctest `anclada` y `padgen_anclada` (port/tests/test_anclada.c, tools/pad/test_padgen.py).

<!-- RKO (05/11/26 22:17) — T7.15 (B) -->
### En Dolphin (T7.15, B): el mismo guion anclado y la misma semilla sin ventana
- `tools/oracle/tdol_anclado.sh [--seed 0xHEX] [--tabla auto|hueco|alta] VERSION TABLA.bin SALIDA [opciones de dolphin_nogui.sh run]`
  (con `tools/aislar.sh -m 4G`): T-DOL con `tools/tdol/alinear.hooks` (XFB → frames_map.tsv; LOCK por frame: frame, escena, modo,
  menú, semilla de HSD_Rand y estado de get_random), `seed_random@seed=0xHEX` y `HSD_PadRenewMasterStatus@pad_replay=TABLA.bin`
  (`padgen.py GUION.pad --anclada-bin TABLA.bin`), ISO por reflink y Dolphin sin ventana. Deja `SALIDA/anclas.txt` (SEED y ANCLA*
  con el mismo texto que el port) y `SALIDA/anclas.tsv` (por ancla: frame, escena, modo, n.º de imagen y las dos semillas).
- **La tabla** va en el hueco del T-DOL (0x80001900-0x80003000, ~4,1 KB libres con esos ganchos: unos 250 segmentos de un mando) o, si no
  cabe, en 0x81700000 con un parche [OnFrame] (`dolphin_nogui.sh --ini`); las dos dan lo mismo. 0x81700000 es la cola del montón de
  HSD (dentro del arena): medida a cero en fd_golpe y sg4_4p enteros, pero un modo que llene el montón podría pisarla.
- **Escribir guiones para los dos lados:** el cambio de escena llega en Dolphin ANTES de que acabe la carga (título de SG4JDA: escena 3 en
  f=198 y START válido hacia f=430; en el port, escena 3 en f=73 y START ya vale). Esperas GENEROSAS tras cada ancla (≥ +400 tras la
  escena 3; ≈ +400 en la selección, que carga los retratos; en combate, los luchadores quedan libres en escena6+194 en el port y +324 en
  Dolphin en el entrenamiento de G4NJDA, y «Get Ready» llega hacia escena6+800 en el 3 contra 3 de SG4JDA). Copias ancladas de fd_golpe,
  sg4_vscom y sg4_4p: build/t715/b/*_anc.pad.
- **L2 ligero** (los tres, SCON4_SEED=0x12345678): SEED, anclas (k, escena, modo) y la secuencia entera de (escena, modo) iguales en el port y
  en Dolphin; get_random igual en las anclas 0 y 1, HSD_Rand solo en la 0 (las pantallas la llaman por frame desde que se ven, y en Dolphin
  se ven más tarde).
- Prueba sin Dolphin del stub: `tools/tdol/test_pad_anclado.py` (intérprete PowerPC mínimo + modelo de la semántica; 300 casos).
- <!-- RKO (05/11/26 22:33) — T7.15 (B), contrato v2 --> **v2:** el T-DOL solo lee 'ANC2' (anclas de 20 B) y evalúa `mem=0xADDR,V`. **0x80243A20**
  (12 palabras; vale cualquiera: se ponen a 1 a la vez en fn_8011B654, la entrada de carga del personaje 0x12) pasa a 1 cuando los
  luchadores quedan libres **solo en el primer combate desde el arranque**: no vuelve a 0 ni entre rondas ni en el 2.º combate
  (modo_4p_coop_facil), así que en un 2.º combate `mem=0x80243A20,1` se dispara en el acto. GameState+0x54 (0x80223480), que se
  mueve a la vez, es el parámetro de los eventos de escena: no sirve de marca.
- <!-- RKO (05/11/26 22:50) — T7.15 (B) --> **L2 con mem=** (scon4-core del árbol de trabajo, Dolphin Vulkan, semilla 0x12345678): el ancla
  `mem=0x80243A20,1` tras escena=6 cae en escena6+268 (port) / +411 (Dolphin) en sg4_vscom y +121 / +325 en fd_golpe: absorbe la
  carga más larga de Dolphin. Pero HSD_Rand y get_random ya llegan distintas a ella (las cargas las consumen distinto) y la IA de la
  CPU usa HSD_Rand (get_random no se mueve en combate): **contra la CPU el combate NO sale igual** con solo la semilla inicial.
- **Fallo de Dolphin 2606 + RADV** (SIGSEGV en libvulkan_radeon, determinista: fd_golpe imagen 17026, 4 Player Battle de SG4JDA 9011):
  no lo quitan la caché de Mesa apagada, los ubershaders, RADV_DEBUG=nodcc/nohiz, BackendMultithreading=False ni EFB→RAM. **Con
  `--video OGL`** no cae, es determinista, el estado del juego es idéntico al de Vulkan (LOCK/XFB) y la imagen casi igual (SSIM
  0,9998, PSNR 51-55 dB en combate): no mezclar referencias de los dos backends.

## Desde T7.16: combates anclados y la sesión del usuario
<!-- RKO (06/11/26 10:41) — T7.16 -->

- `ssim/combate_sg4_{cerezos,agua,noche}.pad`: SG4JDA, 1v1 Fight, `ports 2`, sin CPU: Konoha Gates - Night (Orochimaru contra
  Jiraiya), Great Naruto Bridge (Kakashi contra Naruto) y Tanzaku Castle (Sakura contra Rock Lee). Anclas: escena=6 y
  `mem=0x80243A20,1` (carga de personajes acabada; desfase 0 o +1 estable). Seis estados por guion (docs/verify/combate.md).
- `ssim/sesion_sg4_{cerezos,agua,noche}.pad` y `ssim/sesion_g4_entreno.pad`: el camino hasta la última ancla; después manda el mando en
  vivo (`--mando`). En SCON4 hacen falta dos mandos (`ports 2`); desde T7.16 los puertos de la tabla siguen conectados en el vivo.
- En Dolphin, el cursor de P2 pierde pasos si se mueve mientras cargan los retratos de P1: «+400 -» entre los pasos de P1 y los de P2.
  La ruleta de escenarios de SCON4 no es simétrica (14 SY+ no da lo mismo que 17 SY-).
- `tools/verify/grabacion.py GUION.pad GRAB.tsv --port-err SESION.err [--salida BASE]`: una grabación del port (`--grabar`) → tabla
  anclada (`BASE.anc`) y binario ANC2 (`BASE.bin`); avisa si las palabras de los mandos (w2/w12) no casan con la cabecera.
- `tools/verify/ssim.py A.png B.png --zonas [--rejilla "f=y0:y1,…/c=x0:x1,…"] [--mapa-zonas M.png]`: la métrica por zonas (por defecto
  hud/fondo/suelo × izq/centro/der).

## Desde T7.17: efectos con copias del EFB
<!-- RKO (06/11/26 20:54) — T7.17 -->

- `ssim/combate_sg4_efectos.pad` (SG4JDA, Konoha Gates - Night) y `ssim/combate_g4_efectos.pad` (G4NJDA, 三竦み): Rock Lee contra
  Naruto, sin CPU; el aura del modo de Naruto, las técnicas finales de los dos, el encuadre de la valla, el KO («Point!» / «一本!»), el
  fundido cruzado entre rondas, «Get Ready», la pausa y los fundidos de menú (36 estados, docs/verify/efectos.md).
- `ssim/sesion_{sg4,g4}_efectos.pad`: el mismo camino hasta «personajes cargados» y después los dos mandos.
- Aprendido montando la pelea (SCON4_FRAMEDATA): el chakra empieza en 0x1E00; el agarre 5Y da +1800 (SG4) / +1260 (G4); el 5X pide el
  chakra lleno; en G4 el tiempo se acaba ~4230 frames tras quedar libres; la pausa del VS de SCON4 pide START mantenido (> 20 frames);
  los agarres tienen cámara al azar. La sustitución (kawarimi) no salió con ningún botón (code_800180e8.c ~4210: en el aire tras un golpe).

## Desde T7.18: la puerta de imagen
<!-- RKO (06/11/26 22:05) — T7.18 (C) -->

- `ssim/ssim_g4_entreno_libres.pad`: `ssim_g4_entreno.pad` con el ancla `mem=0x80243A20,1` (luchadores libres, la prueba de B en T7.16)
  tras escena=6: en el port, el mismo juego (SCON4_PAD_LOG y capturas idénticos); en Dolphin, las acciones caen en la misma fase. Los
  estados 7 (el B de Ino) y 8 (la pausa) pasan de 0,87/0,91 a 0,998/0,999 frente a Dolphin manual (ancla 3 + 1019 y + 1282).
- `tools/verify/estados.tsv`: el manifiesto de los 64 estados de imagen (guion, ISO, ancla, d, desfase, copia del port e imagen de
  Dolphin, zonas excluidas, umbral propio); `tools/verify/estados.py` lo lee (guiones, listas, `recoge`, `comprueba`).
- `tools/verify/referencias.sh [--dolphin] [--golden] [ESTADO|GUION…]`: las referencias de Dolphin (manual) y las golden del port en
  build/ref/imagen/ (idempotente, sin borrar); `tools/verify/puerta.sh [-j N] [ESTADO|GUION…]`: captura el port y lo juzga con
  `tools/verify/puerta.py` (0 pasa / 1 falla / 77 sin ISO o sin referencias). En ctest: `SCON4_PRUEBA_IMAGEN=1 ctest -L imagen`.

## Desde T7.19: el lockstep L1 con imagen
<!-- RKO (07/11/26 10:59) — T7.19 -->

- `tools/verify/lockstep.sh [-j N] [--variantes sin0,sin,nulo,ven] [--comparar] [ESCENARIO…]`: los 75 escenarios de T5.80 (o un puñado)
  con `SCON4_PAD_HEAP=1` en cuatro variantes (sin0 = condiciones de T5.80, registro byte a byte; sin = port sin aurora con la columna 8;
  nulo y ven = `--ventana` oculta con aurora sobre Dawn Null o Vulkan), comparados con `tools/verify/lockstep.py`: IGUAL/DISTINTO por
  escenario y el primer frame distinto. Salidas: **0 todo igual, 1 algo distinto, 2 uso, 77 falta algo** (binario, ISO o referencia).
  Una última línea sin salto de SCON4_PAD_LOG (un port que cae con el búfer de stdio a medias: sg4_modo_3mc_score con rc=139, igual que en
  T5.80) no se compara. Detalle y cifras en docs/f7/verificacion.md §4.1.

## Desde T8.2: guiones de música (el DTK con el sonido encendido)
<!-- RKO (14/11/26 15:36) — T8.2 (B) -->

Cinco guiones para ver acabar las pistas de `audio/bgm/*.trk` con `SCON4_SONIDO=1` (y `SCON4_DTK_TRAZA=F`, la traza del DVD-stream).
Apagado, ninguna pista acaba nunca. Duraciones de las 110 pistas: `build/t82/b/pistas.py` (de la FST; 32 B de ADP = 28 muestras a
48 043 Hz). El juego **no espera nunca a que acabe la música**: la consulta del DTK (cada 48 000 muestras) ve el final en una y actúa en
la siguiente (hueco de 1-2 s más dos órdenes de un campo).

| guion | ISO | qué pasa con el sonido encendido |
|---|---|---|
| `snd_bucle_menu.pad` | G4NJDA | 16 000 frames en el menú principal: m000 (bucle, 15 096 frames) acaba y se vuelve a preparar 1,96 s después |
| `snd_bucle_sel_sg4.pad` | SG4JDA | 10 500 frames en la selección de VS COM: m001 (9694 frames en SCON4) acaba y vuelve a empezar 1,16 s después |
| `snd_galeria_fin_sg4.pad` | SG4JDA | 20 000 frames en Extra → Gallery: m021 (sin bucle, 18 816 frames) acaba y el DTK se para (13 s de silencio); la galería la vuelve a pedir ella sola y esa petición ya no vacía el DTK (la preparación llega 2 frames antes) |
| `snd_historia_espera.pad` | G4NJDA | la 1.ª página de la historia sin tocar nada: m100 (sin bucle, 4257 frames) acaba, pero la página pasa (temporizador del guion) antes de que el DTK lo vea: 1,6 s de silencio y el mismo flujo |
| `snd_vscom_fin.pad` | G4NJDA | control: un VS COM que gana la CPU; m002 (inicio de ronda) y m003 (fin de ronda) los corta el juego antes de acabar: ningún final |

En los cinco, las columnas 2-5 y 7 de SCON4_PAD_LOG salen iguales encendido y apagado (la 6 cambia desde T8.1) y dos ejecuciones
encendidas son idénticas byte a byte (registro y traza). Frames de cada petición (apagado, con gdb) en la cabecera de cada guion.

## Desde T8.6: la tarjeta encendida
<!-- RKO (16/11/26 18:36) — T8.6 -->
20 guiones con `SCON4_TARJETA` (docs/f8/card.md §8), anclados al estado de la máquina de la tarjeta (`mem=0x8020CD7C`) y al menú. La
batería y su referencia (la máquina interpretada desde el asm en el modo híbrido) están en `build/t86/c/` (`bateria.sh BIN SALIDA`).

| guion (g4 y sg4) | tarjeta | qué recorre |
|---|---|---|
| `tarjeta_*_arranque.pad` | `ref` | estados 0 1 2 4 5 6 23; título en el frame 88 |
| `tarjeta_*_arranque_ninguna.pad` | `ninguna` | G4NJDA: 21 (espera) → 11 いいえ → 21 → 11 はい; SG4JDA: 21 y 11 de un frame; luego セーブ sin tarjeta (el 21 espera en los dos: su parche solo actúa en el arranque; el 11 y el 12 de SCON4 no esperan nunca) |
| `tarjeta_*_guardar_cargar.pad` | `ref` | cargar sin partida (7 → 9 → 21), guardar → いいえ, guardar → crear (17 → 10), オートセーブ, cargar (9), sobrescribir (18) |
| `tarjeta_*_autoguardado.pad` | `ref` | VS COM; B en la selección → `fn_8009B7DC` (7 18 10 23) |
| `tarjeta_*_rota.pad`, `tarjeta_g4_ansi.pad` | imagen generada | 13 → 14 → 15 (formatear); ANSI: 19 → 14 → 11 → … → 15 |
| `tarjeta_*_llena.pad`, `tarjeta_*_partida_mala.pad` | imagen generada | el 11 con tres opciones; 21 → 16 → 12 (en SG4JDA, el 12 se contesta solo) |
| `tarjeta_*_partida.pad`, `tarjeta_g4_g3.pad` | imagen generada | lee la partida (9) al arrancar; la bonificación G3NJDA |
| `tarjeta_*_depuracion.pad` (R) | `raw:` de `build/t86/r/imagen_dep.py` | una partida con la clave de depuración: el juego dibuja su HUD de depuración cada frame (referencia con el híbrido de `build/t86/r/hibp`) |

Lo que se guarda queda en memoria (la persistencia es de T8.7): para cargar, se guarda antes en la misma ejecución.

## Desde T8.7: las partidas en el disco
<!-- RKO (17/11/26 14:50) — T8.7 (B) -->
Con `SCON4_TARJETA=gci:CARPETA` (o `raw:`) lo que guarda el juego llega al disco, así que **se guarda en una ejecución y se carga en otra**. Las
imágenes de error de la tabla de arriba las da ahora `tools/tarjeta.py imagen TIPO SALIDA [--desde IMG] [--dol DOL|ISO]` (iguales byte a byte a
las de T8.6); las herramientas de las partidas, `scon4-core tarjeta listar|exportar|importar|convertir|crear-ref` y su gemela `tools/tarjeta.py`.

| guion | tarjeta | qué recorre |
|---|---|---|
| `tarjeta_g4_cargar.pad`, `tarjeta_sg4_cargar.pad` | `gci:` con el `.gci` de OTRA ejecución (o el de `tarjeta convertir`) | el arranque lee la partida (9); ゲーム設定 → メモリーカード → ロード → はい (7 → 9 → 24), 戻る y B |

La batería (`build/t87/b/bateria.sh BIN SALIDA [REF]`, carpetas nuevas en SALIDA/gci/): fase 1, `tarjeta_*_guardar_cargar` y `tarjeta_*_autoguardado`
en carpetas vacías (IGUAL a T8.6, y el `.gci` del disco igual al fichero de la imagen en memoria de T8.6); fase 2, en otra ejecución, `tarjeta_*_cargar`
y la partida convertida G4NJDA ↔ SCON4 cargada por la otra versión. Comprobación: `build/t87/b/comprueba.py`.

## Desde T8.7 (C): volver al arranque (el reinicio en caliente)
<!-- RKO (17/11/26 15:00) — T8.7 (C) -->
`OSResetSystem` ya no cierra el port (T8.6 salía con el código 5): **vuelve al arranque dentro del mismo proceso**, sin cerrar la ventana, como
un reinicio en caliente de la consola (port/src/core/reinicio.c; la tarjeta conserva su imagen y el reloj virtual sigue). Bajo una tabla:
- stderr lleva `REINICIO n f=F retrace=R OSResetSystem(reset, código, menú) codigo=0x8000000X: vuelta al arranque` (F = último frame lógico);
- **el frame lógico sigue contando** (el contador del juego vuelve a 0, el de la tabla, la tabla anclada, `SCON4_PAD_RECORD`, `SCON4_PAD_LOG` y
  `PAD-ESCENA` no): el primer frame tras el reinicio es F + 1; una grabación con un reinicio se reproduce igual (comprobado: 2481 filas);
- `SCON4_PAD_LOG` lleva la línea `# REINICIO tras el frame F: …` (los lectores saltan las líneas `#`); `SCON4_MAX_FRAMES` cuenta todos los retrace.

| guion | tarjeta | qué recorre |
|---|---|---|
| `tarjeta_g4_reinicio.pad` | `raw:` de `llena.raw` (de solo lectura) | 21 → 11 con tres opciones → **本体メモリーカード画面へ** = `OSResetSystem(1, 0, 1)` → el juego arranca otra vez (en los mismos frames que en frío) → 21 → 11 → はい → título. Con `ninguna` el 11 solo tiene dos opciones |
| `tarjeta_g4_reinicio_partida.pad` | `ref` | guardar (17 → 10) → **B + X + START** > 30 frames → `OSResetSystem(0, 0, 0)` → el arranque lee la partida de la tarjeta conservada (ancla `mem=0x80224B88,0x10001`) → título |

La batería: `build/t87/c/bateria.sh BIN SALIDA` frente a `build/t87/c/ref` (dos pasadas iguales); la prueba `reinicio_escenario` (ctest) pasa el segundo.

### La huella de la tarjeta en las grabaciones (T8.7, A)
<!-- RKO (17/11/26 15:36) — T8.7 (orq) -->
`SCON4_PAD_RECORD` y el atajo grabar escriben una línea `# tarjeta: no|ninguna|fnv=…` (la huella de la imagen al arrancar); al reproducir
una tabla con `SCON4_PAD_REPLAY` y otra tarjeta, sale `scon4: AVISO: … se grabó con la tarjeta …`. Una tabla sin esa línea no se comprueba.
La cabecera de `SCON4_PAD_LOG` no cambia. **Con la ventana visible y sin `SCON4_TARJETA`, la tarjeta es la carpeta del usuario**
(`$XDG_DATA_HOME/scon4/tarjeta/A/`): para reproducir una partida con su tarjeta, `SCON4_TARJETA=gci:` con una copia de esa carpeta.

## Desde T8.24: escenarios con los vídeos
<!-- RKO (23/11/26 21:50) — T8.24 (B) -->
Cuatro guiones de G4NJDA con `SCON4_VIDEOS=1` (y `SCON4_SONIDO=1`), anclados al contador de fotogramas mostrados del vídeo en curso
(`mem=0x8024039C` = `lbl_80240358+0x44`; `fn_800CD17C` lo pone a 0 en cada `h4m_play`; Tomy tiene 182, 8ing 90 y la apertura 2190, así que
«150» solo es Tomy y «80» solo es 8ing). Referencia: `build/ref_videos` (la monta `tools/verify/videos_ref.sh`: dos pasadas sin0 iguales);
se repiten con **`tools/verify/lockstep.sh --videos [-j 2]`** (las cuatro variantes; sin0 byte a byte, sin/nulo/ven columnas 1-7 y la del vídeo
de `SCON4_PAD_VIDEO`). Semilla 0x12345678 en los dos lados; Dolphin con `tools/oracle/tdol_anclado.sh --seed 0x12345678 G4NJDA T.bin SALIDA
--video OGL --frames N` (T.bin = `padgen.py G.pad --anclada-bin`).

| guion | qué | port (frames) | Dolphin |
|---|---|---|---|
| `videos_g4_demo.pad` | sin mando: 0 → 1 → 3 → 4 (demo) → 1 → 3; anclas solo de marca | escena 1 73-5107 (5034), demo 5814, libres 6096, 2.ª escena 1 7900-12934 (5034; 5013 antes del arreglo de dvd.c) | 193-5227 (5034), 6092, 6652, 8456-13495 (5039) |
| `videos_g4_start_logos.pad` | START 4 frames en el fotograma 20 de Tomy y en el 20 de 8ing (`a` = 1) | no salta: escena 1 = 5034; la columna del vídeo igual a la de la demo fila a fila | igual (5034) |
| `videos_g4_start_temprano.pad` | START 2 frames en el fotograma 5 de la apertura (≤ 10) | no salta: 5034; columna del vídeo igual | igual (5034) |
| `videos_g4_start_salta.pad` | START 2 frames en el fotograma 30 de la apertura (> 10) | salta: escena 3 a START + 28 | START + 30 |

Las anclas de START caen a +119 de Dolphin en los tres (la escena 1, a +120). Diferencias medidas (build/t824/orq/informe_b.md): las cargas del
título y de la demo (el port lee el disco al instante con FTSK: +158 y +278 en Dolphin; la pelea de la demo, de «libres» a la escena 1, dura 1804
en los dos); la parada tras START (Dolphin cruza un frame antes de la 1.ª espera de 20 ms de `fn_800CCDB0` y hace 23 en vez de 22: +2); y la 2.ª
escena 1, −21 en el port porque `Tomy.h4m` empieza donde acaba `opening.h4m` en el disco y el modelo de la unidad de `os/dvd.c` no ve las
lecturas FTSK del título y la demo (su caché adelantada sigue teniendo el principio de Tomy). <!-- RKO (23/11/26 22:31) — T8.24 (B, (2)) --> Arreglado en
T8.24 (C): una lectura sin callback invalida la caché; con eso y el coste por fotograma, la 2.ª escena 1 dura 5034 (Dolphin 5039: búsqueda y giro
absolutos, no predecibles) y Tomy sale a +49 de la escena (Dolphin +50). `build/ref_videos` es la de después; la de antes, `build/ref_videos_antes_coste`.
