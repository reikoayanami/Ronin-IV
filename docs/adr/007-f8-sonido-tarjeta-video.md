<!-- RKO (15/11/26 15:44) — T8.4 hecho (el CARD del SDK y la tarjeta virtual; docs/f8/card.md); siguiente T8.5 -->
<!-- RKO (15/11/26 11:39) — T8.3 hecho (la música suena; escuchada con el usuario; 75×4 IGUAL); siguiente T8.4 -->
<!-- RKO (14/11/26 18:29) — T8.2 hecho (la música que acaba; 75×4 IGUAL); siguiente T8.3 -->
<!-- RKO (14/11/26 15:04) — T8.1 hecho (la base del audio: SCON4_SONIDO, AI y ARAM; 75×4 IGUAL) y sus pendientes; siguiente T8.2 -->
<!-- RKO (14/11/26 08:24) — T8.0: ADR 007, el diseño y el plan de F8 (sonido, tarjeta de memoria y vídeos), con las decisiones del usuario -->
# ADR 007 · F8: sonido, tarjeta de memoria y vídeos

Estado: **aceptada** el 14/11/26 (T8.0). Informes completos del inventario, con cifras, direcciones y fuentes, en
`docs/f8/sonido.md`, `docs/f8/tarjeta.md` y `docs/f8/video.md` (3 agentes de solo lectura; datos de trabajo en `build/t80/`).

## Contexto

Con F5, F6 y F7 cerradas (L0-L3), el juego entero corre en directo en Linux con imagen, mando y visor, y los 75 escenarios de T5.80
salen iguales frame a frame con y sin imagen. **Falta L4, el juego completo: F8.** Hoy el port no suena (los shims de MusyX dicen que
cada efecto ha acabado en cuanto empieza; el AI y el DVD-stream del DTK son mudos y una pista nunca acaba), la tarjeta de memoria es
una «bomba» nula (`fn_80089244` en stub: cada operación «acaba» sin tarjeta) y los vídeos no existen (`h4m_play` en stub). Quedan sin C
propio exactamente las 235 funciones del juego que tocan la tarjeta y el vídeo (decisión del usuario del 29/10/26, docs/f5_cierre.md).

### Lo que dice el inventario (T8.0)

| | Sonido | Tarjeta | Vídeo |
|---|---|---|---|
| Lo que usa el juego | 15 funciones de la API de MusyX, **todas de efectos** (ni secuencias, ni streams de MusyX, ni 3D); **la música va entera por DTK** | 22 funciones de CARD; sondea `CARDGetResultCode` cada frame; máquina de 25 estados | 4 `.h4m` (183 MB, mismo sha1 en las dos ISO), HVQM4 1.5, 640×480, ~30 fps, solo I y P; audio IMA ADPCM estéreo a 32 kHz |
| Datos | 98 bancos en G4NJDA y 102 en SG4JDA: 4353 efectos, 2520 muestras DSP-ADPCM (32,9 MB); 110 pistas ADP a 48 kHz (957 MB, ≈ 4,8 h) | partida de 2 bloques: `NARUTO4_DATA_sys` (G4NJ) y `SNARUTO4_DATA_sys` (SG4J), 0x166C B con suma propia; **una versión no lee la de la otra** | Tomy 6,1 s, 8ing 3 s (mudo), apertura 73 s, final de la historia 107 s |
| Código sin C propio | MusyX: 306 funciones (116 KB) de 328; 21/26 TU casan en libs/musyx (AxioDL, MIT); faltan 5 (seq, synthmacros, synth_adsr, reverb, hw_volconv) | 146 del juego (34 KB) + CARD del SDK: 88 funciones (27 KB), de las que tp (CC0) casa 13/15 TU al 100 % | **134**: las 89 del reproductor + el decodificador de Hudson aparte (`hvqm4/`, 45 funciones, 25 KB); todo enteros |
| Quién lo alcanza | todo el juego | arranque (siempre), ロード/セーブ, autoguardado tras cada combate | **solo G4NJDA**: SCON4 pone `h4m_play` a `blr`; arranque (Tomy, 8ing, apertura; se repite al volver la demo) y `story_ending` |
| Hallazgos | lo que ve el juego (fin de muestra, envolvente) lo calcula la CPU; **la DSP solo produce audio**; `ARAlloc` es un stub que devuelve 0 (la ARAM de SLIB empezaría en 0 y MusyX la pisaría) | las 7 de `code_801d5ed8.c` no son de la tarjeta (primitivas de depuración, bandera 0x40 de la partida); el juego recorre el directorio entero (bonificación por partida de GNT3) | el audio del vídeo va por **AI DMA directo**, la misma pieza que MusyX; la conversión YUV→RGB la hace el TEV por la ruta 2D que ya tiene C |

## Decisiones del usuario (14/11/26)

