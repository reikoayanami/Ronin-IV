<!-- RKO (20/11/26 01:59) — T8.16: el mezclador de MusyX en el host, parte 1 (que los efectos y las voces suenen) -->
# F8 · El mezclador de MusyX en el host (T8.16-T8.17)

Plan en la ADR 007 (decisiones técnicas **7**: la frontera en el buzón de la DSP, y **9**: el renderizador AX del host con tabla propia).
La simulación ejecuta MusyX entero en C (`docs/f8/musyx.md`) y en cada tic de 5 ms copia a una cola del host lo que leería la DSP de verdad
(§8 de musyx.md). Este documento es el **otro lado**: el hilo del host que lee esa cola y hace sonar los efectos y las voces, mezclados con la
música del disco (`docs/f8/audio.md`). Datos de trabajo en `build/t816/` (informes en `build/t816/orq/`).

## 1. T8.16: que suene (20/11/26)
| Quién | Qué | Ficheros |
|---|---|---|
| A | **la lista de órdenes y el estado de cada voz**, ms a ms: interpreta cada foto como el microcódigo de MusyX | `port/src/audio/mx_lista.c`, `include/audio/mx_lista.h`, `tools/musyx/dsp_dis.py`, `port/tests/mx_lista_volcar.c` |
| B | **la síntesis de cada voz y la mezcla**: ADPCM de la DSP, PCM8/16, bucles, remuestreo de 4 taps con tabla propia, envolvente, filtro, rampas, depop, 9 buses | `port/src/audio/mx_voz.c`, `include/audio/mx_voz.h`, `mx_voz_tabla.inc`, `tools/musyx/tabla_src.py`, `tools/musyx/adpcm_ref.py` |
| C | **la integración**: la ARAM del host, el hilo que junta música y efectos, el remuestreo a 48 043 Hz, el WAV y SDL3, las opciones | `port/src/audio/efectos.c`, `include/audio/efectos.h`, `salida.c`, `os/dsp_cola.c`, `os/aram.c` |

### 1.1 La lista de órdenes (A)
- **Fuentes:** el constructor (`salBuildCommandList`, hw_dspctrl.c: formato y cuándo se emite cada orden) y **el microcódigo de MusyX** (el de
  `libs/musyx/.../dsp_import.c`, idéntico al del DOL), desensamblado con `tools/musyx/dsp_dis.py` (lee en ejecución la tabla de opcodes de
  Dolphin, que no está en el repo: `docs/PROVENANCE.md`). La semántica de cada orden está en el comentario largo de `mx_lista.h`.
- **Órdenes:** SETUP 0 (trae el _SPB y llena los 9 buses con la rampa del depop), PB_ADDR 2 (el PB de la voz y sus parches; elige SRC,
  coeficientes y mezcladores), PROCESS 3, MIX_AUXA/AUXB/AUXB_LR (4, 5, 16: los auxiliares, T8.17), UPLOAD_LRS 6, MIX_AUXB_NOWRITE 9, MORE 13
  (se sigue la dirección), OUTPUT 14, END 15, SET_OPPOSITE_LR 17, COMPRESSOR 18; DL_AND_VOL_MIX 1 se anota.
- **Una subtrama de 1 ms** (confirmado en el microcódigo): aplica los parches de esa subtrama (las «órdenes de actualización»: PB[desp] =
  valor) → si la voz no está activa no avanza → SRC 32 muestras → envolvente e0+k·delta (vuelta de 16 bits) → filtro → 3 mezcladores con sus
  rampas → ITD. Al acabar, **el PB vuelve entero a la RAM**: la DSP virtual del port no lo hace, así que A lleva por voz una **copia del PB «del
  lado de la DSP»** y le aplica solo lo que la CPU escribe de verdad (lista en el informe de A).
- **La foto necesitaba dos trozos más** (parches de cada voz y el array `dspVoice`: `changed[0]` marca re-arranque 0x20, `src.ratio` 0x8 y el
  filtro 0x400). Solo se lee la RAM de consola. Volcado a fichero para pruebas: `SCON4_DSP_VOLCAR` (herramienta `mx_lista_volcar`).
- **Validación:** 5 escenarios reales (56 000 tics) sin errores; la copia de la DSP da los mismos volúmenes que `DSPvoice.lastVol*` de la CPU en
  **637 839 de 637 839** voz·bus·tic; de 208 voces sin bucle cortadas, 197 justo en el tic en que acaba la muestra (las 11 restantes, cortes de
  verdad: depop). GNT4 solo usa ADPCM, `srcSelect` 0, `coefSelect` 1, los buses L y R, envolvente fija y apenas parches (los 6 de la historia).
