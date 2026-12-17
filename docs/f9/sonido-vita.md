<!-- RKO (06/12/26 19:35) — T9.14 (orq): el sonido en su núcleo en la PSVita real (salida sceAudioOut, salto de la reverb/eco bit a bit, «sonido reducido») -->
# F9 · El sonido en su núcleo en la Vita (T9.14)

Hecho el 06/12/26 con el usuario y su **PSVita** real (<IP de la LAN>; vita-agent-use), escuchado con cascos. Orquestador + A (salida de la Vita,
«sonido reducido», pases del banco), B (salto de la reverb/eco, oráculo del estado, pase M en la Vita) y revisor R; semáforo 10; `build/t914/`.
Informes: `build/t914/orq/informe_{a,b,r}.md`. Tope 4 h (17:27 → 21:27). Datos del juego (grabaciones MXG, volcados de PCM): nunca al repo.

**Decisiones del usuario:** (24/11/26) sonido completo con el mezclador del host en su núcleo + «sonido reducido» apagado por defecto + saltar la
reverb/eco sin envíos solo si sale bit a bit; (06/12/26) banco = la PSVita, tope 4 h; los chasquidos del arranque de la música de combate de vscom
**se dejan pasar por ahora** (puntuales); el +3,3 % de la simulación con el mezclador vivo = **«no pasa, con causa»**, pendiente para T9.19.

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| Pase M en la Vita (21 de 22 líneas: 6 grabaciones × salto 0/1, los 6 reducidos, m3t fz=0/1, sombra m3t y kum) | hash = PC en las 21; sombra en ARM 0 distintos (33 174 + 79 028 callbacks) | pasa |
| Salto de la reverb/eco, coste en la Vita (µs/tic de 5 ms, media) | aux 570 → 67 sin envíos (−88 %); total kak_nej 1272 → 769, vscom 1316 → 812, m4p 1437 → 930 (−35..−40 %); m3t −22 %; entr −7 % | — |
| «Sonido reducido» en la Vita | aux 1 µs, total 605-701 µs | — |
| Escucha vscom (entregas 5-8) | faltas 0, recortes 0, latencia 65 ms (máx 109), tardes 0, huecos 0; volcado = PCM del PC (corr 0,999 por ventanas de 256, nivel y espectro ±1 dB) | pasa (con los chasquidos aceptados) |
| Simulación 1v1 con el mezclador vivo (TA, p50 todas / combate) | mez=0 11,24 / 26,49; vuelta 2 11,25 / 26,48; mezn=1 11,64 / 27,37 (**+3,6 / +3,3 %**); mezn=2 11,67 / 27,35 | **no pasa, con causa** (criterio > 3 %) |
| El PC | lockstep, WAV y PAD_LOG byte a byte, ctest, check.sh (§5) | igual |

## 2. Lo hecho
- **Salida de la Vita (A, `port/src/audio/salida.c` bajo `__vita__` + `salida_disp.{c,h}` nuevos):** hilo «scon4-disp» en su núcleo (`mezn=`),
  `sceAudioOutOpenPort` MAIN 48 000 Hz estéreo, bloques de 256 con **2 búferes alternos**; remuestreo Catmull-Rom 48 043 → 48 000 en coma fija con
  control de deriva PI ±0,5 % hacia 2400 + 400 muestras (el colchón de SDL); faltas/recortes como el callback de SDL. En el PC, un dispositivo «nulo»
  para el banco y los tests; `au_abrir` del PC sin cambios. `test_salida_disp`: seno −83,8 dB, razón cambiando en cada bloque −83,9 dB, deriva ±300 ppm
  120 s sin faltas (el mutante «sin integral» de R cae).
- **Salto de la reverb/eco (B, `port/src/audio/mx_aux.{c,h}`):** sin envíos y con el efecto quieto (eco: bloques a 0; reverb: todo el estado a +0
  exacto y la marca «fija»: el primer tic quieto con unos parámetros se calcula entero) solo avanzan los punteros. `SCON4_AUDIO_AUX_SALTO=0` lo apaga;
  pase M `salto=0..5` (2 = sombra que compara el estado entero tras cada callback; 3-5 = mutantes). Hallazgo 1 de R (diafonía NaN/±Inf: la entrada 0
  llega como −2³¹) arreglado. En combate con reverb casi no salta: la cola tarda decenas de segundos en llegar a +0 exacto y el eco se queda en −1.
- **«Sonido reducido» (A):** `[sonido] reducido = si|no` en entreno.ini y `SCON4_AUDIO_REDUCIDO=1` = aux=0 + src lineal + remuestreo lineal; apagado
  por defecto; solo el host (`--sonido` igual). Lo conectará el menú de T9.16.
- **Banco:** pase «escucha» (M con `audio=1`, en tiempo real por el camino de verdad, `volcar=`, `volcar_desde=`, `vol=`, hilo lector de la grabación)
  y pase **TA** (simulación + `au_abrir` + mezclador vivo; juego en el núcleo 0, aux en el 2 o el 1; orden A-B-A).

## 3. La escucha, entrega a entrega (lo que enseñó la Vita real)
1. **e1, ruido constante:** `sceAudioOutOutput` **no copia el búfer**: vuelve con él en cola y el bloque siguiente lo pisaba → 2 búferes alternos.
2. **e4, limpio con 9 faltas:** parones de 340 ms del productor = leer la grabación desde ux0 en el hilo del mezclador (solo del banco) → hilo lector (e5): faltas 0.
3. **e6-e7:** tardes 0, huecos 0; volcado = PC; bajar el volumen (100/70/50) no quita los chasquidos del arranque de la música de combate de vscom
   (kak_nej limpio; el volcado oído en el PC suena limpio). **Aceptado por el usuario como puntual**; hipótesis sin probar de A: la E/S de la tarjeta.
4. **TA, cuelgue al salir (e3 → e8):** el atexit `au_cerrar` hacía la PRIMERA `gos_host_call` de la ejecución y la pila del host de 8 MiB ya no cabía →
   abort (volcado psp2dmp analizado a mano). Arreglo (solo `__vita__`): fuera del host, `au_cerrar` cierra en el sitio.
5. Incidente no reproducido: la app se cerró sin volcado en una línea del pase M sin audio (v_m4p_red); repetida sola, bien.

## 4. Pendientes
- **+3,3 % de la simulación con el mezclador vivo** (contención de bus/caché; a 60 fps el mezclador trabajará ≈ 1,5×): T9.19, con «sonido reducido» por defecto como opción.
- Chasquidos al empezar la música de combate de vscom en la Vita (aceptados por ahora).
- **Riesgo de la pila del host:** cualquier primera `gos_host_call` tardía con poca memoria aborta → reservarla al arrancar (T9.15/T9.18).
- Reiniciar `mx_aux` al volver a encender los auxiliares (R; para el menú de T9.16).
- La ISO de la música en el hilo de audio del juego: medir sus parones en el juego (en el banco ≤ 19,5 ms).

## 5. El PC no cambia (cierre)
Ver `build/t914/orq/cierre.out`: lockstep 75 (sin0/sin/nulo), `--sonido` (sin0/nulo y `SCON4_MUSYX_AUX=hilo`), diferido y vídeos IGUAL; WAV y PAD_LOG
byte a byte frente a HEAD (A en 5 escenarios, R en 3 con una build de HEAD aparte); ctest 136/136 y 159/159; check.sh OK; DOL idénticos; envoltorios LIMPIO
(85 = 82 + 3: sceAudioOut* y la afinidad de hilos, envueltas). El aviso `-Wscalar-storage-order` de `musyx/synthmacros.c:153` ya estaba (106 en T9.13c).
