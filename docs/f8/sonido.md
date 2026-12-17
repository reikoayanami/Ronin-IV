<!-- RKO (14/11/26 08:17) — T8.0 (a): inventario del SONIDO para la ADR 007 (F8). Solo lectura; datos medidos en el repo y en las dos ISO. -->
# T8.0 (A) — Inventario del sonido (MusyX, DSP/ARAM, música DTK)

Guiones y datos propios (no versionar): `build/t80/a/fst.py` (FST de una ISO → `fst_g4njda.tsv`, `fst_sg4jda.tsv`),
`build/t80/a/grupos.py` (bancos de MusyX dentro de los .fpk → `grupos_g4njda.tsv`, `grupos_sg4jda.tsv`),
`build/t80/a/portcov_sin_c.tsv` (`tools/portcov.py --lista`, build del orquestador en HEAD). Nada extraído de la ISO salvo cabeceras.

## 0. Resumen en cinco líneas
1. El juego usa **15 funciones de la API de MusyX** (solo efectos: ni secuencias MIDI, ni streams de MusyX, ni 3D, ni emisores).
   Los 98 bancos de la ISO (102 en SCON4) son **todos grupos de efectos** (tipo 1): 4353 efectos, 2520 muestras DSP-ADPCM, 32,9 MB.
2. **La música no va por MusyX: va entera por DTK** (streaming del disco, 110 pistas `audio/bgm/*.trk`, ADP de 48 kHz, 4,84 h).
3. **Todo lo que el juego ve de MusyX lo calcula la CPU** (fin de muestra por `sal_update_hostplayinfo`, ADSR, macros): la DSP de
   GNT4 (`dspSlave`, HashEctor 0x3AD3B7AC = el ucode **AX** que Dolphin anota como «Naruto 3, Paper Mario TTYD») **solo produce
   audio**. La frontera «lo que ve el juego / lo que suena» cae limpia en el buzón de la DSP (`salStartDsp(dspCmdList)`), en los
   callbacks auxiliares (reverb/eco) y en el búfer de DMA de la AI.
4. Con sonido de verdad el juego **sí ve algo distinto** que con los shims de hoy (voces vivas en +0x840 del personaje, variantes de
   gruñido de `sound_chr_hit_noise`, la cola de sonido, el estado del DTK al acabar una pista), pero **solo en estado del sonido**: no
   he encontrado ningún acoplamiento con la jugabilidad (el RNG se consume igual). Aun así, el hash de T5.80 cambia: **«sonido
   encendido» necesita referencias propias**; «apagado» = los shims de hoy, IGUAL a T5.80.
5. Recomendación: **opción B** — MusyX en C del port dentro de la simulación (estado en RAM de consola, avanzado por la AI-DMA
   virtual de 5 ms), **DSP AX solo en el host** (renderizador fuera de la simulación) y DTK con reloj virtual + decodificador ADP en
   el host; salida SDL3. ≈ 40-46 h en 15-16 tramos.

---

## 1. Qué hace el juego con el sonido

### 1.1 La API de MusyX que llama el juego (todas las llamadas `bl` del asm del juego; el C del port las tiene en las mismas TU)
| Función MusyX | Sitios (`bl`) | Quién | Para qué |
|---|---:|---|---|
| sndSetHooks | 1 | AudioInitMalloc (audio.c, 0x801A754C-) | malloc/free = HSD_Alloc/HSD_Free (el heap de HSD) |
| sndInit | 1 | AudioInit | `(0x20 voces, 0 música, 0x20 efectos, 8 estudios, 0, 0x600000 ARAM)` |
| sndVolume / sndMasterVolume | 1 / 1 | AudioInit / AudioSetVolume | volumen 0x7F; maestro de efectos (0-100 → 0x7A) |
| sndOutputMode | 2 | set_sound_mode (code_800cf300.c) | mono / estéreo (con OSSetSoundMode, stub UNIMPL) |
| sndPushGroup / sndPopGroup | 1 / 1 | fn_800D0794 / fn_800D0720 | cargar/descargar un grupo (`.poo .pro .sdi .sam`; el .sam se sube a la ARAM y se libera) |
| sndSetAuxProcessingCallbacks | 1 | fn_800D01C4 | estudio 0: aux A = **ReverbHI** (lbl_80241CC8), aux B = **Delay** (lbl_80241A78; 250/250/10 ms) |
| sndAuxCallbackPrepareReverbHI / PrepareDelay | 1 / 1 | fn_800D01C4 | crear los efectos auxiliares (C del port ya completo desde el asm) |
| sndAuxCallbackUpdateSettingsReverbHI | 1 | fn_800D0010 (VM, preajustes 1-4) | cambiar la reverb |
| sndFXStartPara | 5 | sound_play (sound_play.c) | efecto: id = byte bajo + base del banco; vol, pan 0x40, estudio 0, ctrl 0x5B y 0x5D |
| sndFXCheck | 6 | fn_800D0680, fn_800D059C, fn_801A7898/7950 (audio.c), chr_act.c (+0x840, ×2) | ¿sigue viva la voz? |
| sndFXKeyOff | 3 | fn_801A7898/7950, chr_act.c | soltar la voz (solo si sndFXCheck ≠ -1) |
| sndFXCtrl | 2 | fn_801A79F0 (ctrl 7 = 0), chr_act.c | silenciar la voz anterior del personaje |