- **R (M1, arreglado):** una voz que acaba su envolvente y re-arranca en el tic siguiente no lleva la marca 0x20: ahora se detecta con
  `DSPvoice.state` (prueba en `test_mx_lista`).
- **Sin microcódigo (está en la ROM de la DSP, que no se usa: decisión 9):** las rampas de volumen y la mezcla final; a contrastar con Dolphin en T8.18.

### 1.2 La síntesis (B)
- **Coma fija** (s16/s32; s64 solo en el predictor del ADPCM), sin estado global: determinista e igual en la Vita. ≈ 59 µs por tic con 32 voces.
- **ADPCM de la DSP bit a bit** frente a una referencia independiente (`tools/musyx/adpcm_ref.py`): 24 vectores sintéticos (ctest `mx_voz`) y **todas
  las muestras de los bancos de los dos juegos** (2520 + 2547, 128 M de muestras, con bucles); R, 7 voces más.
- **Remuestreo polifase de 4 taps con tabla propia** (`tools/musyx/tabla_src.py` → `mx_voz_tabla.inc`): 256 fases × 4 taps en Q14, cada fase suma 1,
  Kaiser β = 5 <!-- RKO (22/11/26 21:46) -->(desde T8.18, β = 5 / **7,1** / 5 por `coefSelect`: §3.4) y corte 0,5 / 0,75 / 1,0 de la Nyquist de entrada según `coefSelect`; SINAD ≥ 62 dB. **Para T8.17:** con `coefSelect` 1 sobre muestras
  de ≈ 16 kHz el corte cae hacia 5-6 kHz; si al escucharlo suena apagado, se prueba la tabla 2 (una línea).
- **Envolvente** con signo (R corrigió una lectura de `SET15`, que solo afecta a MULX) y saturación; el filtro después de la envolvente; mezcla
  final con suelo de >>15 (los redondeos de la ROM no se ven). El **depop** lo hace el host (la DSP virtual no devuelve los dpop).

### 1.3 La integración (C)
- **La ARAM del host:** el render no lee la memoria de la consola en directo. La simulación copia **cada escritura en la ARAM** (`ARStartDMA` de
  RAM a ARAM, la única con el sonido encendido: R lo comprobó) a un flujo sin pérdidas (`gos_dsp_flujo_*` en `os/dsp_cola.c`), en orden con las
  fotos de la DSP y de la música (un número de secuencia común), y el hilo mantiene su propia copia. Solo existe con WAV o SDL; nunca espera;
  pasado un tope de 512 MiB, un evento «PERDIDO» numerado. La ARAM del host sale igual a la de la consola (6 escenarios; ctest, en cada foto).
- **El hilo** (el de T8.3): junta música y DSP por número; cada tic pasa por `mxl_tic` (A) y `mxv_tic` (B); L/R saturados a 16 bits y
  remuestreados de 32 029 a 48 043 Hz (2 → 3, lineal) y mezclados con la música. El bloque de cada foto cae **720 muestras (15 ms) después** de
  su hora virtual: los 3 bloques de la AI DMA (`salAiGetDest` escribe el bloque índice + 2). El bus S no se suma (en GNT4 vale 0).
- **El WAV repetible** (`SCON4_AUDIO_WAV`): música y efectos; **el mismo fichero** en tres ejecuciones (sin ventana, con dispositivo SDL, con la
  ventana oculta). **Opciones:** `SCON4_AUDIO_EFECTOS=0` (sin efectos), `SCON4_AUDIO_MUSICA=0` (sin música: WAV solo de efectos),
  `SCON4_AUDIO_EFECTOS_TRAZA` (traza de voces). El volumen «música» del menú del port ya solo afecta a la música.
- **Cruce con el juego:** los arranques suenan ≈ 2 ms después de lo previsto (mediana) y la mayoría de pulsaciones con efecto, un frame después;
  ningún salto sospechoso de clic. Los saltos grandes en el primer ms de algunos arranques son de otra voz que suena a la vez (R, 3 casos).
- **Para escucharlo (T8.17):** `build/escuchar_t817/` (fuera de las carpetas de tramo; con el binario del cierre): `menu_vscom.wav`,
  `combate_kak_nej.wav` e `historia.wav` (50, 50 y 150 s), cada uno también `_solo_efectos`. No se versionan.
