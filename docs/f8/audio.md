<!-- RKO (14/11/26 09:32) — T8.1: la base del audio en el SO del port (SCON4_SONIDO, AI DMA virtual, AI-stream en tiempo virtual, ARAM fiel) -->
# F8 · La base del audio (T8.1)

Plan en la ADR 007 (decisiones técnicas 1-6 y 11). Inventario en `docs/f8/sonido.md` §1.3-§1.4. Datos de trabajo en `build/t81/`.

## 1. El interruptor: `SCON4_SONIDO`

Contrato en `port/include/os/sonido.h` (`port/src/os/sonido.c`). scon4-core lo lee una vez, antes de `gos_init`, y vale para toda la
ejecución:

| Valor | Modo | Qué hace |
|---|---|---|
| sin la variable, `0`, `no` | **apagado** (por defecto) | exactamente lo de hasta T8.0: los mismos valores devueltos, nada nuevo escrito en MEM1, ninguna alarma ni callback nuevos. El lockstep 75 × 4 sale igual a T5.80 |
| `1`, `si` | **encendido** | el SDK de audio como en la consola, en tiempo virtual y determinista; cambia lo que ve el juego (solo estado de sonido: §5) y tiene sus propias referencias |
| otro | — | mensaje y salida 2 |

Las pruebas usan `gos_sonido_fijar`; el banco de la Vita no lo lee (apagado). `tools/estado_host.tsv`: `sonido` es «juego / fijo».

**Reparto de GOS_STATE** (0x81FF0000, fuera de MEM1: no entra en los hashes de `SCON4_PAD_LOG`, sí en el estado guardado):
0x000-0x0FF RunQueue · 0x100-0x137 VI · 0x200-0x24F StreamShim (DVD-stream) · **0x260-0x2FF AI** (`AiRegs`) · **0x300-0x313 ARAM**
(`ArDma`) · desde 0x400, libre (MusyX, DTK, vídeo).

## 2. AI: DMA virtual común y AI-stream (`port/src/os/ai.c`, `port/include/os/ai.h`)

Las 21 funciones de AI del DOL tienen C (del asm, que casa con tp), más unas pocas solo del port (`AIStopDMA`, `AIGetDMAStartAddr`,
`AIGetDMALength`, `AIGetDMABytesLeft`, `AIGetDMAEnableFlag`, `AIGetStreamTrigger`).

- **Frecuencias reales** (Dolphin, AudioInterface.cpp y Mixer.h, solo referencia): 54 MHz/1124 ≈ 48 043 Hz y 54 MHz/1686 ≈ 32 029 Hz.
  Con el reloj del port (40,5 MHz) cada muestra dura **843 y 1264,5 ticks**: se cuenta en medios ticks (1686 y 2529), aritmética entera
  exacta, sin float ni deriva.
- **AI DMA** (la usarán MusyX desde T8.9 y el vídeo desde T8.19): al arrancar, una OSAlarm por bloque (`len/4` muestras estéreo); la
  interrupción de arranque llega 17 ticks después (200 ciclos de Dolphin); al acabar cada bloque se copia el registro y se interrumpe, así
  que el callback programa el siguiente; con longitud 0, espera sin interrupciones. `gos_ai_dma()` da al host el bloque en curso (dirección,
  longitud, número, inicio y fin en tiempo virtual) para la salida de sonido (T8.3) y el vídeo (T8.23).
- **AI-stream** (el DTK): encendido, la cuenta avanza mientras está en «play» (se calcula al leerla y se rebasa al parar, arrancar,
  cambiar de frecuencia o reiniciarla) y al llegar al disparo llama al callback como la interrupción AIINT. El DVD-stream (fin de pista)
  sigue como en T5.40 hasta T8.2: encendido, el DTK ya recibe una interrupción por segundo, pero la pista no acaba.
- **Estado:** los registros y las dos alarmas en `AiRegs` (GOS_STATE+0x260, 0xA0 B); encendido, las variables del SDK son las del DOL
  (`__AIS_Callback`, `__AID_Callback`, `__CallbackStack`, `__AI_init_flag`, `__AID_Active`, `bound_*`); apagado, MEM1 no se toca. Las 6
  estáticas del host que tenía ai.c desaparecen.
