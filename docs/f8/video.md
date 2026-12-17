<!-- RKO (14/11/26 08:17) — T8.0 (C): inventario técnico de los vídeos HVQM4 para la ADR 007 (F8). Solo lectura; cifras medidas en el repo y en las dos ISO. -->
# T8.0 (C) — Vídeos HVQM4: inventario técnico

Fuentes: `config/G4NJDA/{splits,symbols}.txt`, el asm de dtk (`build/G4NJDA/asm/game/{HVQM4PlayerEx,movie_sub_HVQM}.s`,
`build/G4NJDA/asm/hvqm4/**`), `src/game/{m_main,chr_obj,d_put,movie_sub_HVQM,gfx2d2}.c`, `port/src/os/{dvd,ai,vi,gos}.c`,
`tools/portcov.py` (salidas: `build/t80/c/portcov_hvqm4.tsv`, `portcov_sdk.tsv`), `build/t580/rev/inv/lista_f8.tsv`, los
`real.unimpl.tsv` de los 75 escenarios de T5.80 y mi guion `build/t80/c/h4m_info.py` (salida `h4m_info.txt`: cabeceras, recorrido
de bloques y sha1; **no se ha extraído nada**).

## 0. Resumen en cinco líneas
- **Solo G4NJDA tiene vídeos.** SCON4 los quita del todo: `h4m_play+0` → `blr` (docs/scon4/inventory.md) y las 3 llamadas de la
  intro → `nop`. En SG4JDA no se ejecuta ninguna de las 134 funciones de vídeo.
- **4 ficheros `.h4m`** (183,4 MB), idénticos en las dos ISO: todos HVQM4 **1.5**, 640×480 4:2:0, **solo fotogramas I y P** (sin B),
  ~30 fps, audio IMA ADPCM estéreo a 32 028 Hz (salvo el logotipo de Eighting, mudo).
- **El decodificador NO va en las 89**: es la librería de Hudson, `hvqm4/` (45 funciones, 24 952 B, 0 % portado, `portcov` lo cuenta
  aparte). Las 89 son el reproductor (`HVQM4PlayerEx.c` 60, `movie_sub_HVQM.c` 28) y `set_system_message_type`. Total por portar:
  **134 funciones, ≈ 40,6 KB**, todo entero (ni una instrucción de coma flotante ni paired singles).
- **La imagen ya pasa por el C del port:** el fotograma se copia (CPU, solo reordenar en teselas) a dos texturas **I8 (Y) + IA8 (UV)**
  y la conversión YUV→RGB la hace el **TEV** por la ruta 2D de siempre (`d_put.c` modo 0x40, ya portada) → va por la FIFO.
- **El audio del vídeo no pasa por MusyX:** va por **AI DMA directo** (el reproductor sustituye el callback de DMA de MusyX y lo
  restaura al final). El reloj del vídeo = VI + callbacks de AI DMA → en el port, tiempo virtual. Recomendación: opción 1 (portar todo
  a C con ppcdiff; Tilka/hvqm4 como oráculo independiente), **detrás de una opción apagada por defecto**; ≈ 6-7 tramos, ≈ 17-20 h.

## 1. Qué hace el juego

### 1.1 Datos de la ISO (medidos; `build/t80/c/h4m_info.txt`)
FST: G4NJDA 554 ficheros, SG4JDA 665; ningún otro fichero lleva la firma `HVQM4` fuera de `movie/`. Los cuatro, **mismo sha1 en las
dos ISO** (SCON4 no los toca ni los borra):

| # (h4m_play) | fichero | tamaño | sha1 (12) | versión | imagen | µs/fot. (fps) | fotogramas (I/P/B) | GOP | duración | audio |
|---|---|---:|---|---|---|---|---|---|---|---|
| 0 | `movie/Tomy.h4m` | 4 442 524 | 6ee1ea464aac | 1.5 | 640×480, 2×2 | 33 333 (30,000) | 182 (7/175/0) | 7 × ≤ 30 | 6,07 s | sí, 194 312 muestras |
| 1 | `movie/opening.h4m` | 42 349 480 | 48fb4a343b31 | 1.5 | 640×480, 2×2 | 33 366 (29,971) | 2 190 (73/2117/0) | 73 | 73,07 s | sí, 2 340 424 |
| 2 | `movie/ending.h4m` | 136 467 920 | 69bdb324f9de | 1.5 | 640×480, 2×2 | 33 366 (29,971) | 3 208 (107/3101/0) | 107 | 107,04 s | sí, 3 428 336 |
| 3 | `movie/8ing.h4m` | 183 017 | 0a498ba743d4 | 1.5 | 640×480, 2×2 | 33 367 (29,970) | 90 (3/87/0) | 3 | 3,00 s | **no** (0 tramas) |

- Audio: bytes 0x3C-0x3F = `02 10 00 00`, 32 028 Hz, trama máx. 0x438 B; una trama de audio por fotograma de vídeo, la primera de
  cada GOP de tipo 1 (con estado inicial del ADPCM) y el resto de tipo 2. ~1 068 muestras por trama y 0x438 B → **4 bits/muestra
  estéreo** = IMA ADPCM de Hudson (en el juego, `HVQM4DecodeAdpcmCh2`). Ojo: Tilka lee 0x3C como «canales» y vgmstream como «formato
  (2 = HVQM4 IMA)»: aquí valen 2 las dos lecturas; da igual.