- **Coste:** 4,7-9,8 µs por tic de 5 ms en este PC (informativo; para la Vita, T8.25).

### 1.4 Pendiente (T8.17-T8.18)
- Los **auxiliares A/B** (reverb HI y eco en el host con los parámetros de la copia), mono/estéreo/surround y el volumen maestro (T8.17).
- **Saturación:** la DSP satura en golpes fuertes (127-1447 muestras por escenario) y la suma con la música recorta (hasta 2959 en 150 s):
  comparar el nivel con Dolphin (T8.18). Un remuestreo 2 → 3 mejor que el lineal.
- Las rampas de volumen y la mezcla final de la ROM, frente a Dolphin (T8.18). El rollback no está contemplado (las fotos de tics resimulados).
- Menores (R): `salCheckVolError` con v* = 0 dos veces y una rampa en medio; un hueco de numeración solo se salta al cerrar; con
  `SCON4_AUDIO_EFECTOS=0` el flujo sigue copiando.

<!-- RKO (20/11/26 03:30) -->
### Cierre de T8.16
R: apto, con 6 arreglos aplicados (r1 re-arranque por `DSPvoice.state`, r2 envolvente con signo, r3 cabecera de procedencia de `dsp_dis.py`,
r4 opciones de `tabla_src.py`, r5 fotos antes que la música, r6 piezas truncadas marcadas en `hw_dolphin.c`). Regresiones: apagada 75 IGUAL × 4
frente a T5.80 y encendida 75 IGUAL (sin0, ven) frente a `build/ref_sonido`: el mezclador no toca el juego. ctest 100/100 y 115/115;
check.sh OK. Los WAV del cierre recortan lo mismo que los de C (0,01-0,03 % de las muestras): se escucha en T8.17 y se mide en T8.18.

<!-- RKO (20/11/26 08:13) — T8.17 -->
## 2. T8.17: la reverb, el eco, la salida final y la escucha (20/11/26)
Tres agentes (A auxiliares, B salida final, C escucha y menú) y R, con el semáforo a 5; después, **la escucha con el usuario**.

### 2.1 Los auxiliares (A): `audio/mx_aux.c`
- **Censo de los 75** (volcados `SCON4_DSP_VOLCAR` + `mx_lista_volcar --resumen`): MIX_AUXA y MIX_AUXB en todos los tics (estudio STD con la
  reverb HI y el eco desde `fn_800D01C4`), pero **envíos ≠ 0 solo en 10**: modo_1p_score, modo_1p_tiempo, **modo_3mc_tiempo** (el que más),
  sg4_entreno, sg4_modo_1p_kumite/score/superv, sg4_modo_3mc_vscom, sg4_modo_4p_2cpu y sg4_modo_4p_3mc. Siempre AL = AR y BL = BR, nunca
  AS/BS; envío a la reverb ≤ 0,62 y al eco ≤ 0,13. Vienen de los controladores 0x5B/0x5D que pone `fn_800D0010` (orden SEQ 0x0C, con un
  `UpdateSettingsReverbHI`). Nunca en combates `chr_*`, vscom, `fd_*`, menús, historia ni el sound test (por eso T8.16 no los vio).
- **El camino** (µc 0x509/0x57A y `salHandleAuxProcessing`): la DSP escribe el envío en `auxA[f]` y suma la vuelta de `auxA[(f+1)%3]`; la
  CPU procesa `auxA[(f+2)%3]`: **la vuelta llega 2 tics (10 ms) después del envío**. La foto lleva ahora el `DSPstudioinfo` y la estructura
  `SND_AUX_REVERBHI`/`SND_AUX_DELAY` de cada auxiliar (trozos 6 y 7 de `dsp_cola.h`), copiadas justo antes del callback: **solo copia**.
- **El modelo**: la simulación avanza los punteros de las líneas igual que la consola (no dependen de las muestras) y el host pone los
  valores; si los punteros o parámetros de la foto cambian (UpdateSettings), el host empieza con las líneas a cero, como la consola.
  Aritmética con productos en doble redondeados a simple (sin la `fma` de la libm): igual en la Vita.
- **Pruebas** (ctest `mx_aux`, sobre el DOL): la misma entrada por el C de la simulación (`reverb.c`, `delay_fx.c`, búferes en RAM de
  consola) y por el host: **0 muestras distintas** en 1500 tics con dos UpdateSettings; el camino entero con la estructura de la simulación a
  cero y el host con sus punteros, 0 distintas; **mutaciones 9/9**. R lo repitió con otra entrada (retardo previo 0, diafonía, límites): 0.