- **No modelado:** AIINTMSK (la interrupción se entrega siempre), DSPCR (AIDINT), el cambio de pila de `__AICallbackStackSwitch`;
  `__AI_SRC_INIT` no consume tiempo virtual (en la consola, ≤ 0,12 ms).
- ppcdiff no aplica: todas leen y escriben registros 0xCC00xxxx y el intérprete no tiene MMIO (como GXInit).

## 3. ARAM fiel (`port/src/os/aram.c`)

Todo el AR/ARQ del DOL tiene C (`ARInit`, `ARAlloc`, `ARGetBaseAddress`, `ARGetSize`, `ARStartDMA`, `ARRegisterDMACallback`,
`__ARHandler`, `__ARChecksize`, `ARQInit`, `ARQPostRequest`, `__ARQServiceQueueLo`, `__ARQCallbackHack`, `__ARQInterruptServiceRoutine`);
estado en las variables del DOL (`__AR_*`, `__ARQ*`) y la interrupción pendiente del DMA en GOS_STATE+0x300. Apagado: 0 y nada escrito.

| Llamada (encendido) | Resultado | Quién |
|---|---|---|
| `ARInit(…, 8)` | 0x4000 (el SDK se reserva los 16 KiB de abajo) | arranque |
| `ARAlloc(0x600000)` | **0x4000** | sndInit (MusyX; coloca sus muestras desde `ARGetBaseAddress()`) |
| `ARAlloc(0x100000)` | **0x604000** → `lbl_8027701C` (base de la ARAM de SLIB) = 0x604000, `lbl_80277018` = 0x9FC000 | SOUND_Init → fn_80010BF8 |
| `ARAlloc(0x600000)` | **0x704000** | AudioInit |

`__ARChecksize` se modela por su resultado en una GameCube de serie: 16 MiB internos, sin expansión (0x800000D0 = 0x1000000, lo que ya
ponía boot.c). El ARQ sigue síncrono (el juego espera activamente): `ARStartDMA` copia en el acto y deja pendiente la interrupción, que
`ARQPostRequest` entrega tras su `OSRestoreInterrupts` (`__ARHandler` → ISR de ARQ → callback → siguiente bloque o petición; bloques de
0x1000 en prioridad baja). La FDB de SLIB solo cambia de capacidad (de 16 MiB a 0x9FC000); su máximo en 10 escenarios es 0x97AF80
(G4NJDA) y 0x982560 (SG4JDA): cabe.

ppcdiff (con el modo encendido fijo): ARAlloc, ARGetSize, ARGetBaseAddress y `__ARQCallbackHack` iguales; ARInit, `__ARChecksize` y
`__ARHandler` solo fallan en el asm (leen `__DSPRegs`); ARRegisterDMACallback y ARQPostRequest, distintos solo por la representación del
puntero a función; las demás, sin mundo válido para datos aleatorios.

## 4. Herramientas

- `tools/verify/lockstep.sh --entorno VAR=VALOR` (repetible): esa variable en todas las ejecuciones de la pasada (p. ej.
  `--entorno SCON4_SONIDO=1`); sin la opción, `SCON4_SONIDO` del entorno de quien llama ya no se cuela.
- `--unimpl-portadas N1,N2` (lockstep.sh y lockstep.py): stubs de la referencia que ya tienen C; se quitan del informe de UNIMPL de
  la referencia antes de comparar. En T8.1: `AIInit,AISetDSPSampleRate,ARAlloc,ARInit,ARQInit` (los 75 escenarios de T5.80 los alcanzaban).
- `build/t81/b/encendido.sh` (y `encendido_cmp.py`): la pasada «con sonido» de 10 escenarios.

## 5. Validación

