<!-- RKO (18/11/26 22:03) — T8.9: MusyX en C del port, 1/6 (cabeceras, arranque, grupos, ARAM, la DSP virtual y el oráculo híbrido) -->
# F8 · MusyX en C del port (T8.9-T8.14)
<!-- RKO (19/11/26 23:38) — T8.15: §9, el sonido encendido verificado (referencias con sonido, juego encendido/apagado, oráculo de 30) -->
<!-- RKO (19/11/26 16:23) — T8.14: §8, MusyX entero en C y el sonido encendido sin interruptor -->
<!-- RKO (19/11/26 11:29) — T8.13: §7, el control de la DSP, el volumen, los servicios y la referencia nueva -->
<!-- RKO (19/11/26 08:55) — T8.12: §6, el resto de las macros, synth_adsr, snd_synthapi y snd_midictrl -->
<!-- RKO (19/11/26 03:23) — T8.11: §5, la VM de macros (parte 1) -->
<!-- RKO (19/11/26 01:19) — T8.10: §4, las voces y el sintetizador -->

Plan en la ADR 007 (opción B, **sonido fiel**; decisiones técnicas 7-8). Inventario en `docs/f8/sonido.md` §1.2-§1.4. La base del audio
(AI, ARAM, `SCON4_SONIDO`) en `docs/f8/audio.md`. Datos de trabajo en `build/t89/` (informes de A, B, C y R en `build/t89/orq/`).

## 1. T8.9: la base (18/11/26)

**112 funciones con C del port** (≈ 21,6 KB): las de MusyX que arrancan el sonido y cargan los datos, más el SDK de la DSP.

| Quién | TU | Funciones | Qué es |
|---|---|---|---|
| A | `synthdata.c` | 26 | tablas de macros, curvas, mapas, capas, directorios de muestras y efectos; búsquedas por `sndBSearch`; `dataInit` |
| A | `s_data.c` | 6 | la pila de grupos (`dataInitStack`, `InsertData`), **`sndPushGroup`/`sndPopGroup` reales**, `seqPlaySong`/`sndSeqPlayEx` |
| B | `snd_init.c` | 1 | **`sndInit` real** (con `DoInit` incrustada) |
| B | `HARDWARE.C` | 40 | `hwInit`, el tic `snd_handle_irq`, las voces (`hwInitSamplePlayback`, `hwSetADSR`, `hwSetVolume`, `hwSetPitch`…), las muestras en la ARAM, `sndSetHooks` |
| B | `hw_aramdma.c` | 11 | la ARAM de MusyX: `aramInit`, la cola de subidas por ARQ, `aramStoreData`/`aramRemoveData`, búferes de stream |
| C | `hw_dolphin.c` | 15 | `salInitAi`, `salInitDsp`, `salCallback` (el tic de la AI DMA), `salCtrlDsp`, `salGetStartDelay`, las IRQ |
| C | SDK `dsp.c`, `dsp_task.c`, `dsp_debug.c` | 12 | `DSPAddTask`, el buzón, `__DSPHandler`, la cola de tareas (desde tp, CC0) |

Portcov: **MusyX 118/328 funciones (18,8 % de los bytes**; antes 22/328, 5,0 %), SDK 54,2 % de las funciones; **86,9 % del DOL** (bytes).

### 1.1 Las cabeceras: `port/include/musyx/mx_tipos.h` (generada)
Los tipos de MusyX tal como están en la RAM de consola (`DISC_STRUCT` big-endian, punteros `DISC_PTR`, punteros a función `gmem_u32`,
`u64` alineados a 4 como en MWCC, `#pragma pack` de synth.h y seq.h) se **generan** desde libs/musyx con `tools/musyx/cabeceras.py
generar` (gcc -E con `MUSY_TARGET_DOLPHIN` y 2.0.3; solo tipos y constantes). `cabeceras.py sonda DIR` compila la misma lista de
`sizeof`/`offsetof` con MWCC GC/1.3.2 sobre las cabeceras originales y con GCC sobre las del port y las compara: **113 tipos, 1046
comprobaciones, 0 distintas**. Está en `tools/check.sh` (paso [9]: además falla si `mx_tipos.h` no está al día). Dos trampas que la sonda
cazó: `unsigned long`/`size_t` miden 8 en el host (van a `u32`) y los `#pragma pack(push, 1)` de seq.h.

`port/include/musyx/mx_port.h` es el contrato: un fichero por TU en `port/src/musyx/`, variables del DOL por su nombre, `DP`/`GADDR`/
`GFNCALL`, `ppcfp.h`, nada del host. Prototipos por TU: `mx_data.h` (A), `mx_hw.h` (B), `mx_dolphin.h` (C).

### 1.2 El interruptor de desarrollo: `SCON4_MUSYX` (hasta T8.14)
Decisión del usuario (18/11/26): el C nuevo **no se usa al jugar hasta T8.14** (si se encendiera ya, caería en lo que aún no tiene C).

| `SCON4_SONIDO` | `SCON4_MUSYX` | MusyX |
|---|---|---|
| sin poner / 0 | — | los shims de T5.58 (lo de siempre; lockstep IGUAL a T5.80). Con `SCON4_MUSYX=c` avisa y no hace nada |
| 1 (o la ventana visible) | sin poner / 0 / `shim` | también los shims (hasta T8.14, el sonido encendido son la música y los shims) |
| 1 | `c` | **el C del port**; lo que aún no tiene C se comporta como un stub UNIMPL (en el árbol híbrido, el asm interpretado) |

`gos_musyx()` / `gos_musyx_fijar()` en `os/sonido.h`; se lee al arrancar con el sonido y no cambia. `sndInit`, `sndSetHooks`, `sndPushGroup` y
`sndPopGroup` son ahora envoltorios: con 0 llaman a su shim (`mxs_*` en `os/musyx_shim.c`) y nada más. Las entradas de la API que siguen en
shim (`sndFXStartPara/Check/KeyOff/Ctrl`, `sndVolume`, `sndMasterVolume`, `sndOutputMode`, `sndSetAuxProcessingCallbacks`) **con `c` no usan el
shim** (`mx_asm` en `musyx_shim.c`). `tools/verify/lockstep.sh` quita `SCON4_MUSYX` del entorno como las demás `SCON4_*`.

### 1.3 La DSP virtual (`port/src/os/dsp_virtual.c`, `port/include/os/dsp.h`; GOS_STATE+0x500-0x57F)
Como la tarjeta virtual de T8.4, **a nivel de órdenes**: el SDK de la DSP es el C fiel y lo que hay debajo es un buzón en tiempo virtual.
- `__DSPRegs[0-5]` viven en `DspVirtual` (0x68 B, big-endian). La DSP lee al instante lo que le manda la CPU (el buzón CPU→DSP aparece
  siempre vacío). Al encender deja 0x8071FEED (la ROM); tras los 10 correos de arranque de `__DSP_boot_task`, **3000 ticks** después llega
  0xDCD10000 (DSP_INIT) → `init_cb`; por cada lista de órdenes (0xBABE0000|tamaño y la dirección), **3000 ticks** después 0xDCD10001
  (DSP_RESUME) → `res_cb` (`dspResumeCallback`: `salDspIsDone`). La interrupción llega por una OSAlarm que llama a `__DSPHandler` con las
  interrupciones cerradas; el armado es atómico (lección de T8.1). Los correos inesperados se cuentan («raros»: 0 en toda la batería).