- **Respuesta**: reverb, primer eco a 155,7 ms y RT60 ≈ 4,2 s (seco 0,30); eco, cada 244,8 ms (×0,297 el primero, ×0,445 cada vuelta).
- No hecho (GNT4 no lo usa): MIX_AUXB_LR (DPL2) y callbacks que no sean reverb HI ni eco.

### 2.2 La salida final (B): `efectos.c`, `salida.c`
- **El bus S y los modos** (µc SET_OPPOSITE_LR 0x20B, MIX_AUXB_NOWRITE, OUTPUT 0x531): L = sat16(Lm − S del tic anterior), R = sat16(Rm + S),
  con sat32 en las sumas (matriz Dolby Surround, 5 ms). Los volúmenes por modo los pone la simulación (`salCalcVolume`). **GNT4 solo usa
  estéreo (al arrancar) y mono** (menú サウンド, orden SEQ 61); nunca surround; S ≠ 0 nunca. En mono y en estéreo los efectos salen
  iguales: **GNT4 pone todos los efectos al centro** (L == R en el 100 % de 4,3 M muestras, con una tabla que pasa a mono y un control).
- **Remuestreo 2 → 3 de los efectos**: FIR de 97 taps con tabla propia (`tools/musyx/tabla_2a3.py`, Kaiser β 7; `--medir`, `--comprobar`):
  plano hasta 12 kHz (−1,9 dB a 14 kHz), imágenes ≤ −71 dB (la lineal: −3,8 dB a 12 kHz, imágenes a −7 dB); retardo compensado (los efectos
  caen donde caían). Enteros de 64 bits. La lineal sigue con `SCON4_AUDIO_REMUESTREO=lineal`.
- **Nivel y saturación**: solo donde satura la consola (OUTPUT de la DSP y la suma de la AI con la música), sin ganancia ni limitador. El
  stream sigue en v/255; Dolphin (`AudioCommon/Mixer.cpp`, solo leído) usa (v + (v >> 7))/256: 0,03 dB a v = 120 (para T8.18). Recortes del
  0,0004 al 0,019 % de las muestras; el FIR suma un 3-10 % de recortes (Gibbs) y los auxiliares algo más en 3mc_tiempo.
- **Opciones del port** (solo el dispositivo; el WAV no): `au_volumen_efectos`, `au_salida_mono` ((L+R)/2) y `au_abierta`.
- **Los subflujos al reanudar** (pendiente de T8.3): al quitar la pausa, el callback espera muestras nuevas y el objetivo y sube en rampa.
  Prueba del anillo (primer frame a 0/49/99/199 ms): antes 0/1/1/1 subflujos, ahora 0/0/0/0 (con 21-213 ms de silencio al volver).

### 2.3 La escucha y el menú (C)
- **El kit** `tools/audio/escuchar.sh` + `tools/audio/niveles.py` (versionados; los WAV no): 8 escenarios (menú, 3 combates, historia,
  sound test de SCON4, `aux_entreno_sg4`, `aux_3mc_tiempo`) × completo, `_solo_efectos`, `_solo_musica` y `_sin_aux` (y `_lineal` si se
  pide), con un informe de niveles por WAV (pico, RMS por ventanas, recortes, silencio, percentiles) para T8.18. Los del cierre, en
  `build/escuchar_t817/`.
- **El menú F10** (es/en): «Sonido» con el volumen de los efectos y la salida mono (deshabilitadas con «sonido apagado» si no hay salida);
  «Interfaz» con **«Salir del port»** (última fila; A arma, A otra vez sale; cierra como la ventana: guarda la tarjeta y `entreno.ini`) y un
  botón «Salir» en el título (con el ratón). Prueba nueva `salir_menu` (juego real, ventana oculta, tarjeta de prueba).
- WAV repetible con auxiliares (md5 iguales sin ventana ×2 y con la ventana oculta); el cruce con el mando, igual que en T8.16; coste por
  tic 27-35 µs con los auxiliares (11-20 sin ellos; **la reverb corre siempre**: en la Vita ≈ 1 ms de cada 5, para F9).