<!-- RKO (14/11/26 15:04) -->
| Comprobación | Resultado |
|---|---|
| ctest | 82/82 (linux-gcc) y 95/95 (linux-gcc-ventana): `ai`, `aram` y `dtk` con el modo encendido; `test_lockstep.py` 12/12 |
| `test_ai` | apagado: MEM1 igual, ninguna alarma ni callback, el tiempo no avanza ni con busy ticks; DMA sin deriva durante 3000-6000 bloques (también con manejadores que llegan tarde), cambio de callback, parar y arrancar, longitud 0; cuenta del stream a 48 y 32 kHz, disparo exacto, rearme, pausa; **rearme reentrante** (el fallo de R). Detecta las 4 mutaciones de A |
| `test_aram` | apagado: MEM1 y GOS_STATE sin tocar; encendido: la secuencia de la consola, ARQ en prioridad alta y baja, sin callback y una petición anidada |
| `check.sh`, `estado_host` | OK |
| **Regresión 75 × 4 apagado** | **75 IGUAL** en sin0 (byte a byte), sin, nulo y ven: 4,4 millones de filas de `SCON4_PAD_LOG` y 1,1 millones de copias de la FIFO, con `--unimpl-portadas` (los 5 stubs que ya tienen C). Con los binarios de antes del arreglo de R (que solo toca el camino encendido); el binario final, 3/3 IGUAL byte a byte en sin0 |
| **Encendido** (10 escenarios de B, 2 con el binario final) | repetible byte a byte, sin imagen = con aurora Null, y frente al apagado **solo cambia la columna 6** (hash de .data..bss) desde el frame 1: escena, cola, botones, montón y FIFO iguales. Cada palabra que cambia está explicada (variables `__AI*`/`__AR*`/`__ARQ*`, `lbl_8027701C/18`, la tabla de longitudes de 0x80241EA8, el ARQRequest de SLIB) en `build/t81/b/enc/encendido.txt` |

**Fallo encontrado por R (solo encendido, arreglado):** `ais_armar` y `dma_armar` cancelaban y volvían a armar su alarma con las
interrupciones habilitadas; desde un hilo con busy ticks, el `OSRestoreInterrupts` de `OSCancelAlarm` avanzaba el tiempo y disparaba
alarmas antes del `OSSetAlarm`, y si un manejador rearmaba la misma alarma, quedaba insertada dos veces (cola en ciclo: el port se
colgaba). Ahora todo va entre `OSDisableInterrupts` y `OSRestoreInterrupts`, y el bloque siguiente del DMA se copia a la hora de la
alarma, no a la de su manejador.

<!-- RKO (14/11/26 16:18) — T8.2: la música que acaba (el DVD-stream en tiempo virtual) -->
## 6. La música que acaba (T8.2)

**El DVD-stream en tiempo virtual** (`port/src/os/ai.c`, parte DVD-stream; estado en `DvdStream`, GOS_STATE+0x400-0x43F, y 0x440-0x47F
reservado). Con el sonido encendido, el stream que prepara E1 (inicio y longitud en el disco) avanza a la frecuencia del AI-stream:
el ADP de la unidad son bloques de 32 B que dan 28 muestras estéreo, y un bloque cuenta cuando se ha reproducido entero. **No hay alarmas
nuevas:** el estado se calcula al pedirlo (a la hora del manejador de cada orden) y se pone al día al terminar cada orden y cuando la AI
rebasa su cuenta, en la misma fase que la AI (si no, se perdería una fracción de muestra en cada rebase; solo se ve a 32 kHz). Medios
ticks enteros, sin float ni deriva. Apagado: lo de T5.40.

| Orden | Encendido (Dolphin DVDInterface.cpp y tp dvd.c, solo referencia) |
|---|---|
| E1 (preparar) | la pista pasa a «siguiente»; con «parar al final» puesto, la unidad la ignora (el SDK devuelve 0), como Dolphin |
| E2 00 («¿suena?») | 1 mientras haya stream (también en pausa); 0 al llegar al final con «parar al final» o tras cancelar |
| E2 01 (dirección) | la posición en bytes alineada a 32 KiB (la unidad da `(pos & ~0x7FFF) >> 2` y el SDK multiplica por 4: `lbl_80277294`); tras el final con parada, vuelve al principio; la cancelación no la toca |
| fin de pista | la siguiente pasa a ser la en curso; con «parar al final», el stream acaba; sin él, sigue sin hueco (con el E1 pendiente o la misma pista) |
| pausa | la posición solo avanza con la AI en marcha (PSTAT): el final se corre lo que dure la pausa |

Diferencia documentada: Dolphin lee hasta 6 bloques (≈ 3,5 ms) por delante. Las órdenes siguen tardando un campo de VI (T5.40). <!-- RKO (22/11/26 21:46) -->**Desde T8.18, con el sonido encendido, ≈ 0,35 ms como en Dolphin** (apagado, un campo; `docs/f8/mezclador.md` §3.2).
`gos_dvd_stream()` (os/ai.h) calcula la posición sobre una copia, sin escribir: para la salida de sonido (T8.3).