- Total **5 670 fotogramas** (**190 I** + 5 480 P; <!-- RKO (23/11/26 00:02) — T8.19: corregido, decía 183 I: la suma de 7 + 73 + 107 + 3 --> y ≈ 189 s; caudal máximo `ending.h4m` ≈ 1,27 MB/s.
- El recorrido de bloques cuadra en los cuatro (cabecera 0x44, bloques de 0x14 + tramas; terminan 16 B antes del final: relleno).

### 1.2 Quién lanza los vídeos
- Tabla de nombres `lbl_80210578` = {Tomy, opening, ending, 8ing} (índice = 1.er argumento de `h4m_play(movie, a, b)`).
- **`SCENE_BOOT` (escena 1)** en `main` (`src/game/m_main.c`): `h4m_play(0,1,0)` Tomy, `h4m_play(3,1,0)` 8ing, `h4m_play(1,0,0)`
  opening, solo `if (!SCON4())`. La escena 1 se alcanza **al encender y cada vez que acaba la demo de atracción**: en Dolphin, G4NJDA
  sin mando hace 0 → 1 (193) → 3 (5227) → 4 demo (6092) → **1 (8402)** (docs/f7/verificacion.md §2.2); en el port la escena 1 dura 0
  frames lógicos porque `h4m_play` es stub. **La escena 1 dura 5 034 frames en Dolphin** (ancla para F8, verificacion.md §5.4).
- **Final de la historia:** `story_ending` (`src/game/chr_obj.c`, 0x8002E1F4) llama `h4m_play(2,0,1)` sin mirar `SCON4()` (en SG4JDA
  el `blr` de la entrada lo anula). Guarda y restaura `GameState+0x4C/+0x50`, que el reproductor usa como estado.
- Nada más llama al reproductor: ni Watch ni Kumite ni misiones (grep de todas las referencias en el asm; solo m_main ×3 y chr_obj ×1).
- Los accesores ya portados (`fn_800CC4F4/500/508/518/52C/540/6BC/6E8`, 8 funciones con C en `movie_sub_HVQM.c`) los usan m_game.c,
  tcg_upd.c y d_put.c; `fn_800CC500` devuelve 0 siempre.
- **Escenarios de T5.80:** los 34 de G4NJDA pasan por el stub `h4m_play` exactamente **3 veces** (la intro; `real.unimpl.tsv`);
  ninguno llega a la vuelta de la demo ni al final de la historia. Los 41 de SG4JDA no lo llaman.

### 1.3 Parámetros y salto con START (asm de `fn_800CC43C`)
- `a` (2.º arg.): **1 = no se puede saltar** (los dos logotipos); **0 o 2 = START salta** (opening, ending); ≥ 3 = no. Además hace
  falta que el contador de fotogramas mostrados (`lbl_80240358+0x44`) sea > 10. START = bit 0x1000 de `lbl_80222E70+0x28` (el
  disparo del mando que deja `handle_controller_inputs`).
- `b` (3.er arg.): 1 en el final → fundido `fn_80086ABC(0x100,1)` y otro camino de salida (sin `fn_800119E8/fn_80011BAC/fn_800869A0`).

### 1.4 Estructura del reproductor (lo que hay que portar)
`h4m_play` (0x800CC054, 0x164): `fn_800CEB1C` (sound_play.c), 10 × `fn_800116D0`, pila de 0x2638 B con `F_LoadMalloc`, y **dos hilos**:
- **A** `fn_800CC1B8`, prioridad 14: el bucle del juego durante el vídeo (Debug_PadPollRawQueueCount, `handle_controller_inputs`,
  `TsksExec(0,5)`, `wP_RunObjectFrameFunctions`, `TsksExec(5,0x19)`, `fn_80011804`), mensajes de sistema del disco
  (`fn_800CC298` → `display_system_message`) y la comprobación de START.
- **B** `fn_800CC2E8`, prioridad 15: máquina de estados del vídeo sobre `GameState+0x4C` (0 → `fn_800CD17C` montar → `h4m_load_`
  abrir y leer → … → `fn_800CCDB0` parar → `fn_800CD0AC` liberar → −1), un `VIWaitForRetrace` por paso.
- `fn_800CD17C` crea **C** `fn_800CCC20`, prioridad 8: por cada VI coge el fotograma a mostrar (`fn_800CAA34`), lo copia en teselas
  (`fn_800C9DCC`) en el búfer `lbl_80240358+0x288` y suma el contador +0x44.
- `fn_800CAC08` (HVQM4PlayerEx, 0x3F8) crea **D** `fn_800CB120`: el hilo decodificador (`HVQM4InitDecoder/InitSeqObj/BuffSize/
  SetBuffer`, luego `HVQM4DecodeIpic/Ppic/Bpic` en `fn_800CB8CC` y `HVQM4DecSound*` en `fn_800CB644/fn_800CB6E0`), colas con
  `OSDisableInterrupts` y `VIWaitForRetrace`/`VIGetNextField` para el ritmo. El decodificador pide memoria por punteros a función
  (`lbl_802769A0/A4` → `fn_800CA1A4`/`fn_800CA17C` = `OSAllocFromHeap/OSFreeToHeap`).
- **Lectura del disco:** `fn_800CD708` `DVDOpen`; `fn_800CD9F4` `DVDReadAsyncPrio` **con callback** `fn_800CD95C`, que encadena la
  siguiente lectura (anillo); `fn_800CD8C8` sondea `DVDGetCommandBlockStatus`; `call_DVDCancel`, `DVDCheckDisk`, `DVDClose`.
- **Audio:** `fn_800CCBAC` guarda el callback de AI DMA que hubiera (el de MusyX; `AIRegisterDMACallback` devuelve el viejo →
  `+0x24C`) y pone `fn_800CC97C`: rellena búferes de **0x3C0 B = 240 muestras estéreo s16** (triple búfer, índice mod 3) desde la
  cola de PCM, aplica volumen `muestra × lbl_80277270 / 1000` con fundido de −50 por callback, rellena con ceros, `DCFlushRange` y
  `AIInitDMA`. `fn_800CCDB0` restaura el callback de MusyX y `AIStartDMA`. **Un callback cada 240 muestras = 7,5 ms a 32 kHz.**
- **Imagen:** la tarea `fn_800CC714` (`TskSetPrevMalloc(0x13, …)`) dibuja cada frame un sprite 2D a 640×480
  (`init_tpl2`, `fn_80084C0C(6)`, `set_tex_stretch(0x280,0x1E0)`, `set_rgba(-1)`, **`fn_80084BE4(0x40)`**, `fn_800849C0`). En
  `fn_80085D44` (d_put.c, **ya en C**), el modo 0x40 carga **Y como `GX_TF_I8` (w×h, mapa 1)** y **UV como `GX_TF_IA8` (w/2×h/2,
  mapa 0)** desde `fn_800CC540()` y `fn_80086478` monta el TEV de YUV→RGB (el modo 0x30, RGBA8, no se usa aquí). Así que:
  **YUV→RGB por GX (TEV), no por CPU**; la CPU solo reordena en teselas (`fn_800C9DCC`, 0x350, puro `lwz/stw`/`lbz/stb`). El búfer
  se reserva de w×h×4 (1,2 MB) y se pone a 0. La imagen del vídeo **ya pasaría por la FIFO** como todo lo demás.
- `set_system_message_type` (gfx2d2.c, 0x88): tabla de saltos que convierte el estado de la unidad (`DVDGetDriveStatus`, −1…11) en
  el tipo de mensaje del sistema (`GameState+0xC6C`: tapa abierta, sin disco, error…). Solo lo llama `fn_800CC884` (vídeo). En el
  port la unidad siempre está lista → valor constante.
- Estado global: `lbl_80240358` (0x15B0 B, `memset` al montar), `GameState+0x4C/+0x50/+0xC6C/+0xC70/+0xC74` (bit 0x200 durante el
  vídeo), `lbl_8024B1C0+0x48`, `lbl_80277270` (volumen).

### 1.5 Funciones (tamaños de `lista_f8.tsv` y `portcov`)
| bloque | TU | funciones | bytes | C del port |
|---|---|---:|---:|---|
| juego (F8 «vídeo») | game/HVQM4PlayerEx.c | 60 | 9 840 | ninguna (stub UNIMPL débil) |
| juego | game/movie_sub_HVQM.c | 28 (+8 ya con C) | 5 728 | 8 accesores con C (T5.39) |
| juego | game/gfx2d2.c `set_system_message_type` | 1 | 136 | no |
| hvqm4 (Hudson) | hvqm4/dec/hvqm4dec.c | 36 | 22 520 | no |
| hvqm4 (Hudson) | hvqm4/decsnd/{Adpcm,Pcm16,Adp8x,DecSnd}.c | 9 | 2 432 | no |
| **total** | | **134** | **≈ 40 656** | |

Mayores: decodificador `HVQM4SetBuffer` 1 732, `PrediAotBlock` 1 704, `_readTree` 1 556, `BpicPlaneDec` 1 524, `spread_PB_descMap`
1 480, `HVQM4DecodeBpic` 1 160 (Bpic/MotionComp no se ejecutan con estos ficheros: no hay B, pero `Ppic` reutiliza la ruta);
reproductor `fn_800CAC08` 1 016, `fn_800C9DCC` 848, `fn_800CBCF8` 752, `fn_800CB120` 600, `fn_800CC97C` 560. Los nombres del
decodificador (de dtk/gnt4) coinciden con los de Tilka (`_readTree`, `IpicBlockDec`, `MakeNest`, `decode_PB_cc`…).

**SDK que falta en el port** (débiles en `portcov_sdk.tsv`): `AIInitDMA` 0x88, `AIStartDMA` 0x18, `AIRegisterDMACallback` 0x44
(¿también los que use MusyX: ver A?), `DVDCancel` 0xAC, `DVDCheckDisk` 0xF8, `VIGetNextField` 0x9C, `DCFlushRangeNoSync` 0x2C.
`DVDReadAsyncPrio` existe pero **ignora el callback** (`port/src/os/dvd.c`: lee en el acto); el único otro llamador, FTSK
(`m_frame.c`), pasa `NULL`, así que llamar al callback cuando no es NULL no cambia nada de lo de ahora. Hilos, alarmas,
`VIWaitForRetrace`, `OSJoinThread`, `OSAllocFromHeap` ya están (gos.c, alloc.c, vi.c).

## 2. Referencias externas

| referencia | qué es | licencia (comprobada) | uso |
|---|---|---|---|
| **Tilka/hvqm4** (espejo `~/Projects/scon4-mirrors/hvqm4.git`, HEAD 0970075, 07/11/2020) | decodificador HVQM4 1.3/1.5 en C (`h4m_audio_decode.c`, 2 569 líneas), «bit-accurate for 1.3 and 1.5», probado contra el SDK de Hudson en qemu-ppc; mismos nombres de función que el juego; salida YUV plana | **«LGPLv2 or later» solo en el README.md; no hay fichero LICENSE/COPYING ni cabeceras por fichero**. Basado en el decodificador de audio de hcs (MIT, abajo). LGPL-2.0+ se puede pasar a GPL v2+ (§3) → compatible con GPL-3.0-or-later | **oráculo independiente** (YUV por fotograma, bit a bit) y referencia de lectura. Como código: posible (op. 2) con fila en PROVENANCE, pero no ABI de 64 bits ni memoria de consola |
| hcs64/vgm_ripping `demux/h4m_audio_decode` | decodificador de audio .h4m original (hcs) | MIT (LICENSE del repo, según GitHub; el directorio lo enlaza Naruto-GNT-Modding) | referencia/oráculo del audio |
| **vgmstream** `src/meta/hvqm4.c` | lee .h4m/.hvqm: formatos 2 (HVQM4 IMA, 16 bit), 4/5 (AFC) | ISC (COPYING del repo); el fichero no lleva cabecera propia | **oráculo del audio** (o código, ISC es compatible); no está instalado aquí |
| **FFmpeg** | n9.0.2 local: `ffmpeg -decoders` → **solo `adpcm_ima_hvqm4` y `adpcm_ima_hvqm2`** (audio); **ni decodificador de vídeo HVQM4 ni demuxer** (los parches de Paul B Mahol de 02/2022 y 07/2023 —vídeo WIP y demuxer— no entraron; solo el ADPCM) | LGPL-2.1+ | oráculo del audio (habría que darle los paquetes a mano). Tilka/ffmpeg_hvqm4 (rama de FFmpeg «with HVQM4 support») no comprobada a fondo |
| **wowjinxy/KAR** (espejo KAR.git) | `src/kar/hvqm/HVQM4PlayerDx.c` (383 líneas, 06/2026: `readTree`, `IpicLineDec/PlaneDec`, `HVQM4InitSeqObj/BuffSize/DecodePpic`, `HVQM4DecSound*`, `Pcm16`, `Adp8x`), structs `HVQM4SeqObj`… | repo **CC0** (LICENSE); los commits del HVQM4 son de wowjinxy (no del HSD copiado de doldecomp/kar sin licencia) | referencia (y código posible, CC0) para tipos y nombres; parcial (≈ 10-12 de las 45) |
| doldecomp/gnt4 (`asm/hvqm/*.s`) | el mismo asm que ya da dtk | sin licencia | solo referencia (no aporta nada) |
| Naruto-GNT-Modding `gnt4/docs/file_formats/h4m.md` | nota del formato (lista los 4 vídeos), enlace a la patente US6714687B2 | (repo ya en PROVENANCE para el mapa) | referencia |
| **Dolphin** (sin espejo) | ejecuta el código del juego (no tiene HVQM4 propio) | GPL-2.0-or-later | **oráculo de la cadena entera**: imagen (TEV) y tiempos (5 034 frames de la escena 1), audio por volcado WAV |
| aurora (MIT) | trae THP, no HVQM4 | MIT | nada para el códec; el backend GX ya decodifica I8/IA8 (docs/f7/imagen.md) |

## 3. Opciones de diseño

**(1) Portar a C las 134 funciones (las 89 + el decodificador), validando con ppcdiff y con Tilka como oráculo.** El decodificador
trabaja en memoria de consola (`SeqObj` y el `workbuff` del `VideoState` en el montón del juego, imágenes pasado/presente en la del
reproductor): el estado del vídeo queda **todo en la RAM de consola → serializable gratis** (rollback) y determinista en Linux,
Windows y la Vita (solo enteros). Mismo patrón que F5 (C con `gmem`), ppcdiff ya sabe correr el asm con datos reales.
- Pros: coherente con el resto; nada del host entra; ppcdiff por función + oráculo de Tilka independiente (otra implementación).
- Contras: ≈ 25 KB de decodificador con bucles largos (árboles de Huffman, AOT) → arneses de ppcdiff con flujos reales.
- Coste: ≈ 17-20 h (tramos en §6). Windows: nada especial (C portable). Vita: el coste de decodificar (§3.1).

**(2) Sustituir el decodificador por Tilka/hvqm4 (LGPL) tras una capa `HVQM4*` y portar solo el reproductor (89).**
- Pros: ahorra ≈ 3-4 h (el decodificador) y su bit-exactitud ya está probada.
- Contras: su ABI «compatible» es de 32 bits y nativo (punteros en `VideoState`); en el port el `workbuff` de consola no serviría y
  el estado (árboles, `nest_data` que se construye en cada I y usan las P) viviría **en el host** → hay que serializarlo para
  rollback (o redecodificar desde el último I, ≤ 29 fotogramas); el código está «in a bit of a state», con `#ifdef` 1.3/Frogger y
  lectura por `FILE*`; licencia solo declarada en el README; y se pierde el oráculo independiente (habría que comparar con el asm).
- Coste: ≈ 14-16 h.

**(3) Sin vídeos (como SCON4).** `h4m_play` portado como `if (SCON4() || !videos) return;` y `set_system_message_type` en C: 1 h. Es lo
que ve hoy el port y lo que hace SCON4 siempre. Pros: cero riesgo. Contras: G4NJDA no es «el juego completo» (L4) y la escena 1 dura 0
frames frente a 5 034 en la consola. Cabe como **paso intermedio** (op. 1 = op. 3 + el vídeo encendible).

**Recomendación: (1), con la opción `videos` apagada por defecto** (con ella apagada, exactamente lo de hoy: 75 × 4 igual que T5.80),
después del sonido (comparte el modelo de AI DMA y la salida de audio del host) y de la tarjeta. Tilka, como **oráculo** en una
herramienta de verificación fuera del port (sin enlazarlo).

### 3.1 Qué ve el juego y determinismo
- El contenido del vídeo **no entra en la simulación**: los píxeles van a la GPU y el PCM al AI. Lo que sí ve el juego: **cuánto tiempo
  pasa** (VI, `OSGetTime`/`OSGetTick` —el script 0x61/CE lee la fecha—, frames lógicos del hilo A, filas del mando consumidas),
  el estado `GameState+0x4C/+0x50/+0xC6C/+0xC74`, el montón (asignaciones y liberaciones de pilas, 1,2 MB de texturas, `workbuff`,
  tres imágenes de 640×480×1,5, anillo de DVD), y el START del mando. Durante el vídeo el hilo A ejecuta tareas y objetos
  (`TsksExec`, `wP_RunObjectFrameFunctions`): si alguno consume azar, la duración del vídeo mueve el azar de después → **medirlo**
  (hash del estado de `get_random`/HSD_Rand antes y después, como las anclas de T7.2).
- **Reloj:** VI (alarma periódica que ya existe) y **callbacks de AI DMA cada 7,5 ms en tiempo virtual** (**303 480 ticks**: 240 × 1264,5, la AI a 32 029 Hz, medido en Dolphin en T8.19; decía 303 750 <!-- RKO (23/11/26 00:02) -->),
  **nunca** el dispositivo de audio del host: el host solo consume los búferes que el juego deja (anillo; si va lento o rápido, se
  descarta o se rellena, sin tocar el tiempo virtual). Así la duración del vídeo es una función determinista del tiempo virtual y
  debería coincidir con la consola (ancla: escena 1 = 5 034 frames en Dolphin, con margen por la latencia del DVD).
- **DVD:** el callback de `DVDReadAsyncPrio` se llama desde una alarma con una latencia fija en tiempo virtual (como el DVD-stream de
  `ai.c`), no en el acto (encadenaría todo el anillo por recursión). FTSK pasa `NULL` → nada cambia para lo de hoy.
- La decodificación cuesta 0 tiempo virtual en el port (en la consola compite por la CPU): el reproductor se sincroniza con VI/AI, así
  que solo cambiaría algo si la consola soltara fotogramas; con 640×480 I/P no parece. Riesgo bajo, se ve con el ancla.
- **Con la opción encendida, la simulación posterior es otra** (otros tiempos y quizá otro azar) que con ella apagada → los 34
  escenarios de G4NJDA **no** pueden pasar con vídeos (las tablas del mando suponen escena 1 = 0 frames y los logotipos no se saltan).
  Por eso: apagada en los oráculos (y por defecto); encendida, escenarios propios.
- Rollback (objetivo 4): con (1) todo el estado está en RAM de consola + el estado de AI/DVD del SO del port (como `StreamShim`).

### 3.2 Vita y Windows
- **Windows (MinGW-w64):** C entero y portable; la salida de audio es la de A (SDL3). Sin riesgos propios.
- **Vita:** no hay decodificador por hardware que sirva (el de la Vita es H.264; transcodificar los vídeos sería distribuir datos
  derivados del juego y perder la exactitud: descartado). Coste: Gekko (486 MHz) lo hacía en tiempo real con el juego en marcha; un A9
  a 444 MHz es de su clase, así que debería caber en los 33 ms por fotograma (2 campos de VI), con la simulación casi parada durante el
  vídeo. Pero en la Vita la simulación va ≈ 36× más lenta que en el 5800X3D (docs/f7/vita.md) y no lo he medido: **riesgo medio**. Si
  no cabe: decodificar por adelantado en otro núcleo (el resultado es el mismo y el juego lo ve en el mismo tiempo virtual) u
  optimizar los bucles calientes. Más: por fotograma, 460 KB de texturas I8+IA8 que subir y el TEV de YUV (dos texturas + colores
  constantes) que el backend vitaGL tiene que soportar; caudal de la SD ≈ 1,3 MB/s (sin problema).

## 4. Oráculos y validación
1. **Decodificador, bit a bit frente a Tilka:** herramienta de verificación (Tilka compilado nativo, fuera del port, leyendo el .h4m de
   la ISO por el FST) que da un hash por fotograma de los planos Y/U/V → tabla de referencia de los **5 670 fotogramas**; el port vuelca
   el mismo hash tras cada `HVQM4Decode*` (deshaciendo las teselas o antes de `fn_800C9DCC`). Sin extraer vídeos al repo.
2. **ppcdiff contra el asm** para las 134 funciones: las pequeñas con casos aleatorios; las del decodificador con un modo nuevo que meta
   un fotograma real (I y P de cada fichero) y compare la MEM1 escrita; `fn_800C9DCC` (teselas) y `fn_800CC97C` (volumen/fundido).
3. **Audio:** PCM por trama frente a `decode_audio` de hcs/Tilka (está en el fichero, bajo `#if 0`) o vgmstream/FFmpeg
   `adpcm_ima_hvqm4`; luego el flujo de búferes de AI DMA con hash por callback (determinista) y, a oído/espectrograma, frente al
   volcado WAV de Dolphin (receta de A).
4. **Imagen frente a Dolphin:** la puerta de T7.18 (`tools/verify/puerta.sh`) con estados nuevos anclados al **número de fotograma del
   vídeo** (`lbl_80240358+0x44`), no al frame absoluto (en Dolphin con el T-DOL `lock.hooks`): un fotograma del logotipo de Tomy, el de
   Eighting (el estado 1 de `estados.tsv` dice hoy «el logotipo de Eighting es vídeo h4m, F8»), uno I y uno P de la apertura.
5. **Tiempos:** escena 1 de G4NJDA sin mando = 5 034 frames (Dolphin) ± lo que explique la latencia del DVD; la vuelta de la demo a la
   escena 1; START en la apertura tras > 10 fotogramas y que en los logotipos no salte.
6. **Lockstep:** (a) con la opción apagada, `tools/verify/lockstep.sh` 75 × 4 **byte a byte igual a T5.80** (es la puerta de cada
   tramo); (b) con vídeos, escenarios nuevos (G4NJDA sin mando hasta pasada la segunda escena 1; con START en la apertura; el final de
   la historia) comparados entre `sin/nulo/ven` y dos ejecuciones. **El hash de la FIFO de T7.19 no ve los téxeles** (solo comandos y
   direcciones): hace falta una columna más (hash del búfer `+0x288` por fotograma mostrado, y del búfer de AI DMA).

## 5. Decisiones para el usuario
1. **¿Vídeos en G4NJDA (op. 1, ≈ 17-20 h) o como SCON4, sin vídeos (op. 3, ≈ 1 h)?** Recomiendo **op. 1**, pero **la última de F8**:
   solo afecta a G4NJDA (SCON4 nunca los pone), y necesita el AI DMA y la salida de audio de A.
2. **¿Opción `videos` apagada por defecto?** Recomiendo **sí** (la regla «una opción nueva no cambia nada si no se activa» y los 34
   escenarios de G4NJDA); encenderla en la configuración del jugador cuando esté validada (los oráculos la fijan a 0 explícitamente).
3. **¿Decodificador propio (op. 1) o el de Tilka (op. 2)?** Recomiendo **propio**: estado en RAM de consola (rollback), oráculo
   independiente, y Tilka solo con declaración en el README. Si se usa Tilka aunque sea como herramienta versionada en `tools/`, fila
   en PROVENANCE como LGPL-2.0-or-later «declarada en el README, sin fichero LICENSE».
4. **Salto con START igual que la consola** (logotipos sin saltar, apertura y final tras 10 fotogramas). Recomiendo no añadir «saltar
   logotipos»: cambiaría la simulación; si se quiere, como opción aparte.
5. **¿Cómo se llega al final de la historia para validar?** Con una partida (tarjeta, B) o con un guion largo; recomiendo una partida
   `.gci` de Dolphin cerca del final cuando la tarjeta funcione.

## 6. Tramos propuestos (≤ 3 h)
| tramo | contenido | h | depende de | usuario delante |
|---|---|---:|---|---|
| T8.v1 | SDK del vídeo: `DVDReadAsyncPrio` con callback por alarma (si cb ≠ NULL), `DVDCancel`, `DVDCheckDisk`, `VIGetNextField`, `DCFlushRangeNoSync`; `set_system_message_type`; la opción `videos` (apagada = lo de hoy); `h4m_play` con `SCON4()`. Herramienta oráculo (Tilka nativo → hashes Y/U/V de los 5 670 fotogramas). 75 × 4 igual | 3 | — (AI DMA en el tramo de A) | no |
| T8.v2 | Decodificador 1/2: bits, árboles, I-pic (`_readTree`…`IpicPlaneDec`, `MakeNest*`, `HVQM4InitDecoder/InitSeqObj/BuffSize/SetBuffer/DecodeIpic`), ≈ 20 funciones/12 KB; ppcdiff con fotogramas I reales; los 183 I bit a bit | 3 | v1 | no |
| T8.v3 | Decodificador 2/2: P/B (`MotionComp_*`, `decode_PB_cc`, `PrediAot*`, `GetMCAot*`, `MCBlockDec*`, `spread_PB_descMap`, `BpicPlaneDec`, `DecodePpic/Bpic`) + audio (9 de decsnd); los 5 670 bit a bit; PCM frente a hcs/vgmstream | 3 | v2 | no |
| T8.v4 | Reproductor 1/2: `HVQM4PlayerEx.c` (60, 9,8 KB): colas, hilo decodificador, ritmo; ppcdiff | 3 | v3 | no |
| T8.v5 | Reproductor 2/2: `movie_sub_HVQM.c` (28, 5,7 KB): anillo de DVD, callback de AI DMA, hilo de muestra, teselas, `h4m_play`. Integración: escena 1 de G4NJDA frente a Dolphin (5 034), dos ejecuciones iguales, 75 × 4 igual con la opción apagada | 3 | v4 + AI DMA y audio del host (A) | no |
| T8.v6 | Validación: estados de la puerta (Tomy, Eighting, apertura I/P) frente a Dolphin; escenarios con vídeos (sin mando con vuelta de la demo, START, final) y columna de hash de texturas/AI; mirar y escuchar los cuatro vídeos | 2-3 | v5; el final, con tarjeta (B) | **sí** (ver y oír: sincronía, START) |
| (Vita, objetivo 3) | medir la decodificación en la Vita real; si no cabe, decodificar por adelantado en otro núcleo | 1-2 | port con imagen en la Vita | sí (la Vita) |
Total ≈ 17-20 h (6-7 tramos), con agentes y revisor como en F5 quizá menos.

## 7. Riesgos y lo que no he podido averiguar
- **Dependencia de A:** `AIInitDMA/AIStartDMA/AIRegisterDMACallback` y el modelo de AI DMA en tiempo virtual tienen que ser comunes a
  MusyX y al vídeo (aviso dejado en AVISOS.md). Si A modela AI de otra forma, el vídeo se adapta.
- **El ritmo exacto del reproductor** (cómo combina `VIGetNextField`, VI y el contador de AI para escoger el fotograma; el 29,97 frente
  a 30 fps de Tomy) no lo he desmontado entero: se ve al portar `fn_800CBCF8`/`fn_800CB5D0`. La cifra de 5 034 frames de Dolphin
  incluye la latencia del DVD emulado; el port lee al instante → diferencia esperable de unos frames.
- **¿El hilo A consume azar durante el vídeo?** Sin medir (necesita el vídeo funcionando). Solo importa con la opción encendida.
- **Montón:** el vídeo pide ≈ 1,2 MB + 3 × 460 KB + `workbuff` + anillo de DVD del montón del juego y del de OS; en la consola cabe; en
  el port hay que comprobar que `F_LoadMalloc`/`OSAllocFromHeap` tienen el mismo sitio (con la opción encendida, el hash de montón
  —columna 7— cambia, como es lógico).
- **Vita:** coste de decodificar sin medir (no he ejecutado código de fuera, regla del tramo); TEV de YUV con dos texturas en vitaGL.
- **Licencia de Tilka:** solo el README («LGPLv2 or later»), sin LICENSE ni cabeceras; parte del código es de hcs (MIT). Para usarlo
  como oráculo basta; como código del port, mejor no (op. 1).
- No hay ningún .h4m en otros formatos ni otros ficheros con firma HVQM4; no hay fotogramas B (la ruta B del decodificador se porta pero
  no la ejercita ningún dato del juego: validarla solo con ppcdiff).
- `story_ending` en el C del port llama a `h4m_play` sin `SCON4()`: el `h4m_play` portado debe empezar con `if (SCON4()) return;`
  (equivale al `blr` de SCON4) y conservar `GameState+0x4C/+0x50` como hoy.

## 8. T8.19: el SDK del vídeo y la referencia de los fotogramas
<!-- RKO (23/11/26 00:11) — T8.19 (orq): lo hecho en T8.19 (A disco, B VI/opción/h4m_play, C Tilka, D Dolphin; R apto) -->
### 8.1 La referencia: Tilka = el decodificador del juego
- **El oráculo** (`tools/hvqm4/`: `oraculo.c`, `construir.sh`, `oraculo.sh`): Tilka/hvqm4 (0970075) compilado nativo **fuera del port**
  (extraído en `build/`, incluido al compilar; nada suyo en el repo), lee los 4 `.h4m` de la ISO por el FST en memoria. Deja en
  **`build/hvqm4_ref/`** (referencia, no se versiona) `fotogramas.tsv` (5670 filas: fichero, índice, tipo, sha1 y FNV-1a de 32 bits por
  palabras big-endian de los planos Y 640×480, U y V 320×240 del búfer `present`) y `audio.tsv` (sha1 del PCM por trama). Se regenera en ≈ 20 s.
- **Cifras**: 5670 = **190 I** + 5480 P (el «183 I» de T8.0 era una suma mal hecha). Solo 5500 tríos de hash distintos (fotogramas fijos
  repetidos): se casa por (fichero, índice), no por hash. Determinista en dos ejecuciones, gcc/clang, 64/32 bits.
- **Audio**: Tilka/hcs y FFmpeg `adpcm_ima_hvqm4` dan el mismo PCM en las 11 926 144 muestras.
- **Frente al juego** (D, `tools/oracle/video_dolphin.sh`, `tools/tdol/video.hooks`): el propio juego en el Dolphin nogui 2606 calcula el
  FNV de cada plano en un gancho a mitad de función justo tras `bl HVQM4DecodeIpic` (0x800CB9A4) y `bl HVQM4DecodePpic` (0x800CB9E0):
  **los 5670 fotogramas, iguales a Tilka** (Tomy 182, 8ing 90, apertura 2190, final 3208; el final con un gancho que cambia
  `h4m_play(1,…)` por `(2,…)`). R lo repitió: idéntico. Referencias de Dolphin en `build/dolphin_video/`.
### 8.2 Los tiempos del vídeo en Dolphin
- Escena 1 = **5034 frames** (dos ejecuciones). Primer fotograma 60 / 24 / 57 campos de VI tras `h4m_play` (Tomy / 8ing / apertura); un
  fotograma cada 2 campos, ninguno saltado.
- **AI DMA del vídeo: un callback cada 303 480 ticks** (240 × 1264,5, 32 029 Hz), también durante 8ing (mudo: ceros).
- **La lectura del disco no tiene latencia fija** (Dolphin modela la lectura adelantada de la unidad): 1.ª lectura de cada fichero 4,5-4,9 M
  ticks, llenado del anillo ≈ 1,2 M, régimen 146 586 (p50). Con una cifra fija la escena 1 saldría ≈ 130-140 frames más corta.
### 8.3 El SDK en el port (sin cambiar la simulación)
- **`port/src/os/dvd.c` (A)**: `DVDReadAsyncPrio` con callback como el SDK (4 colas de prioridad, estados 2 → 1 → 0), el callback desde una
  OSAlarm en tiempo virtual y nunca recursivo; **un modelo de la unidad ajustado a las medidas de D** (búsqueda 3,6 M si no es contigua,
  12,07 ticks/B, fin = máx(26 113 + 1,22552·n, la hora en que la unidad tiene el bloque): régimen a ±20 ticks, el resto ≤ 0,31 M). Estado en
  `GOS_STATE+0x580..0x5EF`. `DVDCancel`/`DVDCancelAsync`, `DVDGetCommandBlockStatus`, `DVDGetDriveStatus` y `DVDClose` de verdad. **Con
  callback NULL (FTSK, lo único que corre hoy: 93 llamadas, ninguna con callback) exactamente lo de antes.** Prueba nueva `test_dvd`.
- **B**: `VIGetNextField` desde el asm (la paridad del primer campo es una decisión documentada: **contrastar con Dolphin en T8.22**);
  `DCFlushRangeNoSync` vale como estaba; `set_system_message_type` en C (ppcdiff 0 DISTINTOS, 34/34, 20/20 mutaciones);
  **`SCON4_VIDEOS`** (`os/videos.c`), **apagada por defecto en todo**, también con ventana; **`h4m_play`** en el C del port empieza con
  `if (SCON4() || !gos_videos()) return;` y, encendida, sigue siendo el stub UNIMPL hasta el reproductor (T8.22-T8.23).
- Las regresiones de 75 llevan ahora `h4m_play` en `--unimpl-portadas` (apagada y encendida).

## 9. T8.20: el decodificador, 1/2 (los fotogramas I)
<!-- RKO (23/11/26 09:10) — T8.20 (orq): lo hecho en T8.20 (A bits y árboles, B nidos y AOT, C contrato e I, D modo de ppcdiff y comprobación; R apto) -->
- **21 de las 45 funciones de `hvqm4/` en C del port** (`port/src/hvqm4/`, el TU del DOL partido en tres; estado en la RAM de consola por gmem,
  solo enteros, sin nada del host en memoria de consola): **A** `dec_bits.c` (`getBit`, `getByte`, `_readTree`, `readTree`,
  `Ipic_BasisNumDec`, `IpicDcvDec`), **B** `dec_aot.c` (`MakeNest`, `MakeNestMinMax`, `WeightImBlock`, `IntraAotBlock`, `GetAotSum`,
  `GetAotBasis`, `GetAot1`), **C** `dec_ipic.c` (`IpicBlockDec`, `IpicLineDec`, `IpicPlaneDec`, `HVQM4InitDecoder`, `HVQM4InitSeqObj`,
  `HVQM4BuffSize`, `HVQM4SetBuffer`, `HVQM4DecodeIpic`) y el contrato `port/include/hvqm4/hvqm4_port.h`.
- **El `VideoState` de GNT4 mide 0x81A0**, no el 0x6CD8 de otras 1.5: lleva tres mapas de nido de 70×38 (`nido` 0x6261, `nido_min` 0x6CC5,
  `nido_max` 0x7729, los dos últimos de `MakeNestMinMax`, que Tilka no tiene). `decodeHuff` no existe en el DOL (en línea en cada llamador).
- **ppcdiff 0 DISTINTOS** (`--strict-nan`) en las 21: aleatorio, y con **flujos reales** con el modo nuevo **`--mode hvqm4`** (D): el asm del
  juego prepara `SeqObj`/`workbuff`/búferes como el reproductor con un fotograma I de la ISO y la función se para en su entrada
  (`--mode-opt fich=…`, `i=primero|mitad|ultimo|todos|K`, `paradas=`, `todos`, `volcar=`). `HVQM4DecodeIpic` en los 190 I, `IpicPlaneDec`
  en 570 planos. Mutaciones: A 51/51, B 47/47, C 76/79 (3 equivalentes).
- **El asm del juego da los 190 I iguales a `build/hvqm4_ref`** cada uno desde un `SetBuffer` limpio: los I no dependen de las P.
- **`scon4-core video comprobar ISO`** (`port/src/core/video_herr.c`): el C del port decodifica los 190 I en la RAM de consola → **190/190
  iguales** (sha1 y FNV de Y/U/V), también `--seguido` (sobre el mismo estado) y en una build de 32 bits (R, i686); 1 s. `--volcar` y
  `--asm-volcado` localizan el primer bloque distinto. Prueba ctest `video_comprobar` (un I por fichero; se salta sin la ISO).
- **El flujo puede ir sin alinear** (el fotograma no empieza alineado y `lwz` de Gekko lo admite): la palabra nueva de `getBit`/`decodeHuff`
  (`hvqm4_bit`, una sola copia en el contrato) y de `getByte` se lee byte a byte (ppcdiff repetido con flujos reales: 0 DISTINTOS; con UBSan, los 190 I limpios); con un `gu32` sin alinear UBSan paraba `check.sh`.
- `_readTree` con tope de profundidad 0x400 (ver los pendientes de la ADR). Nada cambia con `SCON4_VIDEOS` apagada: nadie llama al decodificador.

## 10. T8.21: el decodificador, 2/2 (los fotogramas P y el audio)
<!-- RKO (23/11/26 11:11) — T8.21 (orq): lo hecho en T8.21 (A compensación de movimiento, B AOT con movimiento, C planos P/B y contrato, D modo con P y los 5670, E audio; R) -->
- **Las 45 de `hvqm4/` en C del port**: las 15 que faltaban de `hvqm4dec.c` y las 9 de `decsnd/`. **A** `dec_mc.c` (`_MotionComp_00/10/01/11`,
  `decode_PB_cc`, `spread_PB_descMap`), **B** `dec_pbaot.c` (`PrediAotBlock`, `GetMCAotSum`, `GetMCAotBasis`, `GetMCAot1`, `MCBlockDecMCNest`,
  `MCBlockDecDCNest`), **C** `dec_pb.c` (`BpicPlaneDec`, `HVQM4DecodePpic` = `Bpic` con futura = present, `HVQM4DecodeBpic`) y el contrato
  (`HVQM4MCPlane`, 0x34, local del host como la StackState), **E** `decsnd.c` (`HVQM4DecSound*`, `Adpcm/Pcm16Ch1/Ch2`, `Adp8xCh2`). En el port
  las `_MotionComp_xx` se llaman `guest__MotionComp_xx` (`gnames.h`).
- **ppcdiff 0 DISTINTOS** (`--strict-nan`) en las 24, con flujos reales: el modo `--mode hvqm4` (D) decodifica con el asm desde el I anterior
  hasta el P pedido (`p=`, `idx=`, `todos=seguido`) con las tres imágenes del reproductor (pasada, presente, futura); `--mode-opt audio` (E) da
  tramas de audio reales. Mutaciones: A 47/47, B 62/62, C 46/46, E 95 (+3 equivalentes).
- **El asm del juego en orden da los 5670 fotogramas y las 5580 tramas iguales a la referencia** (oráculo del modo).
- **`scon4-core video comprobar`**: el C del port, en orden, **5670/5670 fotogramas iguales** en 22 s (`--solo-i` repite los 190 I; `--uno`, un
  GOP por fichero, es la prueba ctest). **`scon4-core video audio`** (`port/src/core/video_audio.c`): **5580/5580 tramas iguales a `audio.tsv`**
  en 0,5 s (prueba ctest `video_audio`). Los dos, también con UBSan sin un «runtime error».
- **Canales**: L = +2 del par (nibble alto, primer estado), R = +0 (el AI pone la derecha primero); los WAV de la referencia van cruzados.

## 11. T8.22: el reproductor, 1/2 (colas, hilo decodificador, ritmo y el anillo de DVD)
<!-- RKO (23/11/26 16:10) — T8.22 (orq): lo hecho en T8.22 (A colas, B hilo decodificador, C TU/contrato/ritmo, D anillo de DVD y extremo a extremo; R) -->
- **El TU `src/game/HVQM4PlayerEx.c`** (C): el asm de las 60 para mwcc (`tools/gen_asm_tu.py`) y el C del port en el `#else`;
  `configure.py` con `Object(MatchingFor("G4NJDA"), …)` (SG4JDA enlaza el asm: SCON4 pone un `blr` en `h4m_play`). Los dos DOL, idénticos.
  **El contrato** en `include/game/hvqm4player.h` (en `include/` para que lo vean el C de `src/` y check.sh): `HVQM4Player` (0x460), las dos
  colas (PCM: libre/llena; fotogramas: anillo doble y cola de mostrar), `H4Imagen` (0x14 ×3), el bloque de 0x2638 de `h4m_play`, las firmas.
  `h4m_play` pasa a este TU; su cuerpo está portado pero detrás de `H4M_PLAY_ENTERO` = 0 (T8.23 lo pone a 1): apagada, lo de siempre.
- **Las 71 con C del port y ppcdiff 0 DISTINTOS** (`--strict-nan`): **A** 39 (colas con `OSDisableInterrupts`, memoria por
  `lbl_802769A0/A4` con GFNCALL, accesores; mundos llena/vacía/vuelta), **B** 14 (`fn_800CAC08` abrir, `fn_800CB120` el hilo, `fn_800CB8CC`
  I/P/B, el audio a la cola…; un mundo coherente del reproductor), **C** 7 (`fn_800C9DCC` teselas, `fn_800CBCF8` el ritmo con
  `VIGetNextField`, `h4m_play`, el bucle del juego `fn_800CC1B8`, `fn_800CC298/2E8/344`), **D** 11 del anillo de DVD de `movie_sub_HVQM.c`
  (adelantadas de T8.23; `--outstub NOMBRE:ARG+OFF:VAL` en ppcdiff para que terminen los sondeos). Mutaciones: A 91/91, B 57/59, C 51/52,
  D 48/52 (las no detectadas, explicadas: equivalentes o ramas inalcanzables con stubs).
- **`scon4-core video reproductor ISO`** (D, `port/src/core/video_repro.c`): el reproductor del port sobre los hilos, el VI, el disco y la
  AI DMA del SO emulado, con la herramienta haciendo de llamador de T8.23 (el asm de `h4m_load_`, `fn_800CCC20`, `fn_800CC97C`… como guion):
  **5670/5670 fotogramas mostrados = `fotogramas.tsv` y 5580/5580 tramas de la cola de PCM = `audio.tsv`**, también con UBSan y en i686
  (R). Prueba ctest `video_reproductor` (`--uno`, 30 fotogramas de Tomy, 0,8 s).
- **Calendario frente a Dolphin** (campos desde la 1.ª lectura): apertura **47 = 47, igual campo a campo**; 8ing 10 frente a 14 (intervalos y
  paridad iguales): el port no gasta tiempo virtual decodificando y Dolphin ≈ 230 k ticks por P (`vid_t1.txt`), ≈ 3,3 M en los 13 primeros;
  Tomy 49 frente a 50: el modelo de la unidad llega 0,30 M ticks antes y cruza un retrace (Tomy no se sincroniza por campo: la paridad la da
  el arranque); ending 52 (sin medida). **La paridad de `VIGetNextField`, confirmada** (pendiente de T8.19). La orden completa sale con 1
  mientras el calendario no sea igual.
- **El SO** (`port/src/os/gos.c`): el estado de interrupciones era uno global; un hilo adelantado en una espera activa volvía con las de otro
  (deshabilitadas) y el tiempo virtual se paraba. Ahora cada hilo vuelve con el suyo, como `OSLoadContext` (parche de R: simétrico, 0 o 1).
  Sin vídeos el juego tiene un solo hilo y estas líneas no se ejecutan: las dos regresiones, iguales.
- **`spread_PB_descMap`** con mcproc/mctype vacíos (B): en la consola heredaría r26 = SeqObj, r27 = fotograma, r28 = present y r25 = la
  posición del GOP anterior (`fn_800CB120`, 0x800CB1A8); con mcproc vacío la consola seguiría y con mctype vacío leería la dirección 0. Ningún
  flujo de la ISO llega: se queda el 0 documentado.


## 12. T8.23: el reproductor, 2/2 (movie_sub, `h4m_play` encendido, el tiempo y la escena 1)
<!-- RKO (23/11/26 19:44) — T8.23 (orq): lo hecho en T8.23 (A muestra, audio e imagen; B la máquina de estados y la escena 1; C el tiempo; R) -->
- **Las 17 que faltaban de `movie_sub_HVQM.c`**, en el `#else` (un bloque por agente), con ppcdiff 0 DISTINTOS (`--strict-nan`):
  **A** `fn_800CC97C` (callback de AI DMA: estado 1 o ≥ 3, 240 pares de s16 de la cola de PCM × volumen `lbl_80277270` / 1000 con signo, el
  fundido, ceros si no hay, triple búfer, DCFlushRange, AIInitDMA; el par tal cual, +0 derecha y +2 izquierda), `fn_800CCBAC`, `fn_800CCC20`
  (el hilo de muestra), `fn_800CC714` (la tarea que pinta la imagen), `fn_800CCD04/D40/D50`; **B** `h4m_load_(nombre, movie)` (volumen 0 o
  1000; devuelve 0/1), `fn_800CD17C` (hilos y memoria), `fn_800CCDB0` (parar), `fn_800CD0AC`, `fn_800CC43C` (START, decisión 17), las esperas
  con alarma `fn_800CC550/5EC/614/698` (ticks = ms · bus/4/1000 en 32 bits) y `fn_800CC884` (estados de error de la unidad → mensajes del
  sistema). `HvqMovie` (`lbl_80240358`, 0x15B0) en el bloque A. Los accesores `fn_800CC518/52C` de T5.39 leían la mitad alta: corregidos.
- **`H4M_PLAY_ENTERO` = 1.** `SCON4_VIDEOS=1` exige `SCON4_SONIDO=1` (la AI DMA virtual solo existe con el sonido; sin ella el vídeo no
  acaba): `scon4-core` sale con 2 si falta.
- **El tiempo** (decisiones del usuario, 23/11/26), solo con los vídeos encendidos:
  - **Coste fijo de decodificar** en `fn_800CB8CC` con `gos_gastar` (nueva en `gos.c`: el hilo actual gasta tiempo virtual, alarmas e hilos de
    más prioridad entran; no hace nada fuera de `gos_run_main`, así que ppcdiff no la ve): I = 547 306, P = 232 823 (medianas de los intervalos
    limpios `VID DI/DP` de `vid_t1.txt`) menos los busy ticks que el port ya cobra en ese tramo (6 y 7 × 1024).
  - **La fase de abrir:** 99 421 ticks al principio de `h4m_load_` (retrace → 1.ª lectura en Dolphin: 102 469 / 102 493 / 107 465; en el port
    3 072). El calendario depende de la fase de la 1.ª lectura frente a la rejilla de retraces, no solo de la latencia.
  - **El modelo de la unidad** (`dvd.c`, solo lecturas con callback): bloques de 32 KiB, lectura adelantada de 1 MiB y la 1.ª lectura de cada
    fichero medida; error medio frente a las 479 de `dvd.tsv` **60 ticks (antes 20 867), máximo 7 040 (antes 308 623)**. `DvdLect` = 0x80 B
    (`GOS_STATE+0x580..0x5FF`). El comportamiento, leído en Dolphin (PROVENANCE); las constantes, ajustadas a las medidas.
- **`scon4-core video reproductor ISO`** llama ya a las funciones reales (la herramienta solo hace de hilos A/B del juego, sin mando ni START, y
  abre en un `retraceCount` impar como Dolphin): **sale con 0**; 5670/5670 y 5580/5580; **Tomy 50 y apertura 47 campos iguales a Dolphin, también
  en paridad**; **8ing 15 frente a 14**, diferencia conocida (`VR_CONOCIDA`): el P global es mayor que el de 8ing (227 899). También UBSan e i686.
- **El juego entero con vídeos** (G4NJDA sin mando, `SCON4_VIDEOS=1 SCON4_SONIDO=1`): **escena 1 de f = 73 a f = 5107 = 5034 frames, igual que
  Dolphin**; dos ejecuciones, `sin`/`nulo`/`ven` e i686 iguales byte a byte.
- **Columna `SCON4_PAD_VIDEO=1`** (`pad.c`, la última de `SCON4_PAD_LOG`): «I/HI/A/HA» = fotogramas mostrados desde la fila anterior y FNV-1a 64
  de sus teselas (`+0x288`), búferes entregados a AIInitDMA y FNV-1a 64 de sus 0x3C0 B. Escena 1: 2462 fotogramas, 10 960 búferes. Sin la
  variable, el log de siempre byte a byte; `lockstep.sh` la quita del entorno (y `SCON4_VIDEOS`).
- **R:** apto; tres parches: la herramienta registra un callback de AI «de antes» que no hace nada (sin MusyX quedaba el del vídeo y el hito
  `al_listo` de `-v` salía falso), `fn_800CC884` sin desborde con signo, y la procedencia en `dvd.c`.

## 13. T8.24: los vídeos, validados (frente a Dolphin y con el usuario)
<!-- RKO (23/11/26 23:02) — T8.24 (orq): lo hecho en T8.24 (A imagen y columna, B escenarios, C el final y el coste, D el sonido y la regla; R; la sesión) -->
- **El sonido (D).** Con `SCON4_VIDEOS=1` los vídeos eran mudos en la salida del host: `salida.c` mezclaba la música (DTK) y los efectos de
  MusyX rehechos desde las fotos de la DSP, y nada leía lo que la AI DMA reproduce desde la RAM, que es donde el vídeo pone su PCM (T8.23 lo
  validó en los búferes, no en lo que suena). Ahora `ai.c` llama al gancho del host `gos_ai_dma_gancho` al empezar cada bloque (NULL en
  lockstep y ctest) y `salida.c`, si el bloque no es de MusyX, copia sus 240 pares (+0 R, +2 L) a una cola sin pérdidas con el número de
  secuencia común; `efectos.c` (`AuFxAi`) lo pasa por el mismo FIR 2 → 3 y lo coloca en su hora (0,5 ms tarde, el retardo del FIR). Al entrar
  en el vídeo se tiran los efectos ya colocados; al salir, el último búfer suena entero. Ganancia 1,0 en el WAV; en SDL, solo «general».
  **Frente al volcado `dsp` de Dolphin:** Tomy corr 1,00000 (−0,000 dB), apertura 0,99988 (−0,003 dB), 8ing ceros en los dos; 10 225 bloques
  iguales bit a bit a 32 kHz. La simulación no cambia (`.frames` y los WAV de `escuchar.sh` sin vídeos, byte a byte).
- **La imagen (A).** Estados nuevos de la puerta anclados al fotograma del vídeo (`mem=0x8024039C,N`): `v-tomy` (100), `v-8ing` (45),
  `v-ai` (apertura 601, I) y `v-ap` (1215, P): Dolphin PASA 4/4 (SSIM 0,9986-0,9998), golden IGUAL 4/4; referencias en
  `build/ref_videos/imagen` (`REF=build/ref_videos/imagen` para la puerta). El estado 1 (título): con vídeos, la misma imagen; el +158 es la
  carga del título en Dolphin. **La imagen del vídeo va un frame lógico por delante de Dolphin** (el port lee la textura al cerrar el frame):
  no se nota; el usuario decide dejarlo.
- **La columna frente a Dolphin (A).** `tools/tdol/video_hash.py` (con su prueba: un intérprete PowerPC ejecuta los stubs frente al FNV de
  Python) calcula en Dolphin el mismo FNV-1a 64 que `SCON4_PAD_VIDEO`; `tools/verify/video_columna.py` compara: **escena 1, los 2462
  fotogramas y los 10 960 búferes iguales en orden y valor**; Dolphin añade 3 búferes a cero al parar (un campo después). El gancho de los
  fotogramas cuesta ~3,8 M instrucciones por fotograma (alarga el vídeo ×1,5): los fotogramas y el audio salen de ejecuciones distintas.
- **Los escenarios (B).** `tools/pad/videos_g4_{demo,start_logos,start_temprano,start_salta}.pad` (anclados al contador de fotogramas del
  vídeo, semilla 0x12345678), `tools/verify/videos_ref.sh` → `build/ref_videos`, y **`tools/verify/lockstep.sh --videos`**: 4/4 IGUAL en
  sin0/sin/nulo/ven (y en i686). Frente a Dolphin: 1.ª escena 1 5034 = 5034; START en los logotipos y en el fotograma 5: no salta (5034);
  START en el 30: salta (título a START+28; Dolphin +30: la CPU de la parada); la demo: combate 1804 = 1804 (el título y la carga, más largos en
  Dolphin por el disco); **2.ª escena 1 5034 frente a 5039** tras el arreglo de la caché (antes 5013).
- **El final (C).** Solo se llega ganando el último combate de la historia (el combate contra la CPU no sale igual que en Dolphin): un gancho
  igual en los dos lados (`tools/tdol/final_patch.py`, `tools/verify/final_port.sh` con gdb) cambia `h4m_play(1,0,0)` de la escena 1 por
  `(2,0,0)`. Con `b` = 1 se cuelga en los dos (la cámara y el destino los prepara el fin de partida): el fundido de salida, sin medir. Los 3208
  fotogramas, iguales a Dolphin; START con el contador a 10 no salta, a 11 sí.
- **El coste según el fotograma (decisión del usuario).** Con el coste fijo, el final duraba ≈ 6 s menos que en Dolphin (los P del final son
  caros). Medido limpio (solo `alinear.hooks`): coste = a + Σ cᵢ·tamañoᵢ de los 17 flujos que la cabecera del P ya da (`h4_coste`, enteros
  ×2⁸; R² 0,9985, error medio 13 k, validación cruzada 17 k), I = 544 491 + 12,217 ticks por byte. **El final con gancho: 7404 frente a 7396**;
  Tomy 50 y apertura 47 iguales; escena 1 5034. Cobrar también la copia del hilo de muestra (~55 k) **empeoraba** (7558): no se queda.
- **La caché de la unidad.** Una lectura sin callback (las de FTSK) invalida la lectura adelantada (`v_fin` = 0): `Tomy.h4m` empieza donde
  acaba `opening.h4m` y el modelo creía tener su principio tras el título y la demo. Sin vídeos, nunca escribe nada.
- **La sesión con el usuario** (`build/t824/orq/kit/`): bien. **Vídeos encendidos por defecto con la ventana visible** (`gos_videos_arranque`,
  como el sonido): sin ventana, con `SCON4_VENTANA_OCULTA=1` y en las pruebas, apagados; `SCON4_VIDEOS=0` apaga y `=1` exige el sonido.
- **R:** apto, sin parches (repitió dos estados, el hash a mano de un fotograma, `--videos` en i686 y el ajuste del coste con los datos de C).