### 2.4 La escucha con el usuario
Con los WAV del kit (`aux_entreno_sg4` 44-47 s y `aux_3mc_tiempo` 53-99 s frente a `_sin_aux`; golpes de `combate_kak_nej` 21 y 47 s;
`historia`, `menu_vscom`) y después jugando: **con los auxiliares suena algo más natural** (la diferencia cuesta notarla: el envío es bajo y
solo en 10 escenarios), **ningún chasquido**, nada raro ni apagado; **los efectos suenan fuertes frente a la música**: la mezcla por defecto
sigue a la consola; para su gusto, el deslizador de efectos; el nivel DTK/DSP se mide frente a Dolphin en T8.18. Con el mando llegó a
«Salir del port» desde Interfaz; **pide buscarle más adelante un sitio mejor** (pensando en la Steam Deck, T8.27). Para jugar hacen falta
`SCON4_UNIMPL=tolerant` y `--mando` (sin ellos, se para en `__GXFifoInit` o no lee el mando ni F10): la orden, en el manual.

### 2.5 Pendiente (T8.18 y después)
- Frente a Dolphin: el nivel de la música frente a los efectos (lo que notó el usuario), los recortes en golpes, la reverb y el eco de
  modo_3mc_tiempo, el volumen del stream (v + (v>>7))/256.
- R: los trozos nuevos dejan 10 huecos de parche por foto (antes 13; hoy 0 recortadas); con una foto perdida el envío vuelve en seco (con
  rollback, poner los búferes a cero si la foto no es la siguiente); un eco < 10 ms divide por cero en la consola (el host lo rechaza);
  con SLOTS compartido el kit puede lanzar N+1 a la vez.
- sg4_modo_3mc_score se cae hacia el frame 7460 (puntero nulo en `SEQ_Exec`): ya pasaba en T5.80 y en `build/ref_sonido`.

<!-- RKO (22/11/26 21:46) — T8.18 -->
## 3. T8.18: el sonido frente a Dolphin (22/11/26)
Cuatro agentes (A referencias de Dolphin, B la simulación, C los WAV, D la tabla del remuestreo) y R, con el semáforo a 3. **El sonido
queda cerrado.**

### 3.1 Las referencias de Dolphin (A): `build/dolphin_sonido/`
- El nogui 2606 del oráculo con perfil aislado (`tools/oracle/sonido_dolphin.sh`), la entrada del T-DOL anclada y ganchos de sonido
  (`tools/tdol/sonido.hooks`; `tools/hookpatch.py` con `tbl`/`tbu` y ganchos `!FUNC=…` sin guardar FPR, para funciones de interrupción).
  Por escenario: `dsp.wav` (32 kHz), `dtk.wav` (48 kHz, con el volumen del stream de Dolphin) y la **traza SV1** (voces y DVD-stream por
  tic, con la hora del bus), más anclas y el mapa de frames (`sonido_wav.py`, `sonido_log.py`: repara las líneas que parten los
  `OSReport` de interrupción).
- **6 escenarios**: menu_g4, combate_g4, combate_sg4, **entreno_sg4** (con auxiliares: la reverb entra en f = 4227), m3t_g4 (3 contra 3:
  en Dolphin el azar no lleva a los auxiliares) y titulo_g4. La historia no: no hay guion anclado.
- **HLE = LLE con intérprete, bit a bit** (WAV y voces) en 5 escenarios, el de auxiliares incluido: Dolphin reconoce el microcódigo como
  AX (CRC 3ad3b7ac). El LLE con recompilador no es determinista (±1 frame): descartado. Dos pasadas iguales en HLE y en LLE.
- La muestra 0 de los WAV es el arranque de Dolphin (muestra = tb · f / 40,5 MHz); un efecto suena 19-20 ms después de su `hwStart`.

### 3.2 La simulación frente a Dolphin (B)
- La traza SV1 también en el port (`SCON4_SONIDO_TRAZA=FICHERO`, `port/include/os/sontraza.h`; solo escribe) y el comparador
  `tools/verify/sontraza_cmp.py`. **Las 728 vidas de voz de 4 escenarios casan** (voz, muestra, duración, corte y retraso del efecto a la
  voz) **cuando se mete en el port el azar de Dolphin desde el ancla** (gdb, `build/t818/b/azar_gdb.py`): los efectos «de más» o «de menos»
  eran frases al azar del juego. Lo que queda es del instrumento (líneas perdidas por la UART de Dolphin; 3 vidas con +5 ms porque el gancho
  alarga la función y cruzan un tic, R).