**El DTK del juego, con la música que acaba** (src/game/dtk.c, ya en C): cada ~1 s (48 000 muestras) la interrupción del AI-stream
pregunta la dirección (E2 01) y luego «¿suena?» (E2 00); si ya no suena, pasa a la siguiente pista, se para o re-prepara la misma según la
repetición. **El hueco al repetir es de 1 a 2 s** (no «hasta ~1 s», como decía la ADR): una consulta ve el final y la siguiente actúa, más
dos órdenes de un campo. Medido: m000 se re-prepara 1,958 s después; m001 de SCON4, 1,156 s; en los 75 escenarios, 1,215-1,926 s (= la
predicción ±1 ms).

**Lo que lee el juego de la música** (agente B; datos en `build/t82/b/`): **nunca espera a que acabe.** Solo la cola de sonido lee el
estado del DTK (`lbl_8027729C`): `get_song` (en estado 3 devuelve 0; si suena, lo vacía) y la orden 0x203 `fn_800CEE30` (parar la
música: 1 solo con el DTK parado); una orden de música que devuelve 0 se queda en la cola y gasta el único turno del frame, así que retrasa
los efectos. Las demás lecturas no se usan (`fn_800CE2DC` descarta el resultado; el opcode 16/14 no lo usa ningún `.seq`; nadie pide
DTKSetState(2); las pausas de entrenamiento y VS COM no llegan a DTKSetState). Los jingles (m002 inicio de ronda, m003 fin…) se cortan
siempre antes de acabar. Las pistas de la historia m100-m146 no se repiten; m015-m018 y m064-m070 sí; la galería y los visores, m021 (313,9
s, sin repetición). **m203 y m204, que piden `story/s0e` y `s1e`, no existen en la ISO** (DVDOpen falla y el DTK se queda en 1 sin
pista). SCON4 cambia la longitud de 6 pistas (m001, m044, m047, m050, m056, m058).

**Escenarios** (`tools/pad/snd_*.pad`): `snd_bucle_menu` (G4NJDA, m000 en bucle), `snd_bucle_sel_sg4` (m001 de SCON4),
`snd_galeria_fin_sg4` (m021 acaba y el DTK se para: 13 s de silencio), `snd_historia_espera` (m100 acaba; la página pasa sola por su
temporizador, no por la música) y `snd_vscom_fin` (control). Con el sonido encendido, repetibles byte a byte e iguales al apagado en todo
salvo el estado del sonido.

**Herramienta:** `SCON4_DTK_TRAZA=FICHERO`: una línea por orden del DVD-stream al terminar (hora virtual, frame lógico, orden, resultado,
posición) y por interrupción del AI-stream. Sin la variable no hace nada; con ella el juego sale igual (comprobado).

### Validación (T8.2)
<!-- RKO (14/11/26 18:29) — resultados del cierre de T8.2 -->
**Apagado = T5.80:** regresión 75 × 4 (`--unimpl-portadas AIInit,AISetDSPSampleRate,ARAlloc,ARInit,ARQInit`) **IGUAL en 75/75 por
variante** (sin0 byte a byte; 4 425 260 filas de SCON4_PAD_LOG comparadas; 8588 s de reloj). ctest 82/82 (linux-gcc) y 95/95
(linux-gcc-ventana) con el parche del revisor (una pista de longitud 0 no se arma), check.sh OK, `test_lockstep.py` 12/12.

**test_dtk encendido** (A): m002 (258 048 muestras) acaba en `ts + 258048 × 843` ticks; «¿suena?» 1 antes y 0 desde ese tick; E2 01 =
inicio + 0x8000 en el segundo 1; repetición 1: m002 → m003 → m002; repetición 2: hueco de 67 064 886 ticks (1,66 s); la pausa no avanza y
corre el final; vueltas sin «parar al final», E1 en cola, cancelación que conserva la posición; 32 029 Hz con inicio impar; apagado:
GOS_STATE+0x400 intacto. 17/17 mutaciones detectadas (copia privada). B midió 14 finales de pista con desfase 0 ticks frente a la
duración del `.trk`.