Cadena de un efecto: `sound_queue_add` (25 TU llaman a la cola; 64 entradas, **una reproducción por frame**) → `sound_queue_play` →
`sound_play_a/b` (máscara de canales lbl_802772E8) → `sound_play` → `sndFXStartPara` → lista de voces de 0x21 nodos de 0xC B
(`fn_800D0604`, AudioInit). Tipo 3 de la cola = «parar las voces del efecto fid» (fn_801A7898). SCON4 (SG4JDA) solo toca
`sound_play_c` (callback de sonido de las animaciones de JObj → `blr`); ningún otro parche en MusyX ni en el sonido del juego
(docs/scon4/inventory.csv).

**Quién mira si una voz vive (lo que puede cambiar con sonido real):**
- `chr_act.c` (fn_80017xxx): `+0x840` del personaje = voz de su último gruñido; si sigue viva y llega otro, `sndFXCtrl(7,0)` +
  `sndFXKeyOff` (corta la anterior); cada frame, si ya no vive, +0x840 = -1.
- `sound_chr_hit_noise` (code_80015200.c): **mode = 1 si +0x840 sigue vivo** → `sound_effect_randomize` elige `HSD_Rand()%2`
  (siempre suena) en vez de `%3` con «ninguno». Las dos ramas llaman a HSD_Rand **una vez** (para 0xB5D-F): el RNG no se desfasa;
  cambian +0x828/+0x82C (sonido pendiente) y lo que entra en la cola.
- La lista de voces (fn_800D0604/0680/06E4, fn_800D059C): nodos ocupados mientras la voz vive.
- Nadie espera a que acabe una voz para seguir (ni el modo historia): las únicas lecturas son las de arriba.

### 1.2 MusyX en el DOL y en el port
- DOL (G4NJDA): 26 TU, `.text` 0x801DF8D4-0x801FD7E8 = **122 644 B, 328 funciones**; .bss/.sbss propias de ~0x8025BF50 a
  0x80276920 (≈ 108 KB: synthVoice, dspVoice, tablas de datos, midictrl…), todo dentro del hash .data..bss del lockstep.
- C fuente: `libs/musyx` (AxioDL/musyx @dc56c92, **MIT**, 2.0.3, MWCC GC/1.3.2): **21/26 TU casan** (no casan seq 76,9 %,
  synthmacros 93,9 %, synth_adsr 95,6 %, reverb 16,5 %, hw_volconv 0 %). Es el C del **DOL**, no del port (punteros y estructuras
  nativas de 32 bits big-endian).
- Port (`portcov`, HEAD): **MusyX 22/328 funciones con C (5,0 % de los bytes)**: los shims de `port/src/os/musyx_shim.c`
  (sndInit, sndSetHooks, sndVolume, sndMasterVolume, sndOutputMode, sndSetAuxProcessingCallbacks, sndFXStartPara/Check/KeyOff/
  Ctrl, sndPushGroup/PopGroup) y **C completo desde el asm** de ReverbHICreate/Modify, sndAuxCallbackPrepare/UpdateSettings de
  ReverbHI y Delay, ShutdownDelay; `musyx_mem.c` (salMalloc/salMallocPhysical/salFree). **306 funciones siguen como stubs UNIMPL**
  (116 KB). Las mayores: salBuildCommandList 9720 B (la lista de órdenes de la DSP), macHandleActive 3988 (VM de macros),
  seq* 2,6-2,9 KB c/u (secuenciador: lo llama el tic pero sin canciones), ZeroOffsetHandler/LowPrecisionHandler 1,9 KB,
  salCalcVolume 1776, synthInit 1396, synthHandle 1296, `sndAuxCallbackReverbHI`/`HandleReverb` y `sndAuxCallbackDelay` (el
  procesado de los auxiliares por bloque).
  Por TU sin C (funciones/bytes): synthmacros 51/20 200, seq 17/16 332, hw_dspctrl 14/13 712, synth 25/13 396, snd_midictrl
  35/8976, synthdata 26/7404, synthvoice 21/7196, snd3d 6/6432, HARDWARE.C 40/4112, stream 5/2936, hw_aramdma 11/2812,
  synth_vsamples 5/2456, synth_adsr 7/1984, reverb 3/1904, hw_volconv 1/1776, s_data 4/1348, hw_dolphin 15/1224, resto < 1 KB.
- **Modelo de hoy** («cada efecto termina en cuanto empieza», T5.58): sndFXStartPara da un id nuevo de `vidCurrentId` y
  sndFXCheck dice siempre SND_ID_ERROR. Lo que MusyX hace con memoria **del juego** es fiel (las reservas de sndInit y de los
  «prepare» en el heap de HSD, ≈ 370 KB, mismos tamaños y orden; las estructuras de reverb/eco). Consecuencias vistas por el juego:
  +0x840 vuelve a -1 al frame siguiente, `sound_chr_hit_noise` siempre en mode 0, la lista de voces nunca se llena.