- **La latencia del DVD-stream (pendiente de T8.2), ARREGLADA con el sonido encendido:** Dolphin tarda 330-370 µs por orden («preparar» son
  dos órdenes, ≈ 700 µs); el port tardaba un campo de VI (16,7 ms). Con el parche de B las órdenes acaban en el mismo frame que en Dolphin en
  343 de 363 casos y el efecto de sg4_modo_1p_score vuelve a su frame (25994 → 25992). **Apagado no cambia** (sigue un campo; regresión
  apagada igual a T5.80). Como cambia lo que ve el juego encendido (la columna 6 desde el frame 202 en los 75; la 7 en 27, los efectos un
  frame antes), **el usuario decidió aplicarlo y se regeneró `build/ref_sonido`** (la de T8.15 queda en `build/ref_sonido_t815`).
- **El frame sin dibujar de los 3 contra 3** (T8.15): **también en Dolphin, y más**: en la carga de grupos Dolphin pasa 18 VI sin dibujar y
  salta 5 frames lógicos; el port pierde 1 dibujo (sus lecturas de disco son instantáneas). Nada que arreglar.
- La latencia de la DSP (correo → respuesta): 3072 ticks en el port, 1300-5700 en Dolphin HLE: muy por debajo del tic de 5 ms.

### 3.3 Los WAV frente a Dolphin (C): `tools/audio/comparar.py`
- **«¿Los efectos suenan fuertes frente a la música?» Sí, y es el juego:** pone el volumen del AI-stream a 120 (−6,6 dB) y la música nunca
  pasa de −6,5 dBFS, mientras la DSP va a escala completa. Efectos − música (RMS): combate G4 −2,21 dB en Dolphin / −2,26 en el port; entreno
  SG4 +1,36 / +1,29; menús G4 −3,74 / −3,72. La música, 0,034 dB más alta en el port (120/255 frente a los 120/256 de Dolphin); los efectos,
  ±0,1 dB sonido a sonido. **Sin cambio en la mezcla**; para el gusto del usuario, el deslizador de efectos.
- **Recortes**: iguales donde suena lo mismo (1198 / 1210 en combate, 2398 / 2440 en entreno): Dolphin satura igual. **Reverb y eco** de
  entreno SG4: correlación 0,994 y +0,09 dB con Dolphin (sin los auxiliares, el port se aleja).
- **La música arrancaba un campo tarde** (16,7 ms, la latencia de arriba); con el parche, +3,4 ms (lo que Dolphin lee por delante).
- **Los canales de la música**: el port pone el nibble bajo del ADP a la izquierda (como ffmpeg y vgmstream); Dolphin, a la derecha. R buscó
  pruebas: **Nintendont, que corre en la consola, los cambió en 2016 (commit 614fa31, FIX94: «it was reversed before») a lo que hace el port**;
  en Dolphin el orden viene heredado del decodificador in_cube sin prueba en consola. **Se deja como está** (certeza media-alta; se cerraría
  con una pista ADP de un solo canal en una consola real).
- Volcados de herramienta: `SCON4_AUDIO_WAV_DSP` y `SCON4_AUDIO_WAV_DTK` (la DSP y el DTK por separado; la mezcla no cambia).
- Pares para escuchar (port y Dolphin) en `build/escuchar_t818/` con `LEEME.txt` (hechos antes del cambio de D).

### 3.4 Los agudos (D): la tabla del remuestreo
- C midió que a los efectos les faltaban agudos (−2 a −6 dB por encima de 8 kHz). Causa: la ventana de la tabla 1 (`coefSelect` 1, la única
  que usa GNT4) era Kaiser β = 5. Dolphin 2606 no usa la ROM de Nintendo sino su tabla libre (`dsp_coef.bin`), de la misma familia (sinc con
  corte 0,75) con otra ventana. **β ajustado por mínimos cuadrados a la respuesta medida de esa tabla: 7,1** (error ≤ 0,05 dB; coincide con
  el π·9/4 que documenta su generador). Solo cambia un número de **nuestra** tabla (decisión 9: la ROM no se usa; nada copiado).
- Port − Dolphin entre 8 y 14 kHz: de −2…−11 dB a **±0,06 dB**; de 5 a 8 kHz, de −0,3…−1,5 a ±0,02 dB. Sin alias (en GNT4 la relación siempre
  sube de frecuencia); las imágenes, −20 dB como en Dolphin. `tabla_src.py --medir` ya no reescribe el `.inc`.

### 3.5 Pendiente (después de F8 o cuando toque)
- La historia anclada en Dolphin; el 3 contra 3 con auxiliares en Dolphin (fijar el azar); la latencia de la DSP en LLE (los ganchos la tumban).
- Los canales de la música: confirmarlo en una consola si alguna vez hay ocasión.