- **Sin audio** (ADR 007, decisión 7): no lee la lista ni los PB ni escribe en la RAM. El renderizador es de T8.16.
- Las latencias equivalen a un «periodo de DSP» del HLE de Dolphin (36 000 ciclos de CPU); **de memoria, sin comprobar** en su código: queda
  para T8.18 (frente a Dolphin). `salInitDsp` en contexto tarda 3072 ticks (≈ 76 µs, dentro de AudioInit: 0 frames).
- `ai.c`: el fin de un bloque de la AI DMA llama ahora a `__AIDHandler` entre `OSDisableInterrupts`/`OSRestoreInterrupts`, como una
  interrupción (sin eso, `callUserCallback` de `salCallback` dejaba las interrupciones cerradas en el hilo interrumpido). Solo se alcanza con
  la AI DMA arrancada, que hoy solo arranca MusyX con `c`. `DSPInit` pasa de aram.c a dsp.c; `gos_dsp_reset` en `gos_init`.

### 1.4 El modo dirigido «musyx» de ppcdiff (`--mode musyx`, A)
Detalle en `docs/ppcdiff.md` («T8.9»). Fija el sonido y `gos_musyx` a 1, monta bancos reales de la ISO (extraídos en cada ejecución, nunca
versionados) más un **banco sintético** (ningún banco de GNT4 trae curvas, mapas, capas ni canciones: sin él, la cobertura de push/pop se
quedaba en el 69 %), tablas llenas con probabilidad 1/K, voces de la DSP coherentes, y stubs con resultado real (`sndBSearch`, `hwTransAddr`,
`salCalcVolume`, `ARQPostRequest` que completa).

### 1.5 El oráculo híbrido de MusyX y la batería (C)
- **El árbol híbrido** (`build/t89/c/hibconstruir.sh [DESTINO]`: árbol de trabajo + `tools/pad/hibrido.patch` + `hibrido_scon4.diff` +
  `hib_parches.py` + `hib_prep.py`): MusyX sale de la lista de lo prohibido; con `HYB_MUSYX_ASM` las 26 TU de MusyX se interpretan aunque
  tengan C (la **referencia, «asm entero»**: trampolines y `--wrap` de las entradas con C, argumentos en la pila para `sndFXStartPara`, un
  gancho en la espera de `salInitDsp` que gasta busy ticks); sin él, lo que tiene C va en C y lo demás se interpreta.
- **La batería** (`build/t89/c/bateria.sh BIN SALIDA [--hib] [--asm] [--solo …] [--ref DIR]`): 11 escenarios con `SCON4_SONIDO=1
  SCON4_MUSYX=c` (vscom, sg4_vscom, chr_vs_kak_nej, entreno, sg4_entreno, sg4_4p, modo_4p_4p, modo_historia, sg4_modo_historia,
  sg4_modo_entreno_charsel, modo_reglas_opciones; 3000-6000 frames, las tablas de T5.80). Hash por frame (SCON4_PAD_LOG) y, al salir, el de
  la ARAM de MusyX (0x4000-0x604000), su .bss/.sbss/.sdata y la DSP virtual (`mfin.so`). **Referencia `build/t89/c/ref`: dos pasadas 11/11
  iguales** (se conserva hasta T8.15). Control negativo: `hwSetPitch` ·15 → DISTINTO desde el frame 174.
- Con MusyX entero desde el asm, el juego arranca y juega con el sonido encendido: en vscom (3000 frames) 10 015 listas de órdenes, 0 correos
  raros.

## 2. Validación (T8.9)
| Comprobación | Resultado |
|---|---|
| ppcdiff | **0 DISTINTOS** en las 85 que se pueden comprobar así; cobertura 94-100 % (lo que falta: ramas imposibles tras un `srwi`, el reintento con la cola de ARQ llena, el guardado de FPR de `__DSP_debug_printf`, lo que lee MMIO en `DSPAddTask`). A: 1000 casos; B: 2000 con `--strict-nan` |
| Mutaciones | A 94/94 (16 funciones ≥ 0x100 B); B 92/100 por ppcdiff (100 % de las no equivalentes) y 17/17 contra `test_musyx_hw`; C 41/43 contra `test_dsp` (2 equivalentes o inobservables) |
| Pruebas nuevas | `test_dsp` (ctest `dsp`: el buzón, latencias, DSPCR, las 12 ramas de `__DSPHandler`, la cola de tareas, el tic de hw_dolphin; apagado: GOS_STATE intacto) y `test_musyx_hw` (ctest `musyx_hw`: `aramInit`, `aramStoreData`, la cola de ARQ real, `hwSaveSample`/`hwRemoveSample`) |
| **En contexto** | la batería con el C de T8.9 integrado (y lo demás desde el asm): **11/11 IGUAL** a la referencia «asm entero» (C), y R la repitió en 4 escenarios: 4/4 IGUAL; ninguna de las 112 se interpreta ni queda en stub |
| `SCON4_SONIDO=1` sin `SCON4_MUSYX` | igual que HEAD (R, frente a un HEAD compilado aparte: 3 escenarios, 8825 frames, y el UNIMPL) |
| ctest, check.sh | 95/95 (linux-gcc) y 110/110 (linux-gcc-ventana); `tools/check.sh` OK (con el paso [9] nuevo) |
| Dos DOL | OK (el diff no toca el código del DOL); `mwview --diff` 0 |
| **Regresión 75 × 4 sin la variable** | **75 IGUAL** a T5.80 en sin0 (byte a byte), sin, nulo y ven (4 425 260 filas; de 8 en 8, 3498 s), con la misma lista de `--unimpl-portadas` (nada nuevo sale del UNIMPL) |

El callback de ARQ (pendiente de T8.1): **no hizo falta tocar aram.c** (`aramQueueCallback` solo baja `valid` y llama al callback de usuario,
0 en GNT4).

## 3. Resultados del cierre (18/11/26)
Regresión 75 × 4 sin la variable: **75 IGUAL** (sin0 75/75 byte a byte; sin, nulo y ven 75/75 frente a T5.80). ctest 95/95 y 110/110;
`tools/check.sh` OK; los dos DOL OK. R: apto (un aviso duplicado de `SCON4_MUSYX`, arreglado con su parche). Portcov 86,9 % del DOL.