| Pregunta | Decisión |
|---|---|
| Modelo del sonido | **B · fiel:** el C de MusyX portado en la simulación (estado en RAM de consola, tic de AI DMA en tiempo virtual, validado con ppcdiff contra el asm); la DSP solo en el host como mezclador; salida SDL3. El juego ve las voces vivas como en la consola |
| Vídeos | **Portar todo, al final de F8:** las 134 funciones en C del port; Tilka/hvqm4 solo como oráculo fuera del port; opción `videos` apagada hasta validarla |
| Orden de F8 | **Música (DTK) → tarjeta → MusyX → vídeo** |
| Valores por defecto | **Encendidas al jugar** (ventana visible: sonido y tarjeta; vídeos cuando estén validados). En pruebas y referencias, todo apagado, más pasadas propias «con sonido / tarjeta / vídeos» |
| Partidas | **Carpeta GCI** en `$XDG_DATA_HOME/scon4/tarjeta/A/` (Windows `%APPDATA%\scon4\tarjeta\A\`, Vita `ux0:data/scon4/tarjeta/A/`), un `.gci` por partida, compatible con la carpeta GCI de Dolphin; `.raw` opcional |
| Bucle de la música | **Fiel por defecto** (el hueco de <!-- RKO (14/11/26 16:30) -->1 a 2 s (medido en T8.2; antes «hasta ~1 s») de la consola al re-preparar la pista) **y una opción «sin hueco»** en el menú (solo cambia lo que suena, no la simulación) |
| 「本体メモリーカード画面へ」 (`OSResetSystem`) | **Volver al arranque** dentro del port, sin cerrar la ventana |
| Extras de la tarjeta | **Los tres:** `scon4-core tarjeta convertir` G4NJDA ↔ SCON4; portar las 7 de depuración de `code_801d5ed8.c` (el juego al 100 %); tarjeta de 251 bloques en la Vita (2043 en PC, como Dolphin) |

## Decisiones técnicas (recomendaciones adoptadas; se pueden revisar)

### Comunes
1. **Tres interruptores** al arrancar, nunca a mitad: `SCON4_SONIDO`, `SCON4_TARJETA` y `SCON4_VIDEOS` (y su sitio en el menú del
   port). **Apagado = exactamente lo de hoy:** los shims de MusyX, la bomba nula de la tarjeta y `h4m_play` vacío. El lockstep 75 × 4
   apagado sigue IGUAL a T5.80 en cada tramo.
2. **Encendido cambia lo que ve el juego, como en la consola**, y tiene sus propias referencias (generadas por el port y comprobadas
   frente a Dolphin). Encendido tiene que salir igual con y sin dispositivo de audio, con y sin ventana, y en Linux y Windows: nada del
   host entra.
3. **Tiempo virtual siempre.** El ritmo lo marcan VI y el limitador; ni el reloj de pared ni el dispositivo de audio entran en la
   simulación. Si el audio del host se queda corto, silencio, nunca esperar al dispositivo.
4. **AI DMA virtual común** al sonido y al vídeo (`AIInitDMA`, `AIStartDMA`, `AIRegisterDMACallback`): una OSAlarm por búfer en tiempo
   virtual, como el DVD-stream de `ai.c`; la salida del host sabe si el búfer lo llena el mezclador (MusyX) o la RAM (vídeo).
5. **Frecuencias reales de la AI**, como Dolphin: 32 029 Hz (54 MHz/1686) y 48 043 Hz (54 MHz/1124); confirmarlas en el código de
   Dolphin en T8.1. La cuenta del AI-stream decide cuándo acaba una pista.
6. **Estado serializable** (rollback): el del AI y el DVD-stream pasa de estáticas del host a `GOS_STATE`; el de MusyX, el DTK y el vídeo
   vive en la RAM de consola; el de la tarjeta, en la RAM de consola más la imagen del host (con diario o tarjeta de sesión cuando llegue
   el rollback).

### Sonido
7. **Frontera en el buzón de la DSP:** `salStartDsp(cmdList)` no ejecuta la DSP; copia la lista de órdenes y los PB (≈ 11 KB por tic)
   a una **cola numerada** que lee un hilo del host. Ese hilo nunca escribe en la RAM de consola. Los callbacks auxiliares (reverb HI,
   eco) se ejecutan en el host con sus parámetros de la copia; en la simulación, los búferes que escribiría la DSP quedan a cero
   (documentado: es la única parte de la RAM que difiere de la consola).
8. **MusyX en C del port** desde libs/musyx (MIT) y el asm donde no casa, con `DISC_STRUCT`, punteros de consola y `ppcfp.h`; un modo
   dirigido «musyx» de ppcdiff. El **backend de PC de AxioDL** (hw_pc_*.c, SDL3, MIT) del espejo es referencia del mezclador, no se
   enlaza.
9. **Renderizador AX en el host:** ADPCM exacto, remuestreo polifase de 4 taps con **tabla propia** (la ROM de coeficientes de la DSP
   no se usa; lineal en la Vita si hace falta), envolvente, mezcla L/R/S y aux A/B, rampas por ms. Latencia de 40-60 ms.
10. **DTK:** la posición avanza en tiempo virtual, el DVD-stream conoce la longitud de cada pista y responde «ya no suena» al pasar el
    final, así que el DTK pasa de pista, para o repite como en la consola. El decodificador ADP del host lee la ISO.
11. **ARAM fiel con el sonido encendido** (`ARInit`/`ARAlloc` como la consola: 0x4000 / 0x604000 / 0x704000); apagado, `ARAlloc` sigue
    devolviendo 0 (lo de hoy). Es lo primero que se hace (T8.1): con MusyX real y ARAM a 0, las muestras pisarían la caché de SLIB.

### Tarjeta
12. **Opción C del inventario:** las capas de CARD de tp (CC0) en C del port, sobre un **dispositivo virtual de sectores** con tiempos
    virtuales fijos por orden (segmento, página, borrado), con los ritmos de Dolphin; se sustituyen solo `__CARDStart/ReadSegment/
    WritePage/EraseSector/ReadStatus/ClearStatus/Unlock` y `EXIProbe/GetID/Lock/Attach`. El área de trabajo (0x8022C2C0) sale como en
    la consola y los errores del SDK (BROKEN, ENCODING, NOCARD, INSSPACE) salen solos.
13. **Imagen determinista:** al arrancar se construye desde la carpeta GCI con flashID y hora de formateo fijos (serie fija), los `.gci`
    en orden de nombre; cada escritura virtual completada vuelca su `.gci` (temporal + `rename`). Con la tarjeta encendida, **el
    contenido de la carpeta entra en la simulación** (como en la consola): las grabaciones y el registro llevan su hash.
14. **Hora:** dentro del juego, hora virtual; la real del host solo en el `.gci` exportado (la simulación no la ve).
15. **Tarjeta de referencia** fija (vacía, Shift-JIS, serie y hora fijas) para los escenarios de tarjeta y para dársela igual a
    Dolphin. **Ojo:** «sin tarjeta» fiel bloquearía el arranque de G4NJDA en el aviso; por eso el valor de pruebas es la bomba nula.

### Vídeo
16. **Decodificador propio** (las 45 de `hvqm4/` en C del port): estado en la RAM de consola (rollback sin trabajo extra) y oráculo
    independiente. **Tilka/hvqm4** (LGPL-2.0-or-later declarada solo en su README, sin fichero LICENSE) solo en una herramienta de
    verificación fuera del port, con su fila en PROVENANCE cuando se use.
17. **START como la consola:** se salta la apertura y el final tras 10 fotogramas; los logotipos no.
18. `h4m_play` portado empieza con `if (SCON4() || !videos) return;` (equivale al `blr` de SCON4; `story_ending` lo llama sin mirar).
19. La imagen pasa por la FIFO como todo lo demás; el hash de FIFO de T7.19 no ve los téxeles, así que con vídeos hace falta otra
    columna (hash de la textura del vídeo y de los búferes de AI).

## Referencias y licencias

| Referencia | Licencia | Uso |
|---|---|---|
| AxioDL/musyx (espejo `musyx.git`, ya en libs/musyx) | MIT | código de MusyX (ya en PROVENANCE); su backend de PC, referencia del mezclador |
| zeldaret/tp `libs/dolphin/src/card` | CC0 | código del CARD del SDK (fila nueva en PROVENANCE en T8.4) |
| Tilka/hvqm4 (espejo `hvqm4.git`) | LGPL-2.0-or-later (solo en el README) | oráculo del decodificador, fuera del port |
| hcs, decodificador de audio HVQM4 | MIT | oráculo del audio del vídeo |
| vgmstream `hvqm4.c` | ISC | oráculo del audio del vídeo |
| Dolphin (código fuente; el oráculo de siempre) | GPL-2.0-or-later | referencia de AX HLE, DTK/ADP, CARD/GCI; volcados WAV de DSP y DTK; la ROM de la DSP no se usa |
| FFmpeg | — | solo trae `adpcm_ima_hvqm4`, sin decodificador de vídeo: no sirve |
| wowjinxy/KAR | (procedencia de doldecomp/kar, T3.6) | solo referencia; no se copia nada |
| doldecomp/gnt4 | sin licencia | solo referencia |

## Verificación

| Pieza | Oráculo | Exactitud |
|---|---|---|
| Cada función portada (MusyX, CARD, tarjeta del juego, vídeo) | **ppcdiff** contra el asm del DOL, con mutaciones; modos dirigidos «musyx» y «card», y flujos reales para el decodificador | bit a bit (0 DISTINTOS) |
| MusyX entero en la simulación | **modo híbrido** (MusyX del DOL interpretado sobre la RAM del port) frente al C, hash por frame | idéntico |
| Todo apagado | `tools/verify/lockstep.sh` 75 × 4 frente a T5.80, **en cada tramo** | IGUAL |
| Encendido | referencias propias; con/sin dispositivo de audio (SDL «dummy», WAV, nulo), con/sin ventana, Linux = Windows | IGUAL entre variantes |
| Encendido frente a apagado | la parte de juego (escena, posiciones, vida) | igual (si no, es un hallazgo) |
| Vidas de las voces y eventos del DTK | T-DOL en Dolphin (ganchos en sndFXStartPara, liberación de voz, eventos del DTK) | ±1 tic de 5 ms |
| Audio de MusyX | volcado WAV de la DSP de Dolphin frente a `SCON4_AUDIO_WAV` | espectral (SRC propio); ADPCM exacto |
| Audio del DTK | volcado WAV del DTK de Dolphin | bit a bit en el PCM (salvo inicio y volumen) |
| Tarjeta | imagen de referencia en el port y en Dolphin; área de trabajo; `.gci` byte a byte con máscaras (hora); guardar en uno y cargar en el otro | idéntico salvo campos enmascarados |
| Vídeo | los 5670 fotogramas frente a Tilka (hash Y/U/V); PCM frente a hcs/vgmstream; puerta de imagen frente a Dolphin anclada al fotograma del vídeo; escena 1 de G4NJDA ≈ 5034 frames | bit a bit / SSIM de la puerta / ± la latencia del DVD emulado |
| Escucha y vista | el usuario, en las sesiones que lanza el orquestador | — |

## Plan de tramos (F8)

Tramos T8.n de ≤ 3 h, en el orden decidido. «Usuario» = conviene que el usuario esté delante. Cada tramo: lockstep 75 × 4 apagado
IGUAL a T5.80 antes de cerrar.

| Tramo | Contenido | Horas | Depende | Usuario |
|---|---|---|---|---|
| **Música (DTK) y base del audio** | | | | |
| T8.1 | `SCON4_SONIDO`; **AI DMA virtual común**; AI-stream con cuenta en tiempo virtual (frecuencias reales) y su estado a `GOS_STATE`; `ARInit`/`ARAlloc`/`ARQInit` fieles (solo encendido); pruebas (<!-- RKO (14/11/26 15:04) -->**hecho**, 14/11/26: las 21 funciones de AI y todo el AR/ARQ del DOL con C; apagado = T5.80 (75 × 4 IGUAL); encendido repetible y solo cambia el hash de .data..bss; R encontró el rearme no atómico de las alarmas (cola en ciclo) y se arregló; `lockstep.sh --entorno` y `--unimpl-portadas`; docs/f8/audio.md) | 3 | — | |
| T8.2 | DTK simulado: longitud de las pistas, posición, «¿suena?» = 0 al final; siguiente, parar, repetir; escenarios cortos (jingles y bucle); ppcdiff de lo tocado | 2,5 | T8.1 | **hecho 14/11/26** |
| T8.3 | Salida del host: módulo de audio con SDL3, cola numerada, `SCON4_AUDIO_WAV`; decodificador ADP leyendo la ISO; volumen; opción «sin hueco»; **escuchar la música** | 3 | T8.2 | sí · **hecho 15/11/26** |
| **Tarjeta de memoria** | | | | |
| T8.4 | CARD del SDK desde tp (fila de PROVENANCE) y las 3 funciones que tp no trae; dispositivo virtual de sectores con OSAlarm; `OSGetFontEncode`, flashID de la SRAM; `SCON4_TARJETA=no|ninguna|ref|gci:DIR|raw:RUTA`; `tools/tarjeta.py` e imagen `ref`; ppcdiff del SDK | 3 | — | **hecho 15/11/26** |
| T8.5 | Capa baja del juego: `memory_card.c` (21), `code_8008eba0.c` (39), los 23 auxiliares de `code_80088390.c`; modo «card» de ppcdiff; medir el arranque de G4NJDA con `ref` y `ninguna` en el híbrido | 3 | T8.4 | <!-- RKO (16/11/26 16:09) -->**hecho 16/11/26** (82 funciones: la bomba se queda para T8.6) |
| T8.6 | La máquina: 25 estados de lógica + 27 de dibujo (con `SCON4()` donde toca), `camera.c`, `fn_8000B154`, `fn_80089244` fuera de stub (solo encendida), las 7 de depuración; escenarios de arranque, guardar, cargar y autoguardado en las dos versiones; **portcov del juego al 100 % salvo el vídeo** | 3 | T8.5 | <!-- RKO (16/11/26 18:36) -->**hecho 16/11/26** (64 funciones; `OSResetSystem` sale con el código 5: volver al arranque, en T8.7) |
| T8.7 | Persistencia: carpeta GCI y `.raw`, escritura atómica, rutas de Linux, Windows y Vita (251 bloques), hash de la tarjeta en el registro y las grabaciones; `scon4-core tarjeta listar|exportar|importar|convertir`; `OSResetSystem` → volver al arranque; imágenes de error (llena, rota, ANSI, partida corrupta, GNT3 sintética) y sus escenarios | 2,5 | T8.6 | <!-- RKO (17/11/26 15:35) -->**hecho 17/11/26** (la tarjeta, encendida al jugar en `$XDG_DATA_HOME/scon4/tarjeta/A/`; el reinicio, dentro del proceso) |
| T8.8 | Dolphin: tarjeta de referencia (aclarar la raw ANSI y la hora local de 2606), área de trabajo, `.gci` con máscaras; **guardar en el port y cargar en Dolphin y al revés**, つづきから, autoguardado, avisos de SCON4 | 2-3 | T8.7 | <!-- RKO (18/11/26 19:57) -->sí · **hecho 18/11/26** (los 9 pasos de la sesión, bien; las `.raw` del port y de Dolphin iguales salvo 3 campos explicados): **la tarjeta, cerrada** |
| **MusyX (efectos y voces)** | | | | |
| T8.9 | MusyX 1/6: cabeceras del port (synthVoice, DSPvoice, `_PB`, tablas, grupos) como `DISC_STRUCT`; snd_init, HARDWARE.C, hw_memory, s_data (push/pop reales, subida a la ARAM), synthdata; modo «musyx» de ppcdiff | 3 | T8.1 <!-- RKO (18/11/26 22:04) -->**hecho 18/11/26** (112 funciones: además hw_aramdma, hw_dolphin y el SDK de la DSP con una DSP virtual de buzón; cabeceras generadas desde libs/musyx; `SCON4_MUSYX=c`, interruptor de desarrollo hasta T8.14; oráculo híbrido «asm entero», 11/11 igual; `docs/f8/musyx.md`) |
| T8.10 | MusyX 2/6: synthvoice (ids de voz), synth.c (synthStartSound, synthFXStart, handlers, synthHandle, synthVolume) | 3 | T8.9 | <!-- RKO (19/11/26 01:19) -->**hecho 19/11/26** (46 funciones; el oráculo pasa a `tools/musyx/oraculo/` con el puente de argumentos en la pila; 11/11 igual al asm; `docs/f8/musyx.md` §4) |
| T8.11 | MusyX 3/6: synthmacros (la VM de macros), parte 1 | 3 | T8.10 | <!-- RKO (19/11/26 03:24) -->**hecho 19/11/26** (27 funciones desde el asm: el intérprete, `macStart`, flujo, muestra, tono, envolvente, panorama y volumen; los bancos del juego solo usan 6 órdenes de macro; `docs/f8/musyx.md` §5) |
| T8.12 | MusyX 4/6: synthmacros parte 2, synth_adsr, snd_midictrl (sndFXCtrl) | 3 | T8.11 |<!-- RKO (19/11/26 08:55) -->**hecho 19/11/26** (74 funciones: las 24 órdenes de macro que faltaban y synth_adsr desde el asm, la API de efectos de snd_synthapi —incluida `sndFXCtrl`— y los 35 controladores MIDI; el juego solo ejecuta `mcmdSetKeyGroup` de las órdenes nuevas y envolventes que pasan directas a sostenimiento; `docs/f8/musyx.md` §6) |
| T8.13 | MusyX 5/6: hw_dspctrl (salInitDspCtrl, **salBuildCommandList**, 9,7 KB) y hw_volconv | 3 | T8.12 |<!-- RKO (19/11/26 12:59) -->**hecho 19/11/26** (25 funciones: hw_dspctrl entero, `salCalcVolume` desde el asm, y snd_math y snd_service adelantadas de T8.14; la referencia del oráculo pasa a `build/musyx_ref`; `docs/f8/musyx.md` §7) |
| T8.14 | MusyX 6/6: lo que el tic llama sin uso en GNT4 (secuencias, streams, 3D: rutas vacías en C, lo demás stub explícito), snd_service, snd_math; la API real (sndFXCheck/KeyOff/Ctrl); el tic de 5 ms; `salStartDsp` = copia a la cola | 3 | T8.13 |<!-- RKO (19/11/26 16:23) -->**hecho 19/11/26** (53 funciones con C fiel —no rutas vacías—: el secuenciador y la reverb desde el asm, streams, 3D, eco; **MusyX 328/328**; `SCON4_MUSYX` fuera: el sonido encendido es el C de MusyX; modo estéreo solo encendido; la cola de la DSP para el host; `docs/f8/musyx.md` §8) |
| T8.15 | Oráculo de conjunto: modo híbrido frente al C (hash por frame en ~10 escenarios); **referencias «con sonido»** de los 75; encendido frente a apagado en la parte de juego | 3 | T8.14 |<!-- RKO (19/11/26 23:38) -->**hecho 19/11/26** (`build/ref_sonido` y `lockstep.sh --sonido`: 75 IGUAL en las cuatro variantes; encendido frente a apagado en la parte de juego con `SCON4_PAD_JUEGO`: 70 de 75 distintos, todos explicados, ninguno del host; el oráculo de 30 escenarios; `docs/f8/musyx.md` §9) |
| T8.16 | Renderizador AX en el host 1/2: ADPCM, SRC de 4 taps, envolvente, mezcla L/R/S, rampas, órdenes de actualización | 3 | T8.14, T8.3 |<!-- RKO (20/11/26 02:00) -->**hecho 20/11/26** (los efectos y las voces suenan: la lista de órdenes interpretada como el microcódigo, ADPCM bit a bit, remuestreo de 4 taps con tabla propia, la ARAM del host por un flujo en orden con las fotos, mezcla con la música en el WAV repetible y SDL3; `docs/f8/mezclador.md`) |
| T8.17 | Renderizador 2/2: aux A/B con reverb HI y eco en el host, mono/estéreo/surround, volumen maestro, mezcla con el DTK; **escuchar combates y menús** | 3 | T8.16 | sí |<!-- RKO (20/11/26 08:13) -->**hecho 20/11/26 con el usuario** (reverb HI y eco en el host bit a bit iguales al C de la simulación, en 10 de los 75; el bus S y los modos como el microcódigo; FIR 2→3 de tabla propia; subflujos al reanudar; kit `tools/audio/escuchar.sh`; menú con efectos, mono y «Salir»; `docs/f8/mezclador.md` §2) |
| T8.18 | Frente a Dolphin: T-DOL (vidas de las voces, eventos del DTK) y volcados WAV de DSP y DTK frente a los del port; informe | 3 | T8.17 | |<!-- RKO (22/11/26 21:46) -->**hecho 22/11/26** (referencias de Dolphin en `build/dolphin_sonido/`, HLE = LLE; las vidas de voz casan con el azar de Dolphin; efectos/música como Dolphin: los efectos fuertes son del juego; latencia del DVD-stream como Dolphin con el sonido encendido y `build/ref_sonido` regenerada, decisión del usuario; agudos del SRC arreglados (β 7,1); **el sonido, cerrado**; `docs/f8/mezclador.md` §3) |
| **Vídeos HVQM4 (G4NJDA)** | | | | |
| T8.19 | SDK del vídeo: `DVDReadAsyncPrio` con callback, `DVDCancel`, `DVDCheckDisk`, `VIGetNextField`, `DCFlushRangeNoSync`; `set_system_message_type`; `SCON4_VIDEOS`; `h4m_play` con `SCON4()`; herramienta oráculo con Tilka (hashes de los 5670 fotogramas) | 3 | T8.1 | |<!-- RKO (23/11/26 00:11) -->**hecho 23/11/26** (Tilka = el decodificador del juego en los 5670 fotogramas, referencia en `build/hvqm4_ref/`; 190 I, no 183; la lectura del disco con un modelo de la unidad medido en Dolphin; `SCON4_VIDEOS` apagada; `docs/f8/video.md` §8) |
| T8.20 | Decodificador 1/2: bits, árboles, fotogramas I (≈ 20 funciones, 12 KB); los 190 I bit a bit | 3 | T8.19 | <!-- RKO (23/11/26 09:10) -->**hecho 23/11/26** (21 funciones en `port/src/hvqm4/`, ppcdiff 0 DISTINTOS con flujos reales; **los 190 I iguales a la referencia** con `scon4-core video comprobar`, también en 32 bits; `docs/f8/video.md` §9) |
| T8.21 | Decodificador 2/2: P/B y audio (decsnd); los 5670 bit a bit; PCM frente a hcs/vgmstream | 3 | T8.20 | <!-- RKO (23/11/26 11:11) -->**hecho 23/11/26** (las 45 de `hvqm4/` en C del port: **los 5670 fotogramas y las 5580 tramas de audio iguales a la referencia**, también con UBSan; L = +2 del par, la referencia lleva los canales cruzados; `docs/f8/video.md` §10) |
| T8.22 | Reproductor 1/2: `HVQM4PlayerEx.c` (60): colas, hilo decodificador, ritmo | 3 | T8.21 | <!-- RKO (23/11/26 16:10) -->**hecho 23/11/26** (las 60 de `HVQM4PlayerEx.c` en su TU y, adelantado, el anillo de DVD de `movie_sub_HVQM.c` (11): ppcdiff 0 DISTINTOS; `scon4-core video reproductor`: **los 5670 fotogramas mostrados y las 5580 tramas de la cola de PCM, iguales**; calendario: apertura igual a Dolphin, Tomy ±1 y 8ing −4 campos (explicados); interrupciones por hilo en el SO; `docs/f8/video.md` §11) |
| T8.23 | Reproductor 2/2: `movie_sub_HVQM.c` (28; 17 tras adelantar el anillo de DVD a T8.22): anillo de DVD, callback de AI DMA, teselas, `h4m_play`; escena 1 de G4NJDA frente a Dolphin; columna de hash de texturas y AI | 3 | T8.22, T8.3 || <!-- RKO (23/11/26 19:44) -->**hecho 23/11/26** (las 17 de `movie_sub_HVQM.c`: ppcdiff 0 DISTINTOS; `h4m_play` encendido; coste fijo I/P, fase de `h4m_load_` y modelo de la unidad reajustado; `video reproductor`: Tomy y apertura = Dolphin, 8ing +1 conocido; **escena 1 con vídeos = 5034 = Dolphin**; columna `SCON4_PAD_VIDEO`; `docs/f8/video.md` §12) |
| T8.24 | Validación: estados de la puerta frente a Dolphin (Tomy, Eighting, apertura I/P), escenarios con vídeos (vuelta de la demo, START, final de la historia con una partida `.gci`); **ver y oír los cuatro vídeos** | 2-3 | T8.23, T8.8 || sí · <!-- RKO (23/11/26 23:01) -->**hecho 24/11/26 con el usuario** (los vídeos suenan: la salida lee la AI DMA; imagen 4/4 y columna de la escena 1 = Dolphin; `lockstep --videos`; el final con gancho: coste según el fotograma, 7404 frente a 7396; encendidos por defecto con la ventana visible; `docs/f8/video.md` §13) |
| **Cierre** | | | | |
| T8.25 | Vita: medir en `scon4-banco` el tic de MusyX y la decodificación de HVQM4 en la Vita real; decidir el sonido reducido (menos voces, sin reverb) si no cabe | 2-3 | T8.18, T8.24 | sí (la Vita) <!-- RKO (24/11/26 12:48) -->**hecho 24/11/26 con el usuario** (build de la Vita al día; pases TS/LS/TV/LV, M y V en `scon4-banco`; 29 pases en el aparato con vita-agent-use: todo igual al PC en ARM; MusyX ≈ 24 % y mezclador 26-30 % de un núcleo, vídeo 24-125 ms por fotograma; decisiones: sonido completo + opción reducida, vídeos NEON + GOP en 2 núcleos en F9; `docs/f8/vita.md`) |
| T8.26 | **Cierre de F8 y L4:** regresión apagado 75 × 4 y referencias encendidas; portcov del juego al 100 %; balance de F8; **jugar el juego completo** con sonido, tarjeta y vídeos | 3 | todo | sí <!-- RKO (24/11/26 16:13) -->**hecho 24/11/26 con el usuario: F8 CERRADA** (portcov del juego 100 %; UBSan limpio; la vuelta de los vídeos como la consola; balance y triaje en `docs/f8/cierre.md`; el usuario jugó ≈ 25 min sin problemas; «Salir» desde el mando a T8.27) |
| T8.27 | <!-- RKO (16/11/26 16:09) -->**Steam Deck** (subhito pedido por el usuario el 15/11/26, entre Linux y la Vita): build portable (el binario de EtrOS pide glibc 2.44 y bibliotecas que SteamOS no trae: Steam Runtime o bibliotecas al lado con RPATH), pantalla 1280×800, Steam Input, el botón «Salir» del menú F10 y el lockstep en la propia Deck (mismos hashes). Sin optimizar (Zen 2) | 3-4 | T8.26 | sí (en su Deck) <!-- RKO (24/11/26 22:46) -->**hecho 24/11/26 con el usuario y su Deck** (lockstep en la Deck 7/7 IGUAL apagado y con sonido; salir desde el mando; build portable en el Steam Runtime sniper con GCC 16 y prueba de SSO; aspecto que sigue a la pantalla; `docs/f8/deck.md`) |

**Horas:** las filas suman ≈ 74-77 h (música 8,5; tarjeta 13,5-14,5; MusyX 30; vídeo 17-18; cierre 5-6), en 26 tramos, 7 con el
usuario delante. Con la experiencia de F7 (mediana de 1,7 h por tramo seguido, pero regresiones largas y sesiones de 3,5-4 h), del
orden de **55-70 h de reloj**. Es más que la orientación de 35-55 h del 14/11 por la mañana: el sonido fiel solo pide ≈ 42 h y el vídeo
trae 45 funciones más (el decodificador). Los tramos de MusyX (T8.10-T8.14) pueden repartirse entre 2-3 agentes por TU una vez fijadas
las cabeceras en T8.9. T8.4 no comparte ficheros con el sonido y podría ir en paralelo a T8.2-T8.3 si se quiere ganar tiempo (no está
en el orden decidido: preguntar).

### Windows y Vita
- **Windows (objetivo 2, F9):** nada específico en F8. SDL3 audio, MinGW y `%APPDATA%` (`SDL_GetPrefPath`); el lockstep «con sonido»
  en Windows = Linux se hace en F9 junto al resto del port de Windows.
- **Vita (objetivo 3):** el C de MusyX, la tarjeta y el decodificador son portables (enteros salvo MusyX, que usa ppcfp.h). El tic de
  MusyX entra en el presupuesto de la simulación, que ya va 2-5× por encima (T7.12b); se mide en T8.25 (estimación sin medir: 3-8 % de
  un núcleo). El renderizador irá en otro núcleo con el SDL3 de Vita; HVQM4 no tiene decodificador por hardware en la Vita (el suyo es
  H.264): si no cabe, decodificar por adelantado en otro núcleo. Tarjeta de 251 bloques; en la Vita `sceIoRename` no sobrescribe.
  La salida de sonido y la imagen del vídeo con vitaGL (TEV de YUV con dos texturas) van con el port de la Vita.
- **Rollback (objetivo 4):** el estado de MusyX, del DTK y del vídeo queda en la RAM de consola o en `GOS_STATE`; el renderizador
  consume los tics por número y no re-emite los ya sonados (voces por PB y generación, cortes con rampa corta). La tarjeta necesita un
  diario de sectores o una tarjeta de sesión. Se diseña con el objetivo 4 (antes «T8.s16»).

### Pendientes abiertos tras T8.1 (14/11/26)
<!-- RKO (14/11/26 15:04) -->
- **Para T8.9 (MusyX con ARQ):** el callback de ARQ (`ar_entregar` en aram.c) no corre como en una interrupción (no sube `in_interrupt`
  ni para el planificador): hoy da igual (SLIB solo baja una bandera); revisarlo cuando MusyX suba muestras. El DMA de la ARAM es
  síncrono; si MusyX necesitara su duración (246 ciclos de CPU por 32 B en Dolphin), modelarla en tiempo virtual.
- `F_LoadSize` con desplazamiento o longitud no alineados a 32 B: el hardware truncaría y el port no (nada lo alcanza hoy).
- No modelados: AIINTMSK (en la consola lo pone `__OSUnmaskInterrupts` dentro de `AIInit`; nadie lee el AICR en crudo), DSPCR
  (AIDINT), el cambio de pila de `__AICallbackStackSwitch`, `__DSPRegs`; `OSRegisterVersion` sigue en stub.
- `test_aram`: falta la prueba de que el camino apagado no rehabilita interrupciones (la de `test_ai` existe).
- `lockstep.sh`: una opción `--reanudar` (hoy, `build/t81/orq/reanudar.sh`) y que `--uno` respete `SLOT_PRIO` (una pasada corta se quedaba
  sin ranura frente a la regresión).

### Pendientes abiertos tras T8.2 (14/11/26)
<!-- RKO (14/11/26 18:29) -->
- **Para T8.18 (comparación con Dolphin):** cada orden del DVD-stream dura un campo de VI (desde T5.40); Dolphin usa 300 µs
  (`MINIMUM_COMMAND_LATENCY_US`). Encendido, eso retrasa dos frames un efecto de `sg4_modo_1p_score` (la consulta del DTK ocupa la unidad
  cuando llega la cancelación del cambio de música; viene de T8.1). Arreglo previsto: ≈ 12 150 ticks por orden **solo encendido**
  (apagado sigue en un campo). Dolphin además lee hasta 6 bloques (≈ 3,5 ms) por delante; el port cuenta un bloque al acabar de sonar.
- **m203 y m204** piden `story/s0e` y `s1e`, que no existen en la ISO: DVDOpen falla y el DTK se queda en estado 1 sin pista (también en
  la consola). Se documenta; no se arregla.
- **m020** no lo alcanza ningún escenario; los 75 + 5 `snd_*` cubren 9 + 14 finales de pista.
- **Para T8.3:** `gos_dvd_stream()` calcula sobre una copia sin cerrojo; llamarla solo desde el hilo de la simulación (o entre tics), no
  desde el hilo de audio de SDL3.
- E1(0, 0) (pista vacía) no arma nada (parche del revisor); la consola lo trataría como una orden informativa.
- `test_dtk` escribe `test_dtk_traza.tsv` en el directorio de la build (no en el repo).

### Pendientes abiertos tras T8.3 (15/11/26)
<!-- RKO (15/11/26 11:39) -->
- **Subflujos al salir de la pausa o del menú** en el modo libre (8 y 1 salto en 4,5 min; 0 con las escenas grabadas): mirar en T8.17
  (cuando suenen también los efectos) si el anillo se rellena a tiempo al reanudar.
- **Grabaciones con la ventana visible**: ahora salen con el sonido encendido; reproducidas sin ventana cambia la columna 6 (y, rara vez,
  el flujo: sg4_modo_1p_score, la latencia de T8.18). Anotar `sonido=N` en la cabecera de la tabla (input/entrada.c) o reproducirlas con
  `SCON4_SONIDO=1`.
- Con SIGTERM, la cabecera del WAV queda con tamaños 0 (sin atexit). El estado del render del host no está pensado para rollback (objetivo 4).
- **Idea del usuario, sin decidir:** una opción aparte que recorte el silencio final grabado en algunas pistas al repetirlas (no fiel).
- La pestaña «Sonido» se ve también con el sonido apagado (y entonces no hace nada).

### Pendientes abiertos tras T8.27 (24/11/26)
<!-- RKO (24/11/26 22:46) -->
- **Decisión del usuario (24/11/26): la PS Vita, Windows y el rollback, solo para SCON4** (ADR 005). Lo de vídeo para la Vita de T8.25 deja de
  hacer falta (SCON4 no tiene vídeos).
- Deck: una caché inicial de shaders en la dist (el microcorte de la 1.ª carga); si se publica, la oferta del código fuente (GPL-3); lanzarlo siempre
  desde Steam; el lockstep con ventana dentro del runtime con GPU.
- **Cada compilador nuevo pasa la prueba de SSO** (`check.sh` [10] con `SSO_CC`): el gcc de VitaSDK en F9, MinGW en F10.
- Sin tramo: el `.desktop` de EtrOS con la build final (petición del usuario).

### Pendientes abiertos tras T8.26 (24/11/26): F8 cerrada
<!-- RKO (24/11/26 16:13) -->
- **F8 cerrada.** El triaje completo de los 99 pendientes está en `docs/f8/cierre.md` §2 (35 cerrados, 38 aceptados, 7 a F9, 1 a F10, 4 a F11,
  2 a T8.27, 11 sin tramo): **esa tabla manda** sobre las listas de abajo, que se quedan como historia.
- **T8.27 (Deck):** «Salir del port» **desde el mando** (petición del usuario en la sesión de T8.26: imprescindible en la Deck y en la Vita), build
  portable, 1280×800, Steam Input y el lockstep en la Deck.
- **Sin tramo:** el fundido de salida del vídeo del final (`b` = 1): el usuario no llegó al final en la sesión; se mira cuando juegue la historia
  entera. Las grabaciones con ventana no anotan si llevaban sonido/vídeos (nº 17 del triaje).

### Pendientes abiertos tras T8.25 (24/11/26)
<!-- RKO (24/11/26 12:48) -->
- **Decisiones del usuario (T8.25), para F9:** sonido **completo** con el mezclador en su propio núcleo y una opción **«sonido reducido»** (sin
  reverb/eco y remuestreo lineal: −54 %) apagada por defecto; vídeos: **NEON en el decodificador y decodificar por GOP en 2 núcleos** con una cola
  de ≈ 1 GOP, y medir otra vez; si el final (3,6-3,7× lento) no llega, saltarlo o apagar solo ese. Limitar voces no sirve (el tic de MusyX es casi fijo).
- Saltar la reverb/eco sin envíos y con la cola a cero (≈ −45 % del mezclador) si sale bit a bit igual.
- El trampolín de las llamadas al sistema de la Vita es global y de un solo hilo: un hilo de audio o de vídeo con el juego en marcha necesitará
  uno por hilo (`banco_video.c` lo apaga mientras corren sus hilos, sin corrutinas vivas).
- `build/t825/vita3k.sh` no funciona (usar `build/t825/a/v3k/vita3k.sh`); vita-o3/vita-arm sin probar en el aparato.
- Siguen: UBSan `seq_main.c:496` (la demo), `efectos_wav` en i686 sin SDL3, la voz distinta de MusyX tras la escena 3, los 2 búferes viejos de
  MusyX al volver de un vídeo, el fundido de salida del final (T8.26).

### Pendientes abiertos tras T8.24 (24/11/26)
<!-- RKO (23/11/26 23:01) -->
- **Decisiones del usuario (T8.24):** el coste de decodificar, según los 17 flujos del fotograma (sustituye al fijo I/P de T8.23; la fase de
  `h4m_load_` se queda); el frame de adelanto de la imagen del vídeo frente a Dolphin **se deja**; vídeos **encendidos por defecto con la
  ventana visible**; cobrar el hilo de muestra «si mejora»: no mejoraba (el final, 7558 frente a 7396) → no se cobra.
- **Diferencias conocidas frente a Dolphin:** 8ing +1 campo; 2.ª escena 1 5034 frente a 5039 (búsqueda y giro del disco); START+28 frente a
  +30 (CPU de la parada); el final con gancho 7404 frente a 7396; Dolphin suma 3 búferes de AI a cero al parar (un campo después).
- **El fundido de salida del final (`b` = 1)** solo se puede medir en el contexto real (con `b` = 1 desde la escena 1 se cuelga, igual en Dolphin):
  queda para T8.26 (jugar la historia entera) o una partida `.gci` fabricada (≥ 3 h; el combate contra la CPU no es igual que en Dolphin).
- Al volver de un vídeo que empiece con efectos sonando, la consola reproduciría 2 búferes viejos de MusyX; el port da silencio (sin medir;
  en la 2.ª escena 1 se tiran 2091 muestras de efectos al empezar el vídeo, como manda el diseño).
- Tras la escena 3, el port y Dolphin dicen una voz distinta de MusyX en un momento distinto (igual sin vídeos): el azar del juego, por mirar.
- El ajuste del coste: 18 parámetros para 120 puntos (validación cruzada 17 k); los intervalos llevan el OSReport de los ganchos (~+2-3 %).
- UBSan `seq_main.c:496` (la demo) y `efectos_wav` en i686 sin SDL3: siguen.

### Pendientes abiertos tras T8.23 (23/11/26)
<!-- RKO (23/11/26 19:44) -->
- **Decisiones del usuario aplicadas (23/11/26):** decodificar gasta un coste fijo por I y por P (mediana global de Dolphin, no una por vídeo);
  la fase de `h4m_load_` (99 421 ticks) se cobra; el modelo de la unidad se reajusta; criterio de la escena 1: 5034 ± 3 (sale 5034).
- **8ing**: 15 campos frente a 14 (el P global, 232 823, es mayor que el suyo, 227 899): diferencia conocida en `video_repro.c` (`VR_CONOCIDA`).
- **El final (ending)** no tiene medida de Dolphin: usa la búsqueda media (`DVD_BUSCA`); T8.24 con la partida `.gci`.
- **T8.24:** la columna `SCON4_PAD_VIDEO` frente a Dolphin necesita el mismo hash en un gancho del T-DOL; la imagen (puerta) anclada al fotograma
  del vídeo; START en la apertura y en los logotipos; la vuelta de la demo; **ver y oír** los cuatro vídeos.
- La rama «reproductor = 0» de `fn_800CCC20` solo se ha leído (ppcdiff no acaba sin otro hilo). El retorno de `AIRegisterDMACallback` en ppcdiff
  solo se compara con 0 (puntero del host); el valor real lo prueba la ejecución.
- UBSan: `src/game/seq_main.c:496` (VM SEQ con el pc sin alinear, en la demo, f ≈ 885) desde antes de T8.23; ctest `efectos_wav` falla en i686
  sin SDL3 (debería saltarse).

### Pendientes abiertos tras T8.22 (23/11/26)
<!-- RKO (23/11/26 16:10) -->
- **T8.23:** las 17 de `movie_sub_HVQM.c` que faltan (`fn_800CC97C` con volumen y fundido, `fn_800CCC20`, `h4m_load_`, la máquina de estados,
  `fn_800CC714`…); `video_repro.c` es su guion y su prueba. `H4M_PLAY_ENTERO` a 1. `fn_800CC884` se declara `(void*, u32, s32)` (el callback
  del anillo, llamado con GFNCALL). Quien muestra los fotogramas y el callback de AI devuelven los nodos de las colas (si no, el hilo espera
  para siempre en `fn_800CBA88` o en `fn_800CB120` al acabar).
- **Decisión para T8.23-T8.24:** si decodificar gasta tiempo virtual (8ing sale 4 campos antes que Dolphin; afecta a la escena 1 frente a
  5034) y el error del modelo de la unidad (≈ 1 %: Tomy, un campo antes).
- `spread_PB_descMap` con mcproc/mctype vacíos: 0 documentado (B; ningún flujo real llega). ppcdiff `--outstub ARG+OFF`: con un OFF grande el
  lado C escribiría en la pila del arnés (nadie lo usa así).

### Pendientes abiertos tras T8.21 (23/11/26)
<!-- RKO (23/11/26 11:11) -->
- **El decodificador, entero** (45/45, las 36 de `hvqm4dec.c` y las 9 de `decsnd`). Para **T8.22-T8.23**: el reproductor lleva las 3 imágenes
  (+0x3F4/+0x3F8/+0x3FC, con su cabecera: +0/+4 = 1 al decodificar, +8 = el u32 de +0 del fotograma, +0xC = el búfer; `fn_800CB8CC`) y muestra
  la «futura» tras el intercambio; `HVQM4DecodePpic` = `Bpic` con futura = present. El audio: `fn_800CB6E0` (Create + MaxDecodeSize) y
  `fn_800CB644` (Decode a la cola de PCM); `fn_800CA154/12C` (reservar/liberar del reproductor) hoy son stubs débiles.
- **Canales:** en el AI DMA la primera muestra de cada par es la derecha (Dolphin `Mixer.cpp`/`AX.cpp`, leídos); `HVQM4DecodeAdpcmCh2` pone el
  nibble alto (primer estado) en +2 → **L = +2, R = +0**. La referencia (Tilka/hcs, FFmpeg) va en orden de memoria: su ch0 es la derecha y **los
  WAV de `build/hvqm4_ref/` llevan los canales cruzados**. El host de T8.23 manda +2 al altavoz izquierdo.
- Sin flujo real (solo ppcdiff con mundos): la ruta B (ningún vídeo usa B), mono, Pcm16, Adp8x, el tipo 3 del audio, la rama vertical, los bits
  extra del vector (res = 0 en los 4 vídeos) y mcproc/mctype vacíos (el asm usaría registros del llamador; el C pone 0).

### Pendientes abiertos tras T8.20 (23/11/26)
<!-- RKO (23/11/26 09:10) -->
- **T8.21:** las P leen de la I anterior los tres mapas de nido (`nido`/`nido_min`/`nido_max`, 0x6261-0x818D), los mapas de bloques de los 3
  planos, `dc_max`/`dc_min`, los árboles 4 y 5 y `aot_shift` (0x8198); el modo `--mode hvqm4` de ppcdiff solo prepara I (para las P, el guion
  del asm desde el I anterior y la imagen pasada); `scon4-core video comprobar` pasa a los 5670.
- Ramas sin flujo real (solo ppcdiff fijado o el «mundo» de B): el bloque de tipo 8 de `IpicBlockDec`, los flujos vacíos de `DecodeIpic`,
  `MakeNest` con espejo/ceros y la rama vertical de `GetAotBasis`/`GetAot1`.
- `_readTree` lleva un tope de profundidad 0x400 (→ `GUEST_CRASH`) que no sale del asm: un árbol de Hudson no pasa de 255 niveles y la consola
  desbordaría la pila del hilo (0x2000 B) hacia los ~500; sin tope, un flujo roto tumba la pila del host.

### Pendientes abiertos tras T8.19 (23/11/26)
<!-- RKO (23/11/26 00:11) -->
- **T8.20-T8.21:** el port hashea `present` tras cada `HVQM4DecodeIpic/Ppic` (Y, U, V seguidos, FNV y sha1 como `build/hvqm4_ref`); el PCM del
  búfer de AI es big-endian (voltear antes de comparar); falta confirmar qué canal es L; la ruta B solo con ppcdiff (ningún vídeo la usa).
- **T8.22:** la paridad de `VIGetNextField` frente a Dolphin; `h4m_play` pasa a su TU (`HVQM4PlayerEx.c`) y `SCON4_VIDEOS` al entorno de las
  pasadas «con vídeos». **T8.22-T8.24:** la escena 1 del port frente a 5034 con el modelo de la unidad de `dvd.c`.

### Pendientes abiertos tras T8.18 (22/11/26)
<!-- RKO (22/11/26 21:46) -->
- **Decisión del usuario (22/11/26):** la latencia del DVD-stream encendido pasa a la de Dolphin (≈ 12 150 ticks por orden) y se regenera
  `build/ref_sonido` (la de T8.15 queda en `build/ref_sonido_t815`). Lo de T8.2 y la música un campo tarde, resueltos.
- Los canales de la música (ADP: nibble bajo a la izquierda, como Nintendont en consola; Dolphin al revés): sin prueba en consola.
- Dolphin: la historia anclada, el 3 contra 3 con auxiliares (azar) y la latencia de la DSP en LLE quedan sin medir.
- El frame sin dibujar de los 3 contra 3 también pasa en Dolphin (18 VI): cerrado. Los niveles efectos/música, iguales a Dolphin: cerrado.

### Pendientes abiertos tras T8.17 (20/11/26)
<!-- RKO (20/11/26 08:13) -->
- **T8.18:** el nivel música/efectos frente a Dolphin (el usuario los oye fuertes frente a la música), los recortes en golpes, la reverb y el
  eco de modo_3mc_tiempo y el volumen del stream (Dolphin: (v + (v>>7))/256); además de lo de T8.15 y T8.16.
- **«Salir del port»** está en F10 → Interfaz (última fila); el usuario pide un sitio más a mano con el mando (como muy tarde en T8.27).
- La reverb corre siempre (27-35 µs por tic): para la Vita (T8.25, F9). Con rollback (F11), los búferes auxiliares a cero tras una foto que no
  sea la siguiente. 10 huecos de parche por foto (antes 13): vigilar «recortadas».

### Pendientes abiertos tras T8.16 (20/11/26)
<!-- RKO (20/11/26 02:00) -->
- **T8.17:** los auxiliares A/B (reverb HI y eco) en el host, mono/estéreo/surround, el volumen maestro; **escuchar con el usuario** (WAV en
  build/escuchar_t817/). Si suena apagado, la tabla 2 del remuestreo (`coefSelect`).
- **T8.18:** el nivel (la DSP satura en golpes fuertes; la suma con la música recorta), las rampas de volumen y la mezcla final de la ROM, frente
  a Dolphin; además de lo de T8.15 (el frame sin dibujar de los 3 contra 3).

### Pendientes abiertos tras T8.15 (19/11/26)
<!-- RKO (19/11/26 23:38) -->
- **Para T8.18:** el frame sin dibujar de los 9 escenarios de 3 contra 3 depende de las esperas activas del SDK (`busy_ticks = 1024` por
  `OSRestoreInterrupts`) en dos cargas que coinciden (un grupo de sonido y la caché de SLIB en la ARAM): contrastar el coste con Dolphin.
- Residuo de MusyX en bloques nuevos del montón: confirmar que nadie lo lee sin escribirlo. `juego_monton` no vale tras resimular (rollback).
- Cada cierre: regresión apagada 75 × 4 frente a T5.80 **y** encendida (`lockstep.sh --sonido`, sin0 y ven) frente a `build/ref_sonido`.

### Pendientes abiertos tras T8.14 (19/11/26)
<!-- RKO (19/11/26 16:23) -->
- **MusyX entero en C; ya no hay `SCON4_MUSYX`.** La referencia del oráculo es `build/musyx_ref_t814` (estéreo): se conserva hasta el final de F8.
- Tras un reinicio en caliente la SRAM vuelve a estéreo (la consola la conservaría). `OSSetSoundMode`/`OSGetSoundMode` desreferencian un NULL
  del host si la SRAM ya está bloqueada (inalcanzable).
- Para T8.16: el `GADDR` del `SND_PLAYPARA` local de `seqCrossFade` y el `info` de `salHandleAuxProcessing` exigen pila de consola; con rollback, la
  cola recibirá fotos de tics resimulados.

### Pendientes abiertos tras T8.13 (19/11/26)
<!-- RKO (19/11/26 12:27) -->
- **La referencia del oráculo es `build/musyx_ref` desde T8.13** (la de T8.9 llevaba el efecto de dos stubs UNIMPL llamados desde la
  interrupción sobre la guarda `seq_handler_check`; `docs/f8/musyx.md` §7). Se conserva hasta T8.15.
- `snd_math` y `snd_service` se adelantaron a T8.13. A T8.14 le queda: `seq*`/`seq_api`, `vs*`, `s3d*`, `stream*`, `synth_ac`, los auxiliares
  (reverb, delay), quitar el interruptor `SCON4_MUSYX` y el modo de sonido.
- La DSP virtual no genera audio: los búferes de los auxiliares están a cero y el oráculo no ve su índice (lo verá el renderizador, T8.16).
  El `info` local de `salHandleAuxProcessing` depende de una pila de consola (R; para T8.16).
- ≈ 70 % de `salBuildCommandList` (MORE, muerte por ciclos, DPL2, ITD, filtro, voces virtuales) y `salCalcVolume` fuera del camino simple
  solo los validan ppcdiff y las mutaciones.

### Pendientes abiertos tras T8.12 (19/11/26)
<!-- RKO (19/11/26 08:55) -->
- **La API real de T8.14 ya está hecha** (`sndFXStartPara`, `sndFXCheck`, `sndFXKeyOff`, `sndFXCtrl`, `sndVolume`, `sndMasterVolume`, `sndOutputMode`,
  `sndSetAuxProcessingCallbacks`, en T8.12 detrás de `SCON4_MUSYX=c`): a T8.14 le queda quitar el interruptor (el sonido encendido de verdad) y
  el modo de sonido (SRAM, `OSSetSoundMode`, el valor que recibe `sndOutputMode`).
- Lo que el juego no ejecuta (23 de las 24 órdenes nuevas, la liberación y el modo DLS de las envolventes, 16 de las 35 `inp*`) se valida solo
  con ppcdiff y mutaciones (`docs/f8/musyx.md` §6).
- Siguen sin C y alcanzados: `seqGetPrivateId`, `streamOutputModeChanged`, `sndRand`/`sndSin`/`sndGetPitch`/`sndConvert*`, y hw_dspctrl/hw_volconv (T8.13).

### Pendientes abiertos tras T8.11 (19/11/26)
<!-- RKO (19/11/26 03:24) -->
- **Los bancos de GNT4 y SCON4 solo usan 6 órdenes de macro** (0x00, 0x07, 0x10, 0x31, 0x38, 0x59): todas sus macros son la misma plantilla de 5
  pasos (R, con gdb): el resto de la VM (la cola de tiempo, saltos, bucles, tono, envolventes, panorama) se valida solo con ppcdiff y
  mutaciones, no en contexto. Si se quisiera verlo en contexto, haría falta un banco sintético con macros propias (no fiel: solo prueba).
- T8.12: las 23 órdenes que faltan de synthmacros (`mcmdSetKeyGroup`, 0x59, sí la alcanza el juego), synth_adsr y snd_midictrl.

### Pendientes abiertos tras T8.10 (19/11/26)
<!-- RKO (19/11/26 01:19) -->
- El robo de voces (64 voces llenas, `maxVoices`) no lo alcanza ningún escenario: solo lo valida ppcdiff (límite del oráculo, `docs/f8/musyx.md` §4).
- `synthHandle` con auxiliares MIDI pasaría memoria del host a callbacks del juego: inalcanzable en GNT4 (midi 0xFF).
- Si el C llama a otra función en asm con más de 8 argumentos, añadirla a `ARGS16` (`tools/musyx/oraculo/hib_pila.py`).

### Pendientes abiertos tras T8.9 (18/11/26)
<!-- RKO (18/11/26 22:04) -->
- **Decisiones del usuario (18/11/26):** el C de MusyX se mete detrás de `SCON4_MUSYX=c` (solo con el sonido encendido) hasta T8.14, que lo
  hace el sonido encendido de verdad; **el modo de sonido** (SRAM en estéreo, `OSSetSoundMode`, `sndOutputMode` real) va en **T8.14**, solo
  encendido, dentro de las referencias «con sonido» de T8.15.
- La DSP virtual (`dsp_virtual.c`, GOS_STATE+0x500) responde con 3000 ticks de latencia por arranque y por lista: cifra de memoria del HLE de
  Dolphin, a comprobar en T8.18.
- Sin C y alcanzados por lo de T8.9: `sndBSearch`, `DCStoreRangeNoSync`/`DCFlushRangeNoSync`, `salInitDspCtrl`, `salActivateVoice`,
  `salCalcVolume`, `adsrConvertTimeCents`, `sndCos`/`sndSqrt` y los `*Kill*` (T8.10-T8.14). Lista en `docs/f8/musyx.md` «Pendientes».
- La referencia del oráculo (`build/t89/c/ref`) y su árbol híbrido se conservan hasta T8.15.

### Pendientes abiertos tras T8.8 (18/11/26): la tarjeta, cerrada
<!-- RKO (18/11/26 19:57) -->
- **El modo de sonido** del port (モノラル fijo: SRAM a cero, `OSSetSoundMode` en stub): SRAM inicial en estéreo como Dolphin y
  `OSSetSoundMode` que la escriba, en un tramo de MusyX (cambia la referencia del lockstep).
- Los de `docs/f8/card.md` («Pendientes»): `raw-ro:`, la herramienta sobrescribe sin avisar, la E/S en la pila de la corrutina, framedata
  tras el reinicio, Windows y la Vita sin compilar (el banco de la Vita sin el bucle del reinicio), `OSRegisterResetFunction`.
- Siguen las peticiones del usuario sin tramo (botón «Salir», el silencio de las pistas) y la Steam Deck en T8.27.

### Pendientes abiertos tras T8.7 (17/11/26)
<!-- RKO (17/11/26 15:35) -->
- Para T8.8 (con el usuario): guardar en el port y cargar en Dolphin y al revés con su carpeta GCI; la tarjeta de referencia en Dolphin
  (la raw ANSI y la hora local); つづきから; los avisos de SCON4; el reinicio desde el aviso con la ventana visible.
- Los de `docs/f8/card.md` («Pendientes»): `raw-ro:`, sobrescribir sin avisar en la herramienta, la E/S en la pila de la corrutina,
  framedata tras el reinicio, Windows y la Vita sin compilar.

### Pendientes abiertos tras T8.6 (16/11/26)
<!-- RKO (16/11/26 18:36) -->
- Para T8.7: `OSResetSystem` vuelve al arranque (hoy acaba con el código 5); las imágenes de error de `build/t86/c/img` a `tools/tarjeta.py`;
  los escenarios de tarjeta pasan a la persistencia (cargar en otra ejecución).
- Sin cubrir en contexto: los estados 3, 8, 20, 22 y 24, `language_related_print` y la depuración (solo ppcdiff).
- Siguen los de T8.5 (botón «Salir», el silencio de las pistas, la Steam Deck en T8.27).

### Pendientes abiertos tras T8.5 (16/11/26)
<!-- RKO (16/11/26 16:09) -->
- Para T8.6: `fn_80089244` y los 52 estados; con `ninguna`, G4NJDA espera al jugador en el arranque (medido en el híbrido, `docs/f8/card.md`
  §7); `OSRegisterResetFunction` con `OSResetSystem`.
- **Peticiones del usuario sin tramo:** un **botón «Salir» en el menú F10** (15/11/26: «la próxima vez que modifiquemos el menú»; como muy tarde
  en T8.27, porque en la Deck no hay terminal) y, sin decidir, **recortar el silencio grabado al final de las pistas** (m001 de SCON4, ≈ 3 s).
- **Subhito Steam Deck** (usuario, 15/11/26): tramo T8.27, tras el cierre de F8 (ADR 005).

### Pendientes abiertos tras T8.4 (15/11/26)
<!-- RKO (15/11/26 15:44) -->
- Los de `docs/f8/card.md` («Pendientes»): `OSGetFontEncode` con C también sin la tarjeta (no la alcanza ningún escenario), los stubs que
  quedan con la tarjeta (`DCStoreRange`, `OSRegisterVersion`, `DSPInit`, `OSRegisterResetFunction`), lo no modelado del EXI y del RTC, la
  alarma de vencimiento duplicada y el desbloqueo (2 ms, estimación; Dolphin no desbloquea).
- **Cambio de prioridades (usuario, 15/11/26):** la Vita (F9) antes que Windows (F10); el rollback, F11 (ADR 005). En F8 nada se reordena,
  pero T8.25 gana peso.

## Riesgos principales
- **Referencias «encendidas» nuevas:** con el sonido fiel el hash cambia (MusyX en .bss y en el heap, +0x828/+0x840 del personaje, la
  cola de sonido, el DTK). T5.80 solo vale para el apagado. Si encendido frente a apagado cambia algo de la jugabilidad, es un hallazgo
  que hay que entender antes de seguir (T8.15).
- **5 TU de MusyX no casan** (synthmacros y hw_volconv están en el camino caliente): su C sale del asm con ppcdiff, no de libs/musyx.
- **La fase del tic frente a Dolphin** (`salGetStartDelay` usa el reloj): comparaciones con ±1 tic.
- **Arranque de G4NJDA con tarjeta:** no se sabe aún qué hace sin tarjeta o con una vacía ni cuántos frames consume (T8.5).
- **La tarjeta de los oráculos de Dolphin** (`card_a.raw` sin `.JAP`) probablemente es ANSI → el juego no la ve como vacía; y la raw
  nueva de 2606 toma la hora local, en contra de lo medido en T4.6 (T8.8).
- **Fechas dentro de la partida** sin localizar: si las hay, máscaras en la comparación de `.gci`.
- **El ritmo exacto del reproductor de vídeo** (VI, contador de AI, 29,97 frente a 30 fps) sin desmontar; la escena 1 del port diferirá
  de Dolphin en la latencia del DVD emulado.
- **Montón con vídeos:** ≈ 1,2 MB + 3 × 460 KB; comprobar que el port tiene el mismo sitio que la consola.
- **Coste en la Vita** del tic de MusyX y del decodificador, sin medir.
- **El oráculo de Dolphin es frágil** (ADR 006): el nogui 2606 puede dejar de cargar con la próxima subida de librerías.

## Pendientes que siguen fuera de F8 (sin tramo)
La fma soft por defecto en Linux; optimizar la simulación para la Vita (≈ 2× en 1v1 y ≈ 5× con 4 jugadores); los atascos de FIFO del
vsync experimental; dffview y hsdview escriben `<datos>/user/imgui.ini`; `gos_dvd_mount` se fía del FST de la ISO; los demás de la
ADR 006.