**Pasada encendida de los 75** (B, con la traza): ninguno cae ni se congela; 74 salen iguales al apagado en todo salvo el estado del sonido
(columna 6); 9 finales de pista en 7 escenarios, todos con repetición. **El único cambio de flujo, sg4_modo_1p_score** (columna 7 en los
frames 25992-25993), **no es de T8.2**: R lo reprodujo igual con el binario de T8.1 encendido (la pasada encendida de T8.1 solo cubría 10
escenarios). El mecanismo: la consulta del DTK de cada segundo (E2 01 y E2 00) ocupa la unidad cuando llega la cancelación del cambio de
música, que acaba un campo después; el DTK sigue un frame más en estado 3, la orden 0x203 retiene el turno de la cola y un efecto sale dos
frames tarde. **Es un artefacto del port:** cada orden del DVD-stream dura un campo de VI (desde T5.40) y Dolphin usa 300 µs
(`MINIMUM_COMMAND_LATENCY_US`); con eso la consulta habría acabado mucho antes. Pendiente para T8.18 (latencia de ≈ 12 150 ticks por orden,
solo encendido; apagado se queda en un campo). <!-- RKO (14/11/26 16:30) -->

<!-- RKO (15/11/26 10:28) — T8.3: la música que suena (salida del host con SDL3, WAV, opciones, sesión con el usuario) -->
## 7. La música que suena (T8.3)

Con el sonido encendido, la música del DTK **sale por los altavoces** (SDL3) o a un WAV, **sin cambiar la simulación**: el host solo lee.
Código en `port/src/audio/` (`salida.c`, `render.c`, `adp.c`, `iso.c`) y `port/include/audio/`; la interfaz es `audio/salida.h` (`au_*`).

**Cómo va.**
- **Cola numerada** (ADR 007, punto 7): una vez por frame lógico, en el hilo de la simulación, `au_frame` (gancho `gos_audio_frame` de
  `port/src/os/pad.c`) copia una foto (`gos_dvd_stream()`, el volumen del AI-stream, el estado y el volumen guardado del DTK, la hora
  virtual y el frame) a un anillo de un productor y un consumidor con atómicos C11. Si se llena, la foto espera en una lista privada del
  productor: ni bloquea ni pierde nada. Es lo único que corre en el hilo del juego.
- **Hilo de audio** (pthread): lee la ISO con su propio descriptor (`pread`, caché de 256 KiB), decodifica el ADP (`adp.c`, propio) y
  hace el **render en tiempo virtual** (`render.c`): las muestras de cada intervalo entre fotos, con finales de pista dentro del frame,
  pista siguiente, «parar al final», pausa de la AI (silencio sin avanzar) y 32/48 kHz. Volumen del AI-stream por canal (el juego pone
  **120**, no 255): `trunc(s·g/65280)`; escalón cuando el stream arranca o se para dentro del intervalo (en la consola la primera muestra
  ya suena a su volumen) y rampa en los fundidos con el stream sonando.
- **Salidas:** `SCON4_AUDIO_WAV=RUTA` (WAV estéreo s16 a 48 043 Hz, guiado solo por las fotos: **repetible byte a byte**; la muestra 0 es
  la hora de la primera foto) y/o **SDL3** (`SDL_OpenAudioDeviceStream`; el callback nunca bloquea; rampas de 5 ms en pausa, silencio,
  volumen y hambre). **Sincronía:** con la ventana el tiempo virtual va al ritmo real; un PI del cociente de frecuencia
  (`SDL_SetAudioStreamFrequencyRatio`, ±0,5 %) sigue la posición de las fotos y, si va más de 100 ms por delante, salta.
- **Apagado** (o sin SDL ni WAV): ni hilo, ni fichero, ni gancho.

**Encendido al jugar, apagado en pruebas** (decisión del usuario en T8.0; `gos_sonido_arranque` en os/sonido.h): sin `SCON4_SONIDO`, con
`--ventana` **visible** el sonido se enciende con salida SDL; sin ventana o con `SCON4_VENTANA_OCULTA=1` (lockstep, ctest), apagado como
siempre. `SCON4_SONIDO=1` sin ventana: sin SDL (solo WAV si se pide). `SCON4_AUDIO_SDL=0|1` lo fuerza. `SCON4_AUDIO_WAV` con el sonido
apagado avisa y no escribe nada.