<!-- RKO (19/11/26 01:19) — T8.10: las voces y el sintetizador -->
## 4. T8.10: las voces y el sintetizador (19/11/26)
Datos de trabajo en `build/t810/` (informes de A, B, C y R en `build/t810/orq/`). **46 funciones con C del port** (≈ 20,6 KB), las dos TU
casan con libs/musyx:

| Quién | TU | Funciones | Qué es |
|---|---|---|---|
| A | `synthvoice.c` | 21 | los ids de voz (`vidMakeNew`, `vidGetPublicId`, `vidRemoveVoiceReferences`: el número que guarda el juego en +0x840), la asignación y el robo de voces por prioridad y edad (`voiceAllocateFind`), `voiceFree`, `voiceKill*`, `synthKillVoicesBy*`, las «últimas arrancadas» |
| B | `synth.c` (bloque B) | 14 | `synthInit`, `synthStartSound` (con `StartKeymap`/`StartLayer`: mapas de teclas y capas), `synthFXStart`, `synthFXSetCtrl/14`, `synthSendKeyOff`, el portamento |
| C | `synth.c` (bloque C) | 11 | el tic del sintetizador `synthHandle` (voces, cola de trabajos, eventos y faders incrustados), `LowPrecisionHandler`/`ZeroOffsetHandler` (tono, vibrato, portamento, volumen y panorama de cada voz), `synthAddJob`, `synthVolume`, `synthHWMessageHandler` (el fin de muestra) |

Portcov: **MusyX 164/328 funciones (35,6 % de los bytes)**; **87,9 % del DOL**.

- **El oráculo pasa a `tools/musyx/oraculo/`** (A; README propio): `hibconstruir.sh DESTINO`, `bateria.sh` (con `SLOT=` y `--ref`, por defecto
  `build/t89/c/ref`, que sigue intacta), `compara.py`, `sonido_sin_musyx.sh`, `hib_prep.py`, `hib_parches.py`, `mfin.c` (se compila en la
  salida) y **`hib_pila.py`** (B): el puente del híbrido entre C y asm con argumentos en la pila (`ext[8]` en HybRegs; de C a asm solo para las
  funciones de `ARGS16`, hoy `macStart`, 16 argumentos; leer siempre por encima del marco se salía de la pila en `guest_main`).
- **Mundos nuevos de `--mode musyx`** (docs/ppcdiff.md, «T8.10»): voces `synthVoice` coherentes (`mx_voces`, A), colas de trabajos
  (`mx_trabajos`, C) y, del revisor, **`--mode-opt mxvol`** (volúmenes realistas: sin él, el redondeo de volúmenes pequeños escondía 6
  mutaciones de `ZeroOffsetHandler`).
- **Lo indefinido del asm, reproducido:** una entrada 0xC000 de una capa deja el id con el r28 **del llamador** (`start_layer`/`start_keymap`
  estáticas que lo reciben como parámetro); `voiceAllocate` devuelve la voz (r3 intacto aunque libs/musyx no tiene `return`); con 0 voces se
  escribe `voiceList[-1].next`; `1 << vGroup` con `PPC_SLW` (0 desde 32) y las divisiones entre 0 con `PPC_DIVWU`.
- **Validación:** ppcdiff 0 DISTINTOS en las 46 (1000-10 000 casos, `--strict-nan`; R repitió 12 con otra semilla); mutaciones: A, todas las
  no equivalentes de 150; B 61/61; C 100/111 y, con `mxvol`, 106 (las 2 que quedan, equivalente o con el `hwLowPassFrqToCoef` real). En
  contexto, la batería **11/11 IGUAL** a la referencia «asm entero» (A, B y C por separado y con todo junto; R 4/4). Control positivo de R:
  quitar `macSampleEndNotify` del fin de muestra da DISTINTO en el frame 296.
- **Límite del oráculo (R):** ningún escenario llena las 64 voces ni topa `maxVoices` de forma que importe la edad: el **robo de voces** solo lo
  comprueba ppcdiff (cobertura y mutaciones al 100 %), no la batería.
- **Cierre:** regresión 75 × 4 sin la variable **75 IGUAL** a T5.80 (sin0 byte a byte; 3395 s); ctest 95/95 y 110/110; check.sh OK.
- R: un desplazamiento de un negativo (`curDetune << 16`) pasa a u32 (mismo valor); `synthHandle` con auxiliares MIDI pasaría `&info` del host
  a callbacks del juego: inalcanzable en GNT4 (midi 0xFF en las dos llamadas a `sndSetAuxProcessingCallbacks`).

<!-- RKO (19/11/26 03:23) — T8.11: la VM de macros, parte 1 -->
## 5. T8.11: la VM de macros, parte 1 (19/11/26)
Datos de trabajo en `build/t811/` (informes en `build/t811/orq/`). Cada sonido de MusyX es un **programa de macros** (órdenes de 8 B: tocar una
muestra, esperar, saltar, cambiar tono, volumen o panorama…), y `synthmacros.c` es su intérprete. **Esta TU no casa con libs/musyx** (93,9 %):
**el C sale del asm del DOL**, con libs/musyx solo como guía de nombres. **27 funciones con C del port** (≈ 13,3 KB); las 23 órdenes que
quedan, en T8.12.

| Quién | Funciones | Qué es |
|---|---|---|
| A | 5 | el núcleo: `macHandleActive` (3988 B: el bucle del intérprete, con unas 30 órdenes incrustadas: fin, saltos, esperas, keyoff, tono, trampas, mensajes, prioridad, LFO, variables), `macHandle` (las trampas de hardware), la cola de tiempo (`TimeQueueAdd`) y las listas de macros activas |
| B | 11 | `macStart` (16 argumentos), `macInit`, las notificaciones de fin de muestra, keyoff y pedal, y las órdenes de flujo y muestra (`mcmdWait`, `Gosub`, `Loop`, `PlayMacro`, `AddKey`, `StartSample`) |
| C | 11 | las órdenes de tono, envolvente, panorama y volumen (`mcmdVibrato`, `DoSetPitch`, `mcmdSetADSR*`, `mcmdSetPitchADSR`, `mcmdSetPanning`, `mcmdScaleVolume`, `mcmdEnvelope`, `mcmdFadeIn`, `mcmdRandomKey`) |

Portcov: **MusyX 191/328 funciones (46,4 % de los bytes)**; **88,5 % del DOL**.

- **El hallazgo del tramo (C, censo de los 98 `.poo` de cada ISO):** los bancos de GNT4 y SCON4 **solo usan 6 órdenes de macro**: 0x00 (fin),
  0x07 (espera), 0x10 (tocar muestra), 0x31, 0x38 y 0x59 (grupo de teclas). Todo lo demás de la VM (saltos, bucles, tono, envolventes,
  panorama…) **no lo alcanza el juego**: lo validan ppcdiff y las mutaciones, no el oráculo en contexto. Es fiel igualmente (ningún atajo:
  decisión del usuario, sonido fiel), pero conviene saber qué ha visto cada oráculo.