### 1.3 SDK de audio (AI, AR/ARQ, DSP) en el port
| Pieza | Estado en el port | Nota |
|---|---|---|
| ARAM + ARQ (`port/src/os/aram.c`) | 16 MiB del host; `ARQPostRequest` copia en el acto y llama al callback | lo usan SLIB (fn_80010B54…) y lo usará MusyX (aramUploadData) |
| ARInit, ARQInit, **ARAlloc** (×3), ARGetBaseAddress, ARGetSize | **stubs UNIMPL** (en tolerante devuelven 0; los 75 escenarios de T5.80 los alcanzan: ARAlloc 3 llamadas) | En la consola ARAlloc da 0x4000, 0x604000, 0x704000; en el port **0**, así que la base de ARAM de SLIB (`lbl_8027701C`, .sbss) es 0 y no 0x604000. **Con MusyX real subiendo muestras a 0x4000-0x604000 chocaría con SLIB**: hay que implementar ARInit/ARAlloc (cambia lbl_8027701C → solo con sonido encendido). |
| AIInit, AIInitDMA, AIStartDMA, AIRegisterDMACallback, AISetDSPSampleRate | **stubs UNIMPL** | La AI-DMA es el reloj de MusyX (bloques de 0x280 B = 160 muestras estéreo ≈ 5 ms) **y también la usa el vídeo** (`movie_sub_HVQM.c`: AIInitDMA, AIRegisterDMACallback ×2, AIStartDMA): tiene que ser una pieza común (agente C). |
| AI-stream (`port/src/os/ai.c`) | C mudo: volúmenes y estado; **la cuenta de muestras no avanza**, el callback de AI no se llama nunca | estado en estáticas del host (`ai_count`, `ai_callback` puntero del host): no serializable → moverlo a GOS_STATE |
| DVD-stream (ai.c) | cola de órdenes, cada una acaba un campo de VI después; estado en RAM de consola 0x81FF0200 | la posición no avanza; «¿suena?» = 1 mientras esté preparado → **una pista nunca acaba** |
| DSPInit, DSPAddTask, DSPSendMailToDSP, DSPCheckMail… | stubs UNIMPL (no se alcanzan: sndInit es shim) | el buzón de MusyX es la frontera de la DSP |
| OSSetSoundMode | stub UNIMPL | trivial |

### 1.4 DSP: el microcódigo y qué espera el juego de ella
- `dspSlave` (.data 0x80220B00, 0x1EC0 B = 7872 B; `dspSlaveLength` 0x1EC0): **HashEctor 0x3AD3B7AC** (sha1 bc1e0a75…). En
  Dolphin (UCodes.cpp, GPL-2.0-or-later) ese CRC está en la lista del `AXUCode`: «Naruto 3, Paper Mario - The Thousand Year
  Door». El `_PB` de MusyX (`libs/musyx/include/musyx/voice.h`, 0xBC + LPF) es el bloque de parámetros de AX «nuevo» de GC (con
  LPF; el `ConvertMixerControl` moderno de Dolphin). Órdenes: lista de órdenes en RAM (`dspCmdList`), correo `0xBABE0000|tamaño`
  + dirección; 5 ms por lista (5 × 32 muestras a 32 kHz).
- **Lo que la CPU de MusyX relee de lo que escribe la DSP** (comprobado en hw_dspctrl.c/HARDWARE.C): `pb->addr.currentAddress`
  → `dsp_vptr->currentAddr`, que solo usa `hwGetPos` → **solo streams y muestras virtuales** (GNT4 no tiene: las 2520 muestras
  son ADPCM tipo 0). El **fin de una muestra sin bucle** lo decide la CPU con su propia cuenta (`sal_update_hostplayinfo`:
  posición += tono·32 por bloque; `playInfo.posHi >= length` → HW_MESSAGE_SAMPLE_END); el fin por envolvente, `adsrHandle` (CPU).
  Los `dpop` que devuelve la DSP solo se suman en la lista de órdenes siguiente (audio). **Conclusión: nada de lo que decide MusyX
  (voces vivas, ids, mensajes a las macros) depende de la salida de la DSP.** La DSP puede vivir entera fuera de la simulación.
- Lo que la DSP sí escribe en la RAM de la consola (y por tanto en el hash si se emula dentro): los PB (posiciones, estado ADPCM,
  últimas muestras, dpop), el búfer de DMA de la AI (4 × 0x280 B) y los búferes auxiliares A/B que procesan, en la CPU,
  `sndAuxCallbackReverbHI`/`sndAuxCallbackDelay` (líneas de retardo en el heap de HSD, en float). Todo eso es **audio**.
- El tic de MusyX en la consola: interrupción de AI-DMA cada 5 ms → `salCallback` → `snd_handle_irq` (con interrupciones
  activadas): `salCtrlDsp` (construye la lista con `salGetStartDelay()` = µs desde la última interrupción: tiempo de reloj),
  aux, synth/macros/seq/3D/streams. Frecuencias reales del hardware (las de Dolphin): AI-DMA 54 MHz/1686 ≈ **32 029 Hz**, AI-stream
  54 MHz/1124 ≈ **48 043 Hz** (a confirmar en el código de Dolphin al implementar).