**Opciones** (menú F10, pestaña **«Sonido»**; sección `[sonido]` del `entreno.ini`): `volumen` y `musica` (0-100, de 5 en 5 con el
mando), `silencio` y `sin_hueco`. Solo cambian lo que suena. La pausa del port calla el host con rampa y vuelve en el frame siguiente.
**«Sin hueco»:** si el DTK va a repetir la misma pista (repetición 2, o 1 con una sola pista en la cola), el host sigue sonando desde el
principio sin el silencio de 1-2 s de la consola y absorbe el re-arranque de la simulación (con el volumen guardado del DTK, sin el bache
de 33 ms de `__DTKStopAi`); sale con un fundido de 5 ms. Con la ventana manda la opción del INI; `SCON4_AUDIO_SIN_HUECO=1` es para
escenarios sin ventana. **Ojo:** varias pistas traen su propio fundido y silencio al final (m001 de SCON4: ≈ 3 s); «sin hueco» quita el
hueco de la consola, no el de la grabación.

**Variables de herramienta:** `SCON4_AUDIO_DIAG=1|2` (resumen al salir: fotos, muestras, lecturas, subflujos, saltos, cociente; 2 = más
detalle) y `SCON4_AUDIO_BUFER=N` (búfer pedido a SDL, **1024 por defecto**, lo que pide SDL3 a 48 kHz; con PipeWire, 512 bajaba el
quantum de todo el sistema; 0 = el de SDL).

**El formato ADP** (bloques de 32 B → 28 muestras estéreo): bytes 0-1, cabecera de cada canal (nibble alto = filtro, 4-15 = sin
predicción; nibble bajo = desplazamiento); bytes 4-31, nibbles (bajo = izquierdo, alto = derecho); predicción de CD-XA en 1/64 con
historia de 6 bits de fracción y saturación a 22 bits; la historia se reinicia al arrancar el stream y en cada vuelta o pista siguiente
(como Dolphin, `DVDInterface.cpp`). Escrito desde la descripción pública; Dolphin (`StreamADPCM.cpp`) solo leído.

<!-- RKO (15/11/26 11:39) — resultados del cierre de T8.3 -->
### Validación (T8.3)
- **Apagado = T5.80:** regresión 75 × 4 **IGUAL en 75/75 por variante** (sin0 byte a byte; 4 425 260 filas; 8050 s de reloj) y, con los
  parches del revisor, lockstep corto vscom/fd_golpe/entreno 4 × 3 IGUAL. ctest 84/84 y 97/97, check.sh OK, `test_lockstep.py` OK.
- **Decodificador:** igual al oráculo de B (`build/t83/b/adp.py`, escrito desde la descripción; = ffmpeg `adpcm_dtk` muestra a muestra) en
  122 bloques sintéticos y en m000, m001, m002 y m021 enteras de las dos ISO (CRC en test_audio, que lee la ISO si existe).
- **Escenarios** (`snd_*.pad`, `SCON4_SONIDO=1` + WAV): 25/25 tramos de música iguales a la pista decodificada desde la muestra 0; cortes a
  0 o +1 muestra de la traza de T8.2; silencio exacto entre pistas (hueco fiel de m000: 1,958 s); WAV repetible 5/5; SCON4_PAD_LOG y traza
  iguales con WAV, sin WAV y con SDL «dummy». Mutaciones de A 30/30; R añadió dos pruebas que las mutaciones no cubrían.
- **Sesión con el usuario (15/11/26, HDMI del monitor):** «suena bien», «todo sonaba correcto». Título y menú de GNT4 con su bucle fiel;
  modo libre con F10 → Sonido (volúmenes, silencio, pausa); selección de SCON4 con «sin hueco» (actúa; queda el fundido y ≈ 3 s de silencio
  grabados en m001); un combate (inicio de ronda, escenario, fin). Con las escenas grabadas, **0 subflujos y 0 saltos** y el reloj del juego
  clavado al real (440,94 s de reloj para 440,92 s virtuales); en el modo libre, 8 subflujos y 1 salto en 4,5 min con muchas pausas y menús.
  Los tirones que notó el usuario entre escenas son de las cargas del juego (la ventana), no del sonido.