- **Lo que ejecuta de verdad el juego (R, con gdb en vscom, 3000 frames, y un censo propio que incluye los 4 `.poo` sueltos de SCON4):**
  **todas las macros del juego son la misma plantilla de 5 pasos** (0x38 → 0x10 → 0x07 «esperar para siempre hasta el fin de la muestra» →
  0x31 → 0x00). Se ejecutan `macInit`, `macStart`, `mcmdStartSample` (modo 0, offset 0), `mcmdWait` (solo esa rama: sin ms, azar, keyoff ni
  cola), `macSetPedalState`, `macSampleEndNotify`, `macHandleActive` (solo esos 5 casos), `macMakeActive/Inactive` y `macHandle`. **Nunca:**
  `TimeQueueAdd` (la cola de tiempo), `macSetExternalKeyoff`, `Gosub`, `Loop`, `PlayMacro`, `AddKey` y las 11 de C (≈ 5,6 KB de 13,3 KB). La
  batería ve el camino de la plantilla (R: 3 de 5 mutantes vistos; los otros, uno sobrescrito por `hwSetPriority` en cada tic y uno equivalente
  con offset 0); el resto, solo ppcdiff (cobertura ≈ 100 %) y las mutaciones.
- **El mundo de macros de `--mode musyx`** (A, `mx_macros`): seis programas sintéticos de 64 pasos con todas las órdenes (también las que no
  existen), voces con `addr`/`curAddr`, pila de llamadas, trampas, cola de mensajes y la lista de tiempo ordenada; `dataGetMacro` e
  `inpGetChannelDefaults` con resultado real (si no, el 70 % de los casos «fallan los dos»).
- **Varios agentes en una TU:** `--stub` de ppcdiff no sustituye en el C una función de la propia TU; cada agente validó con una copia de la
  TU con solo su bloque (`--tu` + `--tu-orig`).
- **Validación:** ppcdiff 0 DISTINTOS en las 27 (G4NJDA y, A, también SG4JDA; cobertura 100 % salvo ramas imposibles: el `UnYieldMacro`
  incrustado en `macStart`, la rama negativa tras un `srwi`); mutaciones: A 120/122 (contando 2 «ventana solo C»; las 2 que faltan, equivalentes), B 192/203 y C 107/111
  (las que faltan, equivalentes). En contexto, la batería **11/11 IGUAL** (cada bloque por separado y todo junto); solo `mcmdSetKeyGroup` (T8.12)
  sigue desde el asm.

- **Cierre:** regresión 75 × 4 sin la variable **75 IGUAL** a T5.80 (sin0 byte a byte; 3396 s); ctest 95/95 y 110/110; check.sh OK.

<!-- RKO (19/11/26 08:55) — T8.12: la VM de macros parte 2, las envolventes, la API de efectos y los controladores MIDI -->
## 6. T8.12: el resto de las macros, las envolventes, la API de efectos y los controladores MIDI (19/11/26)
Datos de trabajo en `build/t812/` (informes en `build/t812/orq/`). **74 funciones con C del port** (≈ 19,3 KB) en cuatro TU: con esto la VM
de macros queda entera, y el camino de cada efecto, de `sndFXStartPara` a los controladores que lee el tic, ya no pasa por el asm.

| Quién | TU | Funciones | Qué es |
|---|---|---|---|
| A | `synthmacros.c` (bloque final) | 24 | las órdenes que faltaban, **desde el asm**: las 15 `mcmd*Select` (qué controlador MIDI mueve volumen, panorama, reverb, filtro…), `mcmdAuxAFXSelect`/`B`, `mcmdPortamento`, las variables (`varGet`, `mcmdVarCalculation`, `mcmdIfVarCompare`), `mcmdSendMessage`, `mcmdGetVID` y **`mcmdSetKeyGroup`** |
| B | `synth_adsr.c` | 7 | las envolventes ADSR, **desde el asm** (no casa con libs/musyx, 95,6 %: `pow` doble de MSL donde libs usa `powf`, `divwu`, `srawi`) |
| B | `snd_synthapi.c` | 8 | **la API que llama el juego**: `sndFXStartPara` (variádica), `sndFXCheck`, `sndFXKeyOff`, `sndFXCtrl`, `sndVolume`, `sndMasterVolume`, `sndOutputMode`, `sndSetAuxProcessingCallbacks`; sus shims de T5.58 pasan a `mxs_*` (`os/musyx_shim.c`) |
| C | `snd_midictrl.c` | 35 | los controladores MIDI (`inp*`): `inpSetMidiCtrl`/`14`, las RPN, `inpInit`, los valores por canal, `_GetInputValue` y las 15 `inpGet*` que lee el tic, `inpGetAuxA`/`B`, los controladores extendidos (la TU casa con libs/musyx) |

Portcov: **MusyX 257/328 funciones (61,0 % de los bytes)**; **89,4 % del DOL** (las 8 de la API ya contaban por su shim: +66 funciones, no 74).

- **Qué ejecuta de verdad el juego** (censo con gdb de cada agente; lección de T8.11: censo antes de contar con el oráculo):
  - A: de sus 24, **solo `mcmdSetKeyGroup`**, 58 llamadas en los 11 escenarios, todas con `para[0] = 0x00010159` (grupo 1, keyoff, sin
    matar). Las otras 23, solo ppcdiff y mutaciones (cuadra con la plantilla de 5 pasos de T8.11).
  - B: las 8 entradas de la API (`sndFXStartPara` 48-382 por escenario, `sndFXCheck` hasta 2497, `sndFXCtrl`/`KeyOff` en 8 de 11), `adsrSetup`,
    `salChangeADSRState` y `adsrHandle` (52 000-340 000 llamadas). **Las envolventes del juego son siempre lineales, con ataque 0, caída 0 y
    sostenimiento 0x7FFF** (pasan directas a sostenimiento): la liberación (`adsrStartRelease`, `adsrRelease`), el modo DLS,
    `adsrConvertTimeCents` y `adsrHandleLowPrecision` no se ejecutan nunca.
  - C: 19 de 35: `inpSetMidiCtrl` (dos por efecto, los controladores 0x5B y 0x5D que pone `sndFXStartPara`; en SCON4 y la historia también
    `sndFXCtrl(7, 0)`), `inpGetMidiCtrl` (6000-16 000), los valores por canal, las últimas notas, `_GetInputValue` y 8 `inpGet*`. Nunca: las RPN,
    `inpSetMidiCtrl14`, `inpAddCtrl`, `inpFXCopyCtrl`, `inpGetPanning`/`SurPanning`/`Modulation`/`Tremolo`/`FilterParameter`, `inpGetAuxA`/`B` ni los
    controladores extendidos.
- **Las 15 `mcmd*Select` son la misma función con tres constantes** (la máscara de `cFlags`, el `CTRL_DEST` y la bandera de
  `midiDirtyFlags`): A lo comprobó con un diff del asm normalizado y R lo repitió constante a constante (45 de 45). Comparten un `x_select` y
  cada una pone sus constantes.