### 1.5 Datos de sonido en la ISO (medidos con `grupos.py`)
- Formato MusyX «de GC» en 4 ficheros por banco, **dentro de los .fpk** (comprimidos con el LZS de fpk_ref.py salvo el .sam):
  `.pro` (proyecto: cadena de GROUP_DATA de 0x28 B), `.poo` (pool: macros, curvas, mapas, capas), `.sdi` (directorio de muestras,
  entradas SDIR_DATA de 0x20 B, cabecera con frecuencia/formato), `.sam` (las muestras, a la ARAM).
| | G4NJDA | SG4JDA |
|---|---:|---:|
| bancos (= grupos, todos tipo 1 = efectos; **0 canciones**) | 98 | 102 (+4 sueltos `chr/{hin,kak,sas,zab}/3000.*`, que pisan los del fpk) |
| efectos (FX_TAB) | 4353 | 4689 |
| muestras | 2520 (todas DSP-ADPCM) | 2771 (todas DSP-ADPCM) |
| frecuencias de muestra | 18 000 Hz ×2416, 15 000 ×96, 10 000 ×8 | + 17 a 32 000 Hz |
| bytes de .sam | 32,9 MB | 35,7 MB |
- Por carpeta (G4NJDA): `fpack/chr/*3000.fpk` 40 bancos (uno por personaje, 84 efectos cada uno; 1913 muestras, 22,1 MB;
  los `*3000.fpk` de personaje son solo sonido, 37 KB-779 KB), `fpack/stg` 31 bancos (4,0 MB), `fpack/unite` 15 (1,2 MB),
  `fpack/story` 4 (1,4 MB), `game3000/3003/3005/0001/0007` y `cmn0000` (sistema: grupos 0x51, 0x55, 0x4D al arrancar, fn_800D02B0).
  El .sam mayor: 1,16 MB; caben de sobra en los 6 MB de ARAM de MusyX.
- **Música:** `audio/bgm/m000-m151.trk`, **110 pistas, 956,5 MB** (950,1 MB en SCON4: 6 pistas cambiadas), formato **ADP de
  DTK** (bloques de 32 B: 4 B de cabecera + 28 muestras estéreo de 4 bits; cabecera `23 23 23 23…` vista en m000), **≈ 4,84 h** a
  48 kHz (17 437 s). Combates 3-6 min; m002-m006 jingles de 4-11 s; m100-m151 de 30-160 s (escenas). `get_song` (sound_song.c):
  ids 0-21, 40-71, 80-82 con nombre y bandera de bucle (bucle = DTK modo 2, repetir la pista entera); el resto `m%03d` sin bucle.
- Vídeo: `movie/*.h4m` (4, 183 MB) llevan su propio audio (HVQM4, `hvqm4/decsnd`) por la AI-DMA: es del agente C, pero comparte la
  salida.

### 1.6 La música: solo DTK
No hay ninguna llamada a sndSeq*/sndStream* y no hay grupos de canción: **toda la música es DTK** (AI-stream + DVD-stream).
`dtk.c` (C del port completo: cola de pistas, estados, callbacks) sobre el backend mudo de ai.c. Estado del DTK que relee el
juego: `lbl_8027729C` (0 parado, 1 sonando, 2 pausa, 3 cambiando) en `get_song` y `fn_800CEE30`; `fn_800CE7C4` compara la
última pista pedida. Con la cuenta de muestras quieta, las pistas sin bucle **nunca acaban** y el estado se queda en 1. En la
consola: cada 48 000 muestras (≈ 1 s) el callback de AI pregunta la posición; al acabar el stream («¿suena?» = 0) pasa a la
siguiente o, en bucle, **re-prepara la misma desde el principio (hueco audible de hasta ~1 s)**. Mientras el DTK está en 3, la
petición de música de la cola devuelve 0 y **ocupa el turno de un frame de la cola de efectos** (sound_queue_play): el estado del
DTK retrasa efectos. Todo eso es estado del sonido, determinista si el reloj es virtual.

### 1.7 Dónde se alcanza
SOUND_Init al arrancar (los 75 escenarios); efectos en menús, combate, historia; la música en todas las escenas; la reverb por la
VM (fn_800D0010). Es decir: **todo el juego**.

---