- **El interruptor:** con `gos_musyx()` = 0, las 8 entradas devuelven su `mxs_*` (el cuerpo de HEAD sin la rama `MX_ASM`): con
  `SCON4_SONIDO=1` y sin `SCON4_MUSYX`, igual a HEAD en 3 escenarios (B, A, C y R por separado). **El modo de sonido no cambia** (T8.14):
  `sndOutputMode` es fiel al asm y nadie cambia quién la llama ni con qué. El modo «asm entero» del oráculo (`--asm`) sigue yendo al asm: las 8
  entradas, en `WRAP` de `hib_prep.py`; `sndFXStartPara` y `sndSetAuxProcessingCallbacks` (9 argumentos), en `ARGS16` de `hib_pila.py`.
- **`sign` en `_GetInputValue`** (r28) no lo inicia el asm: si la primera fuente no «pone», usaría el r28 del llamador. En C vale 0 (el r28 con
  que ppcdiff arranca el asm). Inalcanzable en el juego: la fuente 0 de cada entrada siempre pone (`combine` 0, de `inpInit`); solo las
  `*Select` lo cambiarían, y ningún banco las usa (R).
- **Los mundos de `--mode musyx`:** A amplía `mx_macros` (`mx_macros12`: variables globales y locales en los bordes de s16, grupos de teclas,
  la cola de mensajes llena, el callback de mensajes, operandos por orden); C monta **`mx_entradas`** (los arrays de controladores de
  snd_midictrl con valores de 7 y 14 bits y bordes 0x3F/0x40, las RPN, `CHANNEL_DEFAULTS`, las banderas globales, `inpAuxA`/`B` y en cada voz
  las 15 `CTRL_DEST` con 0-4 fuentes); B monta **`mx_adsr`** al final (ADSR_VARS en cada estado y modo, `sLevel` 1-2 y `currentIndex` con la
  mitad baja 0x8000, que pidieron dos mutantes). Cada mundo solo se enciende con las funciones de su agente (`mx_a12`, `mx_b12`, el filtro de
  C): no mueve el azar ni los stubs de los demás.
- **Validación:** ppcdiff 0 DISTINTOS en las 74 (`--strict-nan`, 1000-3000 casos; A además en SG4JDA, C en 6 con SG4JDA); cobertura 100 %
  salvo ramas imposibles (valores negativos tras `lbz`/`extrwi`/`clrlwi`, el guardado de f1-f8 de la variádica, la cota -0x2000 de
  `_GetInputValue`). Mutaciones: A 121/124, B 116/120, C 138 con todas las no equivalentes detectadas (las que faltan, equivalentes). R repitió
  13 ppcdiff con el árbol entero y 5 mutaciones propias (5/5 DISTINTO) y el mundo de T8.11 (`mcmdEnvelope`, 1000/1000). En contexto, la batería
  **11/11 IGUAL** a la referencia (cada agente en dos pasadas, R en 4 escenarios y el orquestador con los tres juntos); ninguna de las 74 queda
  interpretada. Controles positivos: un mutante de `mcmdSetKeyGroup` sale DISTINTO en 3 de 3 escenarios; uno de `inpGetMidiCtrl`, DISTINTO en
  `sg4_entreno` desde el frame 1878 (e IGUAL en vscom: la batería ve el camino de los controladores, no todo).
- **R: apto**, sin hallazgos ni parches. Aclaró el ctest de C (91/92): era del árbol privado (`orig` como carpeta: `entrada_vivo` y `hsdv_*` no
  se configuran, y `fpk_dump` extrae dentro de `build/`), no del código.

- **Cierre:** regresión 75 × 4 sin la variable **75 IGUAL** a T5.80 (sin0 byte a byte; 3404 s); ctest 95/95 y 110/110; check.sh OK.

<!-- RKO (19/11/26 11:29) — T8.13: el control de la DSP, salCalcVolume, snd_math y snd_service; la referencia nueva del oráculo -->
## 7. T8.13: el control de la DSP, el volumen y los servicios (19/11/26)
Datos de trabajo en `build/t813/` (informes en `build/t813/orq/`). **25 funciones con C del port** (≈ 16,6 KB), más `DCFlushRangeNoSync` y
`DCStoreRangeNoSync` del SDK (orquestador, en `os/aram.c`: en el asm solo hacen `dcbf`/`dcbst`; sin caché en el port, vacías).

| Quién | TU | Funciones | Qué es |
|---|---|---|---|
| A | `hw_dspctrl.c` (su bloque) | 1 | **`salBuildCommandList`** (9,7 KB, la función más grande de MusyX): en cada frame recorre estudios y voces de la DSP y escribe la lista de órdenes que la DSP ejecuta (los `_PB`, rampas de volumen, auxiliares, surround/DPL2, depop, compresor) |
| B | `hw_dspctrl.c` (su bloque) | 13 | `salInitDspCtrl`, `salInitHRTFBuffer`, `salActivateStudio`, `salCheckVolErrorAndResetDelta`, `sal_setup_dspvol`, `sal_update_hostplayinfo`, `DoDepopFade`, `HandleDepopVoice`, `SortVoices`, `salSynthSendMessage`, `salActivateVoice`/`salDeactivateVoice`, `salHandleAuxProcessing` |
| C | `hw_volconv.c` | 1 | **`salCalcVolume`**, **desde el asm** (no casa con libs/musyx, 0 %: `CalcBus` incrustado con los operandos en otro orden; `PPC_FMULS`/`FADDS`/`FSUBS` en el orden frA/frB, `PPC_FP2U`, `msl_fmod` + `frsp`) |
| C | `snd_math.c`, `snd_service.c` | 2 + 8 | `salApplyMatrix`, `salNormalizeVector`; `sndRand`, `sndSin`, **`sndBSearch`** (pendiente desde T8.9: lo llaman las `dataGet*` con un comparador de consola, `GFNCALL`), `sndSqrt`, `sndCos`, `sndConvertMs`/`Ticks`/`2Ms` (adelantadas de T8.14) |

Portcov: **MusyX 282/328 funciones (74,5 % de los bytes)**; **90,2 % del DOL**.

- **Qué ejecuta de verdad el juego** (censos con gdb):
  - A (sobre un híbrido con hw_dspctrl a -O0: a -O2 los puntos de gdb mezclaban líneas): **un solo estudio STD maestro sin entradas, con
    auxiliares A y B, y muestras ADPCM de tipo 0** (23 con bucle, 1116 arranques). Nunca: el segundo búfer de órdenes (MORE), la muerte por
    ciclos, DPL2, ITD, el filtro, las voces virtuales ni cambios de tono o ADSR en las subtramas 1-4: **≈ 70 % del cuerpo de
    `salBuildCommandList` solo lo validan ppcdiff y las mutaciones**.
  - B: las 13 se ejecutan en los 11 escenarios; nunca DPL2, depop con |suma| ≥ 160, saturación, reactivar una voz activa ni
    `salCheckVolErrorAndResetDelta` subiendo.
  - C: `salCalcVolume` 1147 llamadas, siempre por el camino simple (nunca DPL2, ITD ni `dspDLSVolTab`; `span` ≤ 0x10000); `sndBSearch` 8418
    llamadas, con `maccmp`, `smpcmp` y `fxcmp`. Las otras 7 de C no se llaman nunca.
  - **Límite del oráculo** (B): la DSP virtual no genera audio, así que los búferes de los auxiliares están a cero y un mutante del índice
    del búfer auxiliar sale IGUAL. Lo verá el renderizador del host (T8.16-T8.17).
- **`sndSqrt` devuelve f64** (C, `mx_hw.h`): el asm deja en f1 el doble sin `frsp` y el llamador (`hwLowPassFrqToCoef`) hace `fsubs` sobre él;
  `hwLowPassFrqToCoef` sigue en 0 DISTINTOS (R, con `--follow sndSqrt,sndCos`).
- **El mundo de la DSP de `--mode musyx`** (A, `mx_dsp()` al final de `world_musyx`, solo con funciones de hw_dspctrl): 64 `dspVoice` coherentes,
  `dspStudio` (STD/DPL2, maestro, entradas, aux A/B, listas `voiceRoot` y `alien`), `dspCmdList`, `salFrame`/`salAuxFrame`, HRTF, compresor y
  `__OSBusClock`; stubs con resultado real para `salBuildCommandList` (y una «lista larga» para el segundo MORE). B lo amplía (`mx_b13`:
  callbacks sintéticos del auxiliar y los mensajes, papeles para `SortVoices`, **una arena para `salMalloc*`**: reservas solapadas escondían
  una mutación de `memset`); C añade `mx_c13()` (`SAL_VOLINFO`, tablas, los comparadores de `sndBSearch`).
- **Validación:** ppcdiff 0 DISTINTOS en las 25 (`--strict-nan`; A 5000 casos en G4NJDA y 1500 en SG4JDA, cobertura 2426/2430 con 4 ramas
  imposibles; B y C 100 %). Mutaciones: A 146/155 (8 «+1» en constantes de ciclos que solo se notan en el tope, detectadas con deltas grandes;
  1 equivalente), B 82/84, C 42/44 en `salCalcVolume` (las que faltan, equivalentes); R 24/24 propias en las zonas que el juego no recorre.
  En contexto, la batería **11/11 IGUAL** (cada agente en dos pasadas, con control positivo DISTINTO desde el frame 174; el orquestador con
  los tres juntos, frente a la referencia nueva).
- **La referencia nueva del oráculo: `build/musyx_ref`.** Con los tres juntos la batería dio primero 9/11 (`sg4_vscom` y `sg4_entreno`, 8
  frames del montón con un bit distinto). R lo acotó: **no era el C sino la referencia de T8.9**. Allí `DCFlushRangeNoSync`/`DCStoreRangeNoSync`
  eran stubs UNIMPL que MusyX llama desde la interrupción de audio; una de esas llamadas caía dentro de un manejador SEQ de SCON4 (803580D4)
  y la guarda `seq_handler_check` (`os/seqtrace.c`, restaura el SP si cambió `gunimpl_any_hits`) lo cortaba. Con las dos en C la guarda no
  salta. Una referencia `--asm` del árbol actual difiere de la vieja en esas 8 filas, sus dos pasadas son iguales y el C da **11/11 IGUAL** a
  ella: pasa a ser la de `bateria.sh` por defecto (se conserva hasta T8.15). **Regla:** si un stub UNIMPL que se alcanza desde una
  interrupción pasa a tener C, la referencia puede moverse; se regenera con `--asm` y se comprueba que solo cambia lo explicado.
- **R: apto**, sin fallos en el C ni parches. Anota para T8.16 que el `info` local de `salHandleAuxProcessing` depende de que la pila sea de
  consola, y que varias funciones de B fallan en los dos lados a menudo en ppcdiff (punteros al azar; la cobertura es del 100 %).
- **`snd_math.o` no se enlazaba** (orquestador, por portcov): sus dos funciones solo las llama snd3d (en asm) y los stubs débiles de
  `scon4_gen` ya las definen, así que el enlazador no extraía el objeto de `scon4_os`. Ni ppcdiff (compila la TU) ni la batería (el juego no
  las llama) lo veían. Arreglo: `SCON4_MUSYX_SOLO_ASM` con `--undefined` en `port/CMakeLists.txt` (como `SCON4_CARD_EXI` en T8.5); con `nm`, ninguna
  otra función de MusyX con C se queda en el stub débil.
- **Cierre:** regresión 75 × 4 sin la variable **75 IGUAL** a T5.80 (sin0 byte a byte; 3354 s) y, tras el arreglo del enlazado, sin0 y ven otra vez
  75/75; ctest 95/95 y 110/110; check.sh OK.

<!-- RKO (19/11/26 16:22) — T8.14: lo último de MusyX y el sonido encendido de verdad -->
## 8. T8.14: lo último de MusyX y el sonido encendido de verdad (19/11/26)
Datos de trabajo en `build/t814/` (informes en `build/t814/orq/`). **53 funciones con C del port** (≈ 33,8 KB) en nueve TU, y la integración:
**MusyX entero en C** y **el sonido encendido pasa a ser el C de MusyX** (ya no hay `SCON4_MUSYX`). Decisión del orquestador: todo con C fiel
(la fila de la ADR proponía «rutas vacías» y stubs explícitos para lo que GNT4 no usa): el tic lo recorre y la regla del usuario es sonido fiel.

| Quién | TU | Funciones | Qué es |
|---|---|---|---|
| A | `seq.c` | 17 | el secuenciador, **desde el asm** (no casa con libs/musyx, 76,9 %: `SetTickDelta`, incrustada en `HandleTrackEvents` y `seqHandle`, usa `fmod`/`floor` dobles de MSL con `frsp`, `__cvt_fp2unsigned` y `fctiwz`) |
| B | `seq_api.c`, `stream.c`, `synth_vsamples.c`, `synth_ac.c` | 18 | la API del secuenciador, los streams, las muestras virtuales y el tono de las notas (`sndGetPitch`) |
| C | `snd3d.c`, `reverb.c`, `reverb_fx.c`, `delay_fx.c` | 18 | el sonido 3D (emisores, `s3dHandle`), **la reverb HI desde el asm** (no casa, 16,5 %: `DoCrossTalk` y `HandleReverb` son asm a mano de pares de simple; `fctiw` redondea al par sin depender del host) y los callbacks auxiliares de reverb y eco; 7 tenían shim de T5.58, que pasa a `mxs_*` |
| D | integración | — | quitar `SCON4_MUSYX`, el modo de sonido y la cola de la DSP para el host |