## 2. Referencias externas
| Referencia | Licencia (comprobada) | Qué aporta | Uso |
|---|---|---|---|
| **AxioDL/musyx** (espejo `musyx.git`, HEAD dc56c92 = la de libs/musyx) | **MIT** (LICENSE, «Copyright 2023 Axiomatic Data Laboratories») | (a) el C de MusyX 2.0.x que casa con el DOL (base del C del port); (b) **backend de PC** que libs/musyx no importó: `hw_pc.c` (814 líneas: `salCtrlDsp` en C = mezclador que sustituye a la DSP: remuestreo polifase sinc de 32 taps, rampas, ITD, aux a 32 kHz, despop), `hw_pc_decode.c` (DSP-ADPCM), `hw_pc_rate.c`, `hw_pc_output.c`, `hw_pc_assets.c` (valida .pro/.poo/.sdi/.sam de GC crudos), `hw_pc_sdl.c` (**SDL3**, hilo propio), API `sndPCRender` sin reloj de pared, reloj de control de 5 ms entero. Rehecho en sept. 2026 («Sdl3 (#14)», «Fix resampler filter centering»). Por defecto compila 2.0.0. | **código** (MIT ⊂ GPL-3.0+): el C de MusyX para portar; el decodificador ADPCM y, si se quiere, el mezclador como referencia del renderizador; fila nueva en PROVENANCE para lo que se importe del backend PC |
| **Dolphin** (sin espejo; consultado en la web: `Source/Core/Core/HW/DSPHLE/UCodes/UCodes.cpp`, `AX.cpp`, `AudioCommon/Mixer.cpp`) | **GPL-2.0-or-later** (SPDX en cada fichero) → compatible con GPL-3.0-or-later | HLE del ucode AX (procesado de PB, 5 × 32 muestras, mezcla y aux, `HasLpf`, `ConvertMixerControl`), ADP de DTK (StreamADPCM), frecuencias reales de la AI; volcado WAV separado de DSP (DMA) y DTK (`StartLogDSPAudio`/`StartLogDTKAudio`) | **referencia y oráculo**; se puede copiar con fila en PROVENANCE si conviene (GPL-2.0+). Los coeficientes del SRC polifase vienen de la ROM de coeficientes de la DSP (`dsp_coef.bin`): **no** copiar ROMs de Nintendo; tabla propia |
| ModernGekko (espejo) | GPL-3.0 | solo registros MMIO de AI/DSP y temporización de la DMA (`AudioDmaPeriod`), sin DSP | referencia menor |
| dusklight (espejo) | CC0 | JAudio de Zelda TP (otro motor); en PC se salta la DSP (`#if TARGET_PC return`) | nada para MusyX |
| aurora (espejo) | MIT | sin audio (solo `dsp.h` y THPAudio) | nada |
| zeldaret/tp (espejo) | CC0 | firmas del SDK ai/ar/arq/dsp (ya usadas en ai.c) | referencia de firmas |
| doldecomp/gnt4, melee, KAR | **sin licencia** | — | solo mirar, nunca copiar |
| VitaSDK (`~/vitasdk`) | — | **libSDL3.a** presente (audio por SceAudio) | salida de la Vita |

---

## 3. Opciones de diseño

### Opción A — «Observador»: el sonido fuera de la simulación
Los shims de hoy no cambian (el juego sigue viendo cada efecto acabado al instante y el DTK sin fin). Un grifo en los shims
(sndFXStartPara/KeyOff/Ctrl/Volume, Push/PopGroup, volúmenes y órdenes del DTK) manda eventos a una instancia **nativa** de
MusyX en el host (AxioDL compilado `MUSY_TARGET_PC`, con sus datos de grupo copiados de la RAM) y a un reproductor DTK con reloj
del host; SDL3.
- **Pros:** el lockstep sigue IGUAL a T5.80 con el sonido encendido; rollback trivial (eventos con número de frame, sin estado);
  poco código propio (≈ 18-22 h).
- **Contras:** **no es lo que haría la consola**: los gruñidos nunca se cortan (el juego no hace KeyOff porque cree la voz
  acabada) y se solapan; `sound_chr_hit_noise` calla 1/3 de las veces donde la consola suena; la lista de voces nunca se llena;
  pistas sin bucle que en la consola acaban y en el port «siguen» (estado); el bucle con hueco no se reproduce. MusyX del host en
  memoria del host: dos copias de los datos. El mezclador de AxioDL (sinc de 32 taps por voz) es caro en el A9.
- Windows: igual que Linux. Vita: mezclador a abaratar (taps).

### Opción B — «MusyX fiel en la simulación, DSP en el host» (RECOMENDADA)
- **Simulación (lo que ve el juego):** el C de MusyX **portado al estilo del port** (estructuras DISC_STRUCT big-endian en su
  .bss del DOL y en el heap de HSD, punteros de consola, FP con las macros de ppcfp.h) desde libs/musyx (MIT) y validado contra el
  asm con ppcdiff; el tic lo da una **AI-DMA virtual** (OSAlarm cada 160 muestras a 32 029 Hz en tiempo virtual, como ya hace
  ai.c con el DVD-stream), que es la misma pieza que necesita el vídeo. `salStartDsp` no ejecuta la DSP: **copia la lista de órdenes
  y los PB/patchData (≈ 11 KB por tic) a una cola numerada** para el host. Los callbacks auxiliares no se ejecutan en la
  simulación (sus parámetros van en la copia). ARInit/ARAlloc/ARQ fieles; los .sam suben a la ARAM del port. DTK: la cuenta del
  AI-stream avanza con el tiempo virtual (48 043 Hz), el DVD-stream sabe la longitud de la pista y responde «ya no suena» al pasar
  el final: el DTK pasa de pista, se para o repite **como en la consola**. Estado AI movido a GOS_STATE (serializable).
- **Host (lo que suena):** renderizador **AX** (HLE de los PB como Dolphin: ADPCM, SRC polifase de 4 taps con tabla propia / lineal,
  envolvente, mezcla L/R/S + aux A/B, rampas por ms), la reverb HI y el eco (C de MusyX, float del host), volumen maestro; DTK:
  decodificador ADP que lee la ISO; mezcla en SDL3 (un stream de 32 029 Hz y otro de 48 043 Hz sobre el mismo dispositivo: SDL3
  remuestrea y mezcla). Hilo del host; nunca escribe en la RAM de consola.
- **Pros:** el juego ve lo que vería en la consola (voces vivas, cortes, gruñidos, DTK); determinista (tiempo virtual), serializable
  (todo en RAM de consola o GOS_STATE); la parte cara (mezcla) en otro hilo/núcleo; el renderizador no puede tocar la simulación;
  apagado = shims de hoy (IGUAL a T5.80).
- **Contras:** portar ~65-75 KB de MusyX útil (de 116 KB sin C) al estilo del port; referencias nuevas «con sonido»; la RAM de la
  simulación difiere de la consola en el audio (PB devueltos por la DSP, búfer de la AI, búferes aux: ceros), documentado.
- Coste ≈ 40-46 h (tabla del §6). Windows: SDL3 + MinGW, sin nada específico. Vita: el tic de MusyX entra en el presupuesto de la
  simulación (estimación sin medir: 3-8 % de un núcleo a 444 MHz); el renderizador va en otro núcleo con el SDL3 de Vita.

### Opción C — Emular la DSP dentro de la simulación (HLE AX como Dolphin, o LLE)
Como B, pero la DSP corre en la simulación y escribe en la RAM como la consola (PB, DMA, aux; los callbacks de reverb/eco sobre
los búferes de verdad).
- **Pros:** RAM idéntica a la de una consola (salvo el SRC si no se tiene la ROM de coeficientes).
- **Contras:** la mezcla entera (y la reverb en float) dentro de la simulación: cara en la Vita y en cada re-simulación del rollback,
  y para nada que el juego lea (§1.4); LLE además necesita las ROM de la DSP. +12-18 h sobre B.

**Recomendación: B.** El análisis de §1.4 deja la frontera natural en el buzón de la DSP: B da la fidelidad de C en todo lo que
el juego decide, al coste de A en la simulación. Variante útil de B como **puente y oráculo** (no como producto): el modo híbrido de
T5.66 (asm interpretado sobre la RAM del port, `tools/pad/hibrido.patch`, árbol privado) puede ejecutar el MusyX ORIGINAL en
escritorio mientras se porta el C, y es el oráculo de conjunto del C (§4).

---

## 4. Oráculos y validación
| Pieza | Oráculo | Exactitud esperada |
|---|---|---|
| Cada función de MusyX en C del port | **ppcdiff** contra el asm del DOL (el asm ES MusyX), con mutaciones; hace falta un modo dirigido «musyx» (synthVoice/dspVoice/PB coherentes, grupos cargados) | **bit a bit** (0 DISTINTOS) |
| MusyX entero en la simulación | **modo híbrido**: MusyX del DOL interpretado sobre la RAM del port frente al C, hash de estado por frame en N escenarios (como la «comparación en contexto» de T5.67) | **idéntico** frame a frame |
| Apagado | `tools/verify/lockstep.sh` 75 × 4 contra T5.80 con `SCON4_SONIDO` sin poner | **IGUAL** (no negociable) |
| Encendido | referencias nuevas «con sonido» (75 escenarios) generadas por el port; después: con/sin dispositivo de audio (SDL «dummy», WAV, nulo), con/sin ventana, Linux = Windows | **IGUAL** entre variantes (el host no entra) |
| Encendido vs apagado | comparar la parte de juego (escena, frames, posiciones, vida; `tools/verify/estados.py` si lo cubre) | igual: §1.1 dice que solo cambia estado del sonido; si no, es un hallazgo |
| Vidas de las voces y DTK frente a la consola | **T-DOL en Dolphin** (perfil propio, nunca ~/.config): ganchos en sndFXStartPara (fid, frame), en la liberación de voz (vidRemoveVoiceReferences/salDeactivateVoice), en fn_800CE224 (eventos del DTK) y +0x840 por frame; comparar con el port | ±1 tic de 5 ms (la fase del tic respecto al frame depende de la temporización de CPU de Dolphin y de `salGetStartDelay`; en el port es tiempo virtual) |
| Audio de MusyX | volcado WAV de la DSP de Dolphin (HLE AX) frente al WAV del renderizador del port (`SCON4_AUDIO_WAV`, sin altavoz): alineación por correlación de arranques, distancia espectral (STFT log) por ventana, energía por evento | **no** bit a bit (tabla de SRC propia; Dolphin HLE tampoco es el hardware); ADPCM sí es exacto |
| Audio del DTK | volcado WAV de DTK de Dolphin frente al del port | **bit a bit** en el PCM decodificado (ADP es entero), salvo desplazamiento de inicio y volumen |
| Escucha | el usuario, con la sesión con sonido lanzada por el orquestador | — |

La garantía de que el lockstep no cambia: (1) el apagado no toca nada (los shims de hoy siguen siendo el camino «apagado», elegido al
arrancar, nunca a mitad); (2) el renderizador recibe copias y no tiene acceso de escritura a la RAM de consola (revisión de código +
el hash con y sin dispositivo); (3) el tiempo es virtual: nada del reloj de pared ni del dispositivo de audio entra en la simulación
(el ritmo lo siguen marcando VI y el limitador; si el audio se queda corto, silencio, nunca esperar al dispositivo).

**Rollback (objetivo 4, escritorio):** el estado de MusyX y del DTK queda en la RAM de consola/GOS_STATE → la instantánea ya lo
cubre. El renderizador consume los tics por número: en una re-simulación, los tics ≤ al último emitido no se vuelven a emitir; las
voces del renderizador van por (dirección de PB, generación/vid) y, si la línea corregida difiere, cortan con una rampa corta. No hay
que «des-sonar».

---

## 5. Decisiones para el usuario
1. **Modelo del sonido: B (fiel, recomendado) o A (observador, más rápido pero distinto de la consola en gruñidos, cortes y
   música).** Recomiendo B: es lo que el juego espera, y la frontera de la DSP lo deja barato en la simulación.
2. **Interruptor y referencias:** `SCON4_SONIDO` (y su opción en el menú del port): apagado = hoy (verificación IGUAL a T5.80);
   encendido cambia el estado del juego **como en la consola** y tiene su propio juego de referencias. ¿Encendido por defecto al jugar
   con ventana y apagado en los guiones de verificación (con una pasada «con sonido» propia)? Recomiendo que sí.
3. **Frecuencias reales (32 029 / 48 043 Hz, como Dolphin) o nominales (32 000 / 48 000).** Recomiendo las reales: casan con Dolphin
   y la cuenta del DTK decide cuándo acaba una pista.
4. **Bucle de la música:** fiel (la consola re-prepara la pista: hueco de hasta ~1 s) en la simulación sí o sí; ¿y en lo que suena,
   fiel o «sin hueco» (el renderizador encadena la pista; no cambia la simulación)? Recomiendo fiel por defecto y «sin hueco» como
   opción.
5. **Remuestreo:** polifase de 4 taps estilo AX con tabla propia (fiel y barato; lineal en la Vita si hace falta) o el sinc de 32
   taps de AxioDL (más limpio, caro en el A9). Recomiendo el de 4 taps.
6. **Latencia:** cola de ~40-60 ms (la del adaptador SDL de AxioDL es ≤ 40 ms). Si el juego va lento (Vita), silencio y no estirar.
7. **ARAM fiel con sonido** (ARAlloc 0x4000/0x604000/0x704000 como la consola; mueve la base de ARAM de SLIB): solo en encendido.
   Alternativa: ARAM de MusyX aparte en el host y ARAlloc a 0 siempre. Recomiendo la fiel (encendido ya tiene referencias propias).
8. **Dolphin para los oráculos de audio** (headless, perfil en build/, volcado WAV de DSP y DTK; HLE, sin ROM de la DSP). ¿Permiso para
   ejecutarlo en los tramos de validación? Necesario para la parte «frente a la consola».
9. **Vita:** si el tic de MusyX no cabe en el presupuesto, ¿sonido reducido (menos voces, sin reverb/eco) o el modelo A solo allí?
   Recomiendo decidirlo tras medirlo (tramo de la Vita).
10. **Orden dentro de F8:** recomiendo la música DTK primero (barata, se oye pronto: 2-3 tramos) y luego MusyX.

---

## 6. Propuesta de tramos (opción B; ≤ 3 h cada uno)
| Tramo | Contenido | h | Depende | Usuario delante |
|---|---|---:|---|---|
| T8.s1 | Interruptor `SCON4_SONIDO`; **AI-DMA virtual común** (AIInit/InitDMA/StartDMA/RegisterDMACallback, OSAlarm cada 160 muestras a 32 029 Hz; la usa también el vídeo); AI-stream con cuenta en tiempo virtual (48 043 Hz) y su estado a GOS_STATE; ARInit/ARAlloc/ARQInit fieles (solo encendido); tests; lockstep 75×4 apagado IGUAL | 3 | — | no |
| T8.s2 | DTK simulado: el DVD-stream conoce la longitud, la posición avanza, «¿suena?» = 0 al final; fin de pista, siguiente/parar/repetir; escenarios cortos con jingles (m002-m006) y bucle; ppcdiff de lo tocado | 2,5 | s1 | no |
| T8.s3 | Salida: módulo de audio del host con SDL3 (opcional como `SCON4_SDL`), cola numerada de bloques, `SCON4_AUDIO_WAV`; decodificador ADP del DTK leyendo la ISO; volumen del AI-stream | 3 | s2 | **sí** (escuchar música, al final) |
| T8.s4 | MusyX C (1/6): cabeceras del port (synthVoice, DSPvoice, _PB, tablas, GROUP/FX/SDIR) como DISC_STRUCT; snd_init, HARDWARE.C (hw*), hw_memory, s_data (push/pop reales, subida a la ARAM), synthdata; modo dirigido «musyx» de ppcdiff | 3 | s1 | no |
| T8.s5 | MusyX C (2/6): synthvoice (vids), synth.c (synthStartSound, synthFXStart, handlers, synthHandle, synthVolume) | 3 | s4 | no |
| T8.s6 | MusyX C (3/6): synthmacros (VM de macros, macHandleActive, macStart…) parte 1 | 3 | s5 | no |
| T8.s7 | MusyX C (4/6): synthmacros parte 2 + synth_adsr + snd_midictrl (sndFXCtrl, inpSetMidiCtrl, _GetInputValue) | 3 | s6 | no |
| T8.s8 | MusyX C (5/6): hw_dspctrl (salInitDspCtrl, **salBuildCommandList** 9,7 KB) + hw_volconv (salCalcVolume) | 3 | s7 | no |
| T8.s9 | MusyX C (6/6): lo que el tic llama sin uso en GNT4 (seqHandle/seqInit, streamHandle, s3dHandle, vsHandle: rutas vacías en C, lo demás stub explícito), snd_service, snd_math; la API (sndFXCheck/KeyOff/Ctrl reales); el tic de 5 ms; `salStartDsp` = copia a la cola | 3 | s8 | no |
| T8.s10 | Oráculo de conjunto: modo híbrido (MusyX del DOL interpretado) frente al C, hash por frame en ~10 escenarios; **referencias «con sonido»** (75) y comprobación encendido/apagado de la parte de juego | 3 | s9 | no |
| T8.s11 | Renderizador AX en el host (1/2): ADPCM, SRC 4 taps/lineal, envolvente, mezcla L/R/S, rampas por ms, órdenes de actualización (patchData) | 3 | s9, s3 | no |
| T8.s12 | Renderizador (2/2): aux A/B con ReverbHI y Delay en el host, despop, mono/estéreo/surround, maestro; mezcla con el DTK | 3 | s11 | **sí** (escuchar combates y menús) |
| T8.s13 | Oráculos frente a Dolphin: T-DOL (vidas de voces, eventos del DTK) y volcados WAV de DSP y DTK frente a los del port; informe | 3 | s12 | no (permiso para Dolphin) |
| T8.s14 | Windows (MinGW, SDL3 audio, hilo) + lockstep «con sonido» en Windows = Linux | 2 | s12 | no |
| T8.s15 | Vita: medir el tic de MusyX en scon4-banco; renderizador en otro núcleo con el SDL3 de Vita; plan B si no cabe | 3 | s12 | sí (escuchar en la Vita) |
| (T8.s16) | Rollback: tics numerados en la cola, no re-emitir, voces por (PB, vid) — se puede dejar para el objetivo 4 | 2 | s12 | no |
**Total: 44,5 h (42,5 sin s16).** Los de MusyX C (s4-s9) pueden ir con 2-3 agentes en paralelo por TU si se fijan antes las
cabeceras (s4). La música (s1-s3, 8,5 h) se oye sin MusyX. Para la opción A la cuenta sería ≈ 18-22 h (s1-s3 + import del backend
PC + grifo de eventos + Windows/Vita).

---

## 7. Riesgos y lo que no he podido averiguar
- **Referencias «con sonido»:** con B el hash cambia (MusyX en .bss y heap, +0x828/+0x840, cola de sonido, DTK); T5.80 solo vale
  para el apagado. Si se encontrara algún acoplamiento con la jugabilidad que no he visto, la comparación encendido/apagado de s10 lo
  sacará.
- **ARAlloc a 0 hoy:** con MusyX real y ARAlloc stub, las muestras (0x4000-0x604000) y la caché de SLIB (desde 0) se pisarían y
  cambiaría el juego. ARInit/ARAlloc tienen que ir antes que nada (s1).
- **El vídeo comparte la AI-DMA** (cambia el callback durante las películas): la AI-DMA del port tiene que ser una pieza común y la
  salida tiene que saber si el búfer lo llena el renderizador (MusyX) o la RAM (vídeo). Coordinar con el agente C.
- **No casan 5 TU de MusyX** (seq, synthmacros, synth_adsr, reverb, hw_volconv): su C de libs/musyx no es exactamente el del DOL;
  el C del port sale del asm con ppcdiff (synthmacros y hw_volconv están en el camino caliente).
- **Coste en la Vita sin medir.** El tic de MusyX entra en la simulación, que ya va 2-5× por encima del presupuesto. Estimación
  3-8 % de un núcleo; se mide en s15.
- **Fase del tic frente a Dolphin:** `salGetStartDelay` usa el reloj (µs desde la última interrupción) para el arranque fino de las
  voces; en el port es tiempo virtual (determinista), en Dolphin depende de su temporización de CPU → comparaciones con ±1 tic.
- **Coeficientes del SRC:** los de la ROM de coeficientes de la DSP no se pueden usar; ¿son los del `dsp_coef.bin` que trae Dolphin
  libres? No lo he comprobado. Tabla propia (o lineal) y comparación espectral.
- **Frecuencias exactas de la AI** (54 MHz/1686 y /1124) de memoria: confirmarlas en el código de Dolphin al implementar s1.
- No he medido cuántas voces suenan a la vez en un combate de 4 (para el coste del renderizador): el shim tiene un contador bajo
  `-DSCON4_MUSYX_STATS`, pero no he recompilado (regla del tramo).
- El backend PC de AxioDL compila MusyX 2.0.0 por defecto (GNT4 es 2.0.3): para A habría que ajustarlo; para B solo se toma como
  referencia.
- Estado del AI-stream en estáticas del host (ai.c): hoy no rompe nada, pero no es serializable (rollback): moverlo en s1.