Portcov: **MusyX **328/328 funciones (100 % de los bytes)****; ****91,7 %** del DOL**.

- **El interruptor, fuera** (D, decisión del usuario del 18/11/26): `gos_musyx()` es ahora «el sonido está encendido» (`SCON4_SONIDO=1` o, por
  defecto, al jugar con la ventana visible). Apagado, los `mxs_*` de siempre (lockstep IGUAL a T5.80). Si alguien pone `SCON4_MUSYX`, un aviso
  de que ya no existe (una vez) y se ignora.
- **El modo de sonido, solo encendido** (D): al arrancar (`gos_sram_arranque`, al final de `OSInit`), la SRAM como la `sram_dump` de Dolphin
  (`Core/HW/Sram.cpp`, solo leído): flags 0x2C (estéreo), sumas 0x002C/0xFFD0, `flashID` sin tocar. `OSSetSoundMode` desde el asm (8016B888). Con
  gdb: `update_sound_mode` lee 0x2C → `sndOutputMode(1)` → `OSSetSoundMode(1)`. Apagado, la SRAM a cero (モノラル) y `OSSetSoundMode` sigue llamando a
  `gunimpl_hit` como el stub (mismo informe de UNIMPL y misma guarda SEQ). Pendiente: tras un reinicio en caliente la SRAM vuelve a estéreo (la
  consola la conservaría).
- **La cola de la DSP para el host** (D, decisión técnica 7; `port/src/os/dsp_cola.c`): `salCtrlDsp`, antes del correo 0xBABE a la DSP virtual,
  copia la lista de órdenes y todos los PB y SPB del tic a una cola de 32 huecos con seqlock: **8752 B por tic** en el juego (lista 2048 B + 32 PB
  × 196 + 8 SPB × 54; la ADR decía ≈ 11 KB). Llena, pisa lo más viejo; nunca espera, no escribe la RAM de consola y la simulación no la lee. La
  leerá el renderizador de T8.16. ctest `dsp_cola` (copia exacta, MEM1 intacta, 40 fotos en 32 huecos, lector concurrente con 50 000 fotos sin
  ninguna rota). Con rollback (F11) los tics resimulados publicarán fotos nuevas: el renderizador lo tendrá en cuenta (R).
- **El encendido, comprobado** (D; R lo repitió en 2): 21 escenarios (los 11 de la batería y 10 de los 75) en cinco variantes (dos pasadas,
  dispositivo SDL, ventana oculta, ventana oculta con dispositivo): **21/21 iguales**, también el WAV en 3; **ninguna llamada UNIMPL de MusyX, del
  SDK de audio ni de OSRtc**.
- **La referencia del oráculo pasa a `build/musyx_ref_t814`** (`--asm` del árbol completo, dos pasadas iguales; igual a la de D,
  `build/t814/d/ref_modo`): con el modo estéreo el juego difiere de la referencia mono de T8.13 desde el frame 1, a propósito. El C da **11/11 IGUAL**
  a ella con los tres agentes juntos.
- **Qué ejecuta de verdad el juego** (censos con gdb): A, solo `seqInit` y `seqHandle` (50 000-100 000 tics por escenario, siempre sin canciones);
  B, `streamInit`, `vsInit`, `streamHandle` (solo con entradas libres), `streamCorrectLoops`, `vsSampleUpdates`, `vsSampleEndNotify`,
  `streamOutputModeChanged` y `sndGetPitch` (siempre con `key == okey`); C, 16 de 18 (sin emisores ni oyentes 3D), y **los búferes auxiliares
  llegan a cero** (la DSP virtual no genera audio): el oráculo ve el estado de la reverb y el eco, no su aritmética con muestras (T8.16-T8.17).
- **Validación:** ppcdiff 0 DISTINTOS en las 53 (`--strict-nan`; 1000-3000 casos, partes en SG4JDA; R, otra semilla en 13). Mutaciones: A
  205/207, B 179/181, C todas las no equivalentes (11 equivalentes razonadas). Un caso de `seqStartPlay` (A) y la mitad de los de `seqCrossFade`
  salen «solo C»: el primero, un índice sin tope que cae en una lista que apunta a la ventana de pilas (R lo confirma: no esconde nada); el
  segundo, el `SND_PLAYPARA` local pasado con `GADDR`, que exige pila de consola (validado aparte con una copia y `--follow`). **ppcdiff cazó un
  fallo de C**: `ble`/`bge` con NaN saltan cuando «no es mayor/menor» (también con NaN); su primera versión lo hacía al revés en la reverb y el 3D.
- **R: apto**, sin parches. Para T8.16: el `GADDR` del `SND_PLAYPARA` de `seqCrossFade` fallaría si el tic corriera en la pila del host; las fotos
  de la cola con rollback.

- **Cierre:** regresión 75 × 4 con el sonido apagado **75 IGUAL** a T5.80 (sin0 byte a byte; 3344 s); ctest 96/96 y 111/111; check.sh OK.

<!-- RKO (19/11/26 23:38) — T8.15: el sonido encendido, verificado en conjunto -->
## 9. T8.15: el sonido encendido, verificado en conjunto (19/11/26)
Datos de trabajo en `build/t815/` (informes en `build/t815/orq/`). **Sin funciones nuevas del DOL**: tres verificaciones del encendido y sus
herramientas. **El ordenador se apagó a mitad del tramo** (≈ 19:45): A y B se relanzaron (A2, B2) y lo cortado se repitió; la pasada de las
cuatro variantes se rehízo juntando las ejecuciones completas (con `.rc` y `.tiempo`) y lanzando solo los 46 escenarios que faltaban, con el
semáforo a 5 ranuras (permiso del usuario, solo este tramo).

- **Las referencias «con sonido» (A): `build/ref_sonido/`** (los 75 de la regresión, con la forma de la de T5.80: `esc/<n>/real.{tsv,frames,log,unimpl.tsv}`;
  las tablas del mando, enlaces a las de T5.80): dos pasadas sin0 byte a byte iguales. **`tools/verify/lockstep.sh --sonido`** las usa
  (`SCON4_SONIDO=1`, `SDL_AUDIO_DRIVER=dummy`, `REF=build/ref_sonido`; sin la opción, lo de siempre, byte a byte igual que en T8.14): **75 IGUAL en las
  cuatro variantes** (sin0 byte a byte; sin, nulo y ven iguales). Con dispositivo de audio (`SCON4_AUDIO_SDL=1`, driver dummy), 3/3 iguales.
  **Encendido = apagado en el recorrido**: mismas filas, escenas y mando en los 75 (ningún escenario se desfasa por tener voces vivas). UNIMPL
  encendido: nada de MusyX, AI/AR/ARQ ni OSRtc. **Desde T8.15 cada cierre comprueba también el encendido** (`--sonido`, sin0 y ven).
- **Encendido frente a apagado en la parte de juego (B, B2):** columnas opcionales de `SCON4_PAD_LOG` con **`SCON4_PAD_JUEGO=1|2`** (`port/src/os/pad.c`):
  `juego` (.data..bss sin MusyX, el SDK de audio, el `Scb` de OSRtc y 3 palabras que el juego copia al arrancar: el modo de sonido y lo que da
  `ARAlloc`), `juego_monton` (el montón sin los bloques de MusyX ni la basura de OSAlloc) y, con 2, `juego_sin_dtk`; sin la variable, el registro
  byte a byte igual. Herramientas `tools/verify/juego_cmp.py` y `juego_ram.py`. En los 75: **5 iguales y 70 distintos, todos explicados, ninguno
  del host**; la lógica nunca se separa. Causas:
  - **MusyX** (las voces viven: `sndFXCheck` devuelve el id mientras suena): la voz del personaje (`+0x840`, chr_act.c: se queda el id; R lo
    confirmó con gdb en chr_vs_gar_jir, frame 2380), la lista de voces del juego (`fn_800D0604`/`fn_800D0680`: nodos vivos) y residuo de MusyX en
    los ficheros de un grupo descargado que asoma en bloques nuevos (4 escenarios; basura, no estado leído).
  - **El encendido fiel que no es MusyX:** el DTK (la música del disco) desde el frame 263 en los 75; el modo estéreo de la SRAM, que llega por
    la VM SEQ al menú de opciones y tarjeta (25 escenarios; con gdb, el apagado con la SRAM en estéreo da las mismas palabras); `ARAlloc` fiel (la
    caché de SLIB en otra dirección de la ARAM).
  - **Un frame sin dibujar en los 9 escenarios de 3 contra 3** (p. ej. `modo_4p_3mc`, frame 2238): la lógica igual, pero un dibujado menos. R lo
    acotó con gdb: no son las interrupciones de audio (sus manejadores no avanzan el tiempo virtual) sino las **esperas activas del SDK** (1024
    ticks por cada `OSRestoreInterrupts`) de dos cargas que coinciden en ese frame: subir un grupo de sonido (`sndPushGroup`: ≈ 320
    `dataInsertMacro`/`hwEnableIrq` y ≈ 320 `aramStoreData`) y la caché de SLIB en la ARAM (≈ 76 `ARQPostRequest`, solo encendido por el `ARAlloc`
    fiel). Juntas superan un periodo de VI. **Determinista, pero depende de `busy_ticks = 1024`: a contrastar en T8.18.**
- **El oráculo de conjunto, ampliado (C):** `bateria.sh --amplia` (`tools/musyx/oraculo/escenarios_amplia.tsv`): **30 escenarios** (los 11 + 19 de
  los 75: 15 de cada juego, 6 largos), referencia `--asm` **`build/musyx_ref_t815`** (dos pasadas iguales; sus 11 primeros, iguales a
  `build/musyx_ref_t814`). El C da **30/30 IGUAL** (híbrido y binario normal). Se ejecutan 187 funciones de MusyX (3 más que en los 11:
  `streamOutputModeChanged`, `dataInsertCurve`, `dataRemoveCurve`). Sin opciones, la batería de 11 de siempre. Para los cierres que toquen el audio.
- **R: apto**; un parche menor aplicado (la columna avisa «desborde» si la lista de grupos se corta).

- **Cierre:** regresión apagada 75 × 4 **75 IGUAL** a T5.80 (sin0 byte a byte) y, por primera vez, **encendida** (`--sonido`, sin0 y ven) **75 IGUAL** a `build/ref_sonido`; ctest 96/96 y 111/111; check.sh OK.

## Pendientes (tras T8.9)
- **Para T8.10-T8.14:** `sndBSearch` (snd_service.c) sin C: fuera del híbrido, con `c`, las `dataGet*` darían NULL; `DCStoreRangeNoSync`/
  `DCFlushRangeNoSync` en stub (los alcanza el asm de hw_dspctrl/synth); `salInitDspCtrl`, `salActivateVoice`, `salCalcVolume`,
  `adsrConvertTimeCents`, `sndCos`/`sndSqrt`, `s3dKillEmitterByFXID`, `seqKillInstancesByGroupID`, `synthKillVoicesBy*`, `seqStartPlay` sin C.
- **El modo de sonido** (SRAM en estéreo, `OSSetSoundMode` que la escriba, `sndOutputMode` real): **en T8.14**, solo con el sonido encendido
  (decisión del usuario, 18/11/26), dentro de las referencias «con sonido» de T8.15.
- Las latencias de la DSP virtual, frente a Dolphin (T8.18). `dspDoneCallback` no se alcanza.
- El SDK de la DSP solo se valida frente al asm con ppcdiff y `test_dsp` (la batería usa su C en los dos lados).
- Streams y muestras virtuales (sin uso en GNT4): su callback de usuario correría dentro de una sección con las interrupciones cerradas.
- (Hecho en T8.10: el oráculo, en `tools/musyx/oraculo/`.) Tras T8.10 siguen sin C y alcanzados: `mac*` (T8.11-T8.12), `adsr*`, `inp*`, `sndSin`,
  `sndGetPitch`, `sndConvert*`, `seq*`, `vs*`, `streamKill`, las callbacks auxiliares.
- (Hecho en T8.12: `mac*`/`mcmd*` enteras, `adsr*`, `inp*` y la API de efectos.) Tras T8.12 siguen sin C y alcanzados: `sndRand`, `sndSin`,
  `sndGetPitch`, `sndConvert*`, `seq*` (también `seqGetPrivateId`), `vs*`, `streamKill`, `streamOutputModeChanged`, hw_dspctrl y hw_volconv (T8.13).
- **Lo que el juego no ejecuta nunca** (censos de T8.11-T8.12): 23 de las 24 órdenes de T8.12, la liberación y el modo DLS de las envolventes,
  16 de las 35 `inp*`. Solo las validan ppcdiff y las mutaciones; un oráculo en contexto necesitaría un banco sintético (no fiel: solo prueba).
- (Hecho en T8.13: hw_dspctrl, hw_volconv, snd_math, snd_service, `DCFlushRangeNoSync`/`DCStoreRangeNoSync`.) Quedan sin C 48 de MusyX: `seq*`,
  `vs*` (synth_vsamples), `s3d*` (snd3d), `stream*`, reverb/delay/chorus (los auxiliares) y lo que la API no usa (T8.14). La referencia del
  oráculo es `build/musyx_ref` desde T8.13.
- **(T8.14) MusyX entero en C (328/328).** Ya no hay `SCON4_MUSYX`: el sonido encendido es el C de MusyX; la referencia del oráculo es
  `build/musyx_ref_t814` (estéreo). Lo que el juego no ejecuta (el secuenciador con canciones, streams, 3D, las ramas de DPL2/ITD/filtro, la
  aritmética de reverb y eco con muestras) solo lo validan ppcdiff y las mutaciones.
