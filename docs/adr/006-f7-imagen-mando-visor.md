<!-- RKO (14/11/26 07:48) — T7.24b hecho: F7 Y F6 CERRADAS (fpk-dump, regresión 75×4 IGUAL, balance en progress.md); siguiente, el plan de F8 -->
<!-- RKO (12/11/26 22:43) — T7.22 hecho (L2 de combate frente a Dolphin); el 16:9 decidido (T7.22b); siguiente T7.22b -->
<!-- RKO (12/11/26 21:11) — T7.21b hecho (menú de entrenamiento y asistente en pantalla); F6 se cierra en T7.24; siguiente T7.22 -->
<!-- RKO (12/11/26 08:10) — T7.21a hecho (visor sobre la imagen y tarjetas del mando); T7.21 partido en 21a/21b; el 16:9 se decide en T7.22 -->
<!-- RKO (11/11/26 18:36) — T7.20 hecho (ritmo: espera híbrida, monitor a 59,94 Hz, vsync experimental, p99) y sus pendientes; siguiente T7.21 -->
<!-- RKO (07/11/26 18:20) — T7.12b hecho (spike de la Vita: medido en la Vita real) y sus pendientes; siguiente T7.20 -->
<!-- RKO (05/11/26 17:20) — T7.13 hecho; plan revisado tras cerrar F5 (sin tramos de F5 intercalados, T7.12b antes de T7.20, horas) -->
<!-- RKO (22/10/26 21:59) — añadido el spike de la Vita (T7.12b), a petición del usuario; la Vita va sin rollback (ADR 005) -->
<!-- RKO (22/10/26 15:44) — T5.74: ADR 006, el diseño y el plan de F7 (imagen, mando y visor), con las decisiones del usuario -->
# ADR 006 · F7: imagen, mando reasignable y visor de entrenamiento

Estado: **aceptada** el 22/10/26 (T5.74). Sustituye al esbozo de F7 del plan original. Informes completos de la investigación,
con fuentes, en `docs/f7/imagen.md`, `docs/f7/mando.md` y `docs/f7/verificacion.md`.

## Contexto

Tras T5.73 el port ejecuta el juego real desde la ISO y, con mando inyectado, los 22 escenarios de `tools/pad/` y una partida
real llegan a combate sin alcanzar ninguna función del juego sin portar. No dibuja ni suena: las funciones de GX son shims
(`port/src/os/gx.c`) que rellenan el estado que el juego relee, y los dibujos del juego ya generan una FIFO de GX validada
contra el asm (`ppcdiff --fifo`). F7 tiene que dar imagen, mando real y el visor de entrenamiento sin romper lo que sostiene
todo lo demás: el determinismo (mismo hash por frame con y sin ventana), la ADR 005 (capa GX con backends intercambiables,
nada específico de x86, estado serializable) y el camino a Windows, rollback y la Vita.

## Decisiones del usuario (22/10/26)

| Pregunta | Decisión |
|---|---|
| Orden de F7 | **Alternar:** la línea principal es el oráculo y la imagen; el mando por SDL3 y el visor 2D se intercalan pronto, para probar el 8BitDo y el arcade stick |
| Ritmo con el monitor de 99,65 Hz sin VRR | **Limitador propio a 59,94 Hz sin vsync**, y una opción del port para pasar el monitor a su modo de 59,94 Hz (vsync perfecto) mientras se juega |
| Spike «dffview» (FIFO logs de Dolphin en aurora) | **Sí:** el usuario graba 20-30 min en Dolphin, con el perfil propio del proyecto |
| Lo que queda de F5 (665 funciones que ningún escenario alcanza) | **Un tramo de F5 cada 2-3 de F7**, desde el hito «título con imagen», con guiones de los modos que faltan |

## Decisiones técnicas (recomendaciones adoptadas; se pueden revisar)

### Imagen

1. **La frontera de la capa GX es la FIFO de hardware.** El juego y `gx.c` producen los bytes de GX de cada frame (validables
   con `ppcdiff --fifo`); un decodificador común en C (`gxdec`) los lee junto con una vista de la RAM de consola; cada backend
   traduce: **aurora** en PC (al dialecto `GX_AURORA`: arrays con tamaño, texturas y TLUT por puntero del host, copias) y, en la
   Vita, **vitaGL** (puede usar paquetes de dibujo ya decodificados como paso intermedio). La FIFO por frame es determinista y
   sirve de oráculo. No se usa la API GX de aurora como Dusklight: su `__GXData` y sus estructuras viven en el host, no en la RAM
   de consola.
2. **aurora** (encounter/aurora, MIT, sin releases y muy activa) se fija a un SHA con `FetchContent` desde el espejo local
   `~/Projects/scon4-mirrors/aurora.git`, con los cambios en `patches/aurora/`. Antes de fijarlo se refresca el espejo
   (`tools/mirrors.sh`) y se elige el commit más reciente con el que pasen sus `gx_fifo_tests` (204/204 en el de 24/09).
   **T7.2:** fijada en 8e356df (20/10/26, 232/232). El parche 0001 separa la API C de GX y de VI de aurora de su render (el port
   tiene las suyas); el enganche al retrace (`--wrap=VISetPostRetraceCallback` y una pila ucontext del host) es provisional y solo
   de Linux: en T7.14 lo sustituye una llamada explícita al fin de frame. <!-- RKO (05/11/26 21:16) -->(**Hecho en T7.14:** `gos_host_call` y la
   ventana como diagnóstico de gxfifo en la copia al XFB; parche 0002 para las copias del EFB a escala no entera.)
3. **Dawn** (el WebGPU de aurora, sobre Vulkan/RADV) se usa precompilado: el paquete de encounter/dawn v20260807.225922
   (9,9 MB, sha256 `2a4523426ab9b3a8970b4e151c3b005304ad37c2c01bcff80c78fffe486fc768`) con `URL_HASH` o copia local; nada de
   compilarlo desde fuente. Medido aquí: configurar aurora tarda 5 s y sus pruebas compilan en 19 s.
4. **GXPeekZ** (la oclusión de destellos de fn_800E494C) mantiene el modelo determinista de T5.67 (EFB recién borrado): una
   lectura real de la GPU nunca llega a la RAM de consola ni al tiempo virtual.
5. **El estado de GX decodificado es parte del estado guardado** (rollback): HSD cachea estado y no lo reenvía cada frame.
6. **Concurrencia:** el hilo de FIFO de aurora lee recursos de la RAM de consola; al final de cada frame, `drain` (1-2 ms) o copia.
7. **Huecos del shim que hay que cerrar antes de la imagen:** 11 shims nulos que no actualizan registros sombra de `__GXData`
   (cmode0, zmode, peCtrl, lpSize, cpDisp…), `__GXInitGX` sin portar (≈75 llamadas de estado por defecto) y
   `HSD_ShadowStartRender`, que abre `GXBegin(QUADS, 4)` sin escribir los vértices. La FIFO del SDK se añade a `gx.c` función a
   función desde `libs/dolphin/src/gx/*.c` (casan con el DOL), con los ~38 shims `X_fifo_T` del juego llevados a un escritor común.
8. **userPath/cachePath** de aurora apuntan dentro del proyecto o de la config del port; nunca a `~/.local/share/<app>` por
   defecto (un ejemplo de aurora lo creó en la investigación).

### Mando

9. Un **módulo de entrada** con fuentes intercambiables (reproducción de guiones, mando vivo por SDL3, grabación), que entrega una
   fila por **frame lógico** en el mismo punto que hoy (`HSD_PadRenewMasterStatus`). SDL nunca se lee dentro de `PADRead` ni
   cambia la cola de la consola fuera de ese punto. Una partida en vivo se puede grabar como tabla y reproducir (y, en el futuro,
   alimentar el rollback).
10. **SDL3 del sistema** (3.4.18; aurora fija la 3.4.10 por defecto: `AURORA_SDL3_PROVIDER=system`). Gamepad y joystick en
    bruto (arcade sticks; los codificadores genéricos con VID:PID compartidos se fuerzan a joystick).
11. **Controles reasignables** en `~/.config/scon4/mandos.ini` (INI propio, legible y con comentarios; ejemplo en
    `docs/f7/mando.md`): perfiles por dispositivo, jugadores fijos por puerto y el resto «el primero que pulse START».
    Asistente en terminal ya (sin imagen) y después en pantalla (ImGui) con la misma máquina de estados.
12. **Stick:** puerta octogonal como Dolphin (101 en los ejes, 71 en diagonal), zona muerta del 5 %, SOCD neutro; todo por perfil y
    afinado con el usuario. Gatillos analógicos L/R.
13. **Desconexión:** el puerto sigue conectado en reposo y el port se pausa con un aviso (no cambia lo que el juego ve).
14. **Atajos del port:** Back como modificador en el mando (pausa, avance de frame, visor…) y F1-F11 en el teclado.
    <!-- RKO (23/10/26 16:30) — T7.4 -->**Corregido en T7.4 con el usuario:** la pausa es un **toque de Back** (al soltarlo, sin
    combinar), no Back+Start: un Start adelantado 117-200 ms llegaba al juego. Con el port en pausa, **RB** solo avanza un frame
    y **LB** solo guarda la partida (`en_pausa:`): el Qanba Obsidian del usuario no puede mantener Back con otro botón (su RP2040
    usa Back+botón para sus propios atajos). Los interruptores del visor irán en nuestro menú de entrenamiento (punto 16b).

### Visor de entrenamiento

15. Antes de la imagen, una **ventana SDL3 2D en directo** (vista lateral y cenital, cajas de golpe, esferas de recepción, panel de
    frame data, historial de entrada), con los datos que ya vuelca `framedata.c`, sin tocar el estado del juego. Se queda después
    como vista de depuración.
16. Sobre la imagen, **ImGui** (lo trae aurora), proyectando en la CPU con la cámara del combate. El visor es herramienta de
    escritorio (ADR 005); un alambre 3D por la FIFO, para otros backends, solo si hace falta.
16b. **Entrenamiento propio** (decisión del usuario, 22/10/26): no usar la pausa de depuración del juego sino **menús propios del
    port** pensados para el juego competitivo (hitboxes con colores configurables y rastro de frames activos, frame data en vivo,
    historial de entradas, pausa y avance de frame, grabar y reproducir al muñeco, estados guardados, opciones del muñeco,
    recursos infinitos, cámara lenta). La pausa de depuración de SCON4 (con su visor «TOUCH» de cajas de golpe, esferas y
    colisión de cuerpo, ya portado) sirve de **referencia** para validar el nuestro. Documentado en `docs/manual/entrenamiento.html`;
    la lista y el diseño de los menús se deciden con el usuario antes de T7.21.

### Verificación

17. **Oráculo:** `dolphin-emu-nogui` 2606 sacado de la caché de pacman a `build/oracle/` (el paquete 2609 ya no lo trae), con perfil
    propio en `build/` y nunca `~/.config/dolphin-emu`; si deja de cargar, compilar el nogui de upstream fijado a una etiqueta.
18. **Mando en Dolphin para las referencias:** el T-DOL reproduce una tabla de mando comprimida y anclada a los cambios de escena,
    con la **semilla forzada**; películas .dtm del usuario para recorridos largos.
19. **Puerta de imagen triple** en 10 estados: SSIM ≥ 0,90, peor tesela de 8×8 ≥ 0,60 y diferencia media RGB ≤ 12 (un SSIM global
    solo deja pasar un hueco negro de 128×128 o el rojo y el azul cambiados). Umbrales recalibrados con imágenes reales.
20. **Lockstep L1 con imagen:** los hashes de `SCON4_PAD_LOG` (.data..bss y montón) idénticos con y sin ventana; p99 del frame
    < 16,6 ms; y un **combate frente a Dolphin** frame a frame (campos de los luchadores por el T-DOL).
21. **Caché del modo NI** en `ppcdiff`/`ppcfp.h` (cambia la regla de la ADR 004, que lo lee del MXCSR en cada operación): hecha en
    T7.1, con hashes idénticos y **×1,8** (no ×2,55: esa medida de T5.74 incluía compilar con `-march=x86-64-v3`, que pone `fma()`
    en línea y lleva a ×2,3-2,5; queda como decisión aparte, porque el binario dejaría de arrancar en CPU sin AVX2/FMA).

## Plan de tramos (F7)

Los tramos de F7 se numeran T7.n (≤ 3 h). «Usuario» = conviene que el usuario esté delante. Cada 2-3 tramos de F7, a partir del
título con imagen, un tramo de F5 (T5.75…) con guiones de los modos que faltan.
<!-- RKO (05/11/26 17:20) -->**Revisado el 05/11/26:** F5 se cerró entera el 04/11/26 (T5.75-T5.80), así que ya no hay tramos de F5 intercalados (la tarjeta y
el vídeo van a F8). Con el balance de F5, lo que queda se estima en ≈ 3-5 h por tramo con agentes y revisor, más la regresión de los 75
escenarios en cada cierre: ≈ 45-60 h de T7.14 a T7.24 con T7.12b. Pendiente de decidir con el usuario: la opción 16:9 después de T7.19
(ensanchar el recorte de cámara cambia lo que se dibuja, y dibujar escribe estado del juego) y partir T7.21 en dos (visor y asistente;
menús de entrenamiento).

| Tramo | Contenido | Horas | Usuario |
|---|---|---|---|
| T7.1 | Oráculo de Dolphin sin ventana (nogui 2606), base de rendimiento y caché del modo NI (**hecho**, 22/10/26) | 2-3 | |
| T7.2 | aurora fijada (espejo refrescado, SHA, Dawn precompilado) y primera ventana vacía (**hecho**, 22/10/26: aurora 8e356df, 232/232; ver docs/f7/ventana.md) | 2 | |
| T7.3 | Módulo de entrada (fuentes, grabación) y SDL3 en el port, fuente «vivo» (**hecho**, 22/10/26: port/src/input/, docs/f7/mando-uso.md; SDL3 en el preset por defecto) | 3 | |
| T7.4 | **Probar mandos**: 8BitDo (XInput, DInput, 6013) y arcade stick; asistente en terminal; `mandos.ini` (**hecho**, 23/10/26: 8BitDo y Qanba Obsidian; pausa = toque de Back, RB/LB en la pausa; mandos que vuelven con `SDL_PumpEvents`; `~/.config/scon4/mandos.ini` del usuario; docs/f7/mando-uso.md §10) | 1,5-2 | sí |
| T7.5 | `gxdec` y traductor a aurora (**hecho**, 23/10/26: gxdec + oráculo Python en 380 casos, backend nulo, gxtrad probado con el procesador real de aurora; docs/f7/imagen.md §10) | 3 | |
| T7.6 | Spike **dffview**: FIFO logs de Dolphin en aurora (el usuario graba ~60 frames del título y de un combate) (**hecho**, 23/10/26: título y combate de SCON4 pintados en aurora, 0 errores; docs/f7/imagen.md §11) | 2,5 | sí |
| T7.7 | Escritor común de la FIFO y shims del juego (`X_fifo_T`, HSD_ShadowStartRender) (**hecho**, 23/10/26: gxfifo; 64 funciones con 0 DISTINTOS en ppcdiff --fifo; docs/f7/imagen.md §12) | 2,5 | |
| T7.8 | `gx.c` con FIFO (1/2): estado de píxel, copia, matrices y arrays; los 11 shims nulos (**hecho**, 23/10/26: gx.c partido en port/src/os/gx/; la FIFO de un frame del port, 0 errores de gxdec; docs/f7/imagen.md §13) | 3 | |
| T7.9 | `gx.c` con FIFO (2/2): TEV, texturas, `__GXInitGX` y lo que queda (**hecho**, 24/10/26: todo el SDK de GX que alcanza el juego escribe su FIFO; sombra de `__GXData` = gxdec en los 21 escenarios; docs/f7/imagen.md §14) | 3 | |
| T7.10 | Volcado y hash de la FIFO por frame; `tools/gxfifo.py` (**hecho**, 24/10/26: límite en la copia al XFB, escritor de .dff, la cámara de HSD que no programaba GX y **la primera imagen salida del propio port**, igual a la de Dolphin con el mismo .dff; docs/f7/imagen.md §15) | 2,5 | |
| T7.11 | Visor 2D en directo (ventana SDL3) (**hecho**, 24/10/26: `--visor` con cajas, esferas, historial de entrada y frame data en vivo con las cifras de framedata.py; solo lectura; docs/f7/mando.md §7) | 2-3 | |
| T7.12 | **Probar el visor jugando** (**hecho**, 25/10/26: el usuario lo usa y le sirve; el «cambio de lado» era el visor, arreglado; Temari congelada, arreglado; un barrido de técnicas de chakra de los 58 personajes encontró 24 funciones sin portar, 3 que congelan; docs/f7/mando.md §8) | 1-1,5 | sí |
| T7.12b | Spike **Vita**: la simulación sin imagen compilada con VitaSDK y el tiempo por frame en la Vita del usuario (base de memoria configurable, cambio de contexto en ARM, ppcfp.h sin fma de hardware); decide si hace falta optimizar los puntos calientes (matrices) mientras F7 avanza. Puede ir en cualquier momento desde T7.5 (<!-- RKO (05/11/26 17:20) --> **se hará justo antes de T7.20**, recomendación del 05/11/26: su medida solo condiciona T7.20) (<!-- RKO (07/11/26 18:20) -->**hecho**, 07/11/26: base de memoria variable `SCON4_GMEM_BASE` (`__gmem_ram`, variables del DOL relativas a `.bss` en `gen/dolsyms.S` porque la Vita reubica el módulo, ventana de pilas `gmem_pilas` dentro de la pila de un hilo «scon4-juego» de 12 MiB porque el kernel mata la aplicación con el SP fuera de la pila del hilo), presets `linux-gcc-base` y `linux-gcc-i686` para validarla en el PC, `coro_armv7.S`/`coro_i386.S`, fma soft (`PPCFP_FMA_SOFT`: la de newlib no es fusionada) con FPSCR DN = 0, trampolín de las importaciones y `plat_salir`, y el banco `scon4-banco` (presets `vita`, `vita-o3`, `vita-arm`). **En la Vita real:** lockstep 2996/2996 con las columnas 1-6 iguales (la 7, por el DAZ de ARM, aceptada); combate p50 28,7 ms en 1v1 (-O3 27,1; ARM 28,2) y 78,0 ms con 4 jugadores, ≈ 36-37× el 5800X3D, frente a 16,68 ms de presupuesto; menús ≈ 17,5 ms constantes. **Veredicto:** corrección OK; hay que optimizar la simulación ≈ 2× (1v1) y ≈ 5× (4 jugadores) para la Vita, sin efecto en T7.20. Linux por defecto: 75/75 IGUAL byte a byte y los DOL de siempre. docs/f7/vita.md; pendientes abajo) | 2-3 | sí |
| T7.13 | Spike **hsdview**: un .dat de HSD dibujado (**hecho**, 05/11/26: modelos de la ISO dibujados en directo con el C del port, ImGui y `hsdv-volcar`; el juego cede al host al cerrar cada frame; personajes SSIM 0,989-0,998 frente a Dolphin; docs/f7/imagen.md §16) | 2,5 | sí |
| T7.14 | Bucle real y **primera imagen del título** (<!-- RKO (05/11/26 21:16) -->**hecho**, 05/11/26: `--ventana` presenta el juego entero y el usuario lo jugó con mando; `gos_host_call`; 75/75 escenarios con ventana = sin ventana = T5.80; SSIM 0,974-0,998 frente a Dolphin; docs/f7/imagen.md §17. Pasan a T7.15 confirmar en Dolphin la pausa con START mantenido, y a T7.16 los cerezos y árboles pixelados) | 3 | sí |
| T7.15 | Semilla forzada, anclas y mando comprimido en el T-DOL; referencias de los 10 estados (<!-- RKO (06/11/26 07:09) -->**hecho**, 06/11/26: `SCON4_SEED`, guion anclado y `@pad_replay` anclado en el T-DOL con el contrato `tools/pad/ANCLAS.md`; L2 ligero con escenas, modo y anclas iguales; los 10 estados con referencias de Dolphin OGL y desfase estable, SSIM 0,855-0,998, en `docs/verify/estados.md`; las 5 confirmaciones pendientes, todas del juego. Vulkan/RADV de Dolphin cae: referencias con OGL) | 3 | |
| T7.16 | **Primera imagen de un combate** (<!-- RKO (06/11/26 10:42) -->**hecho**, 06/11/26: cada diferencia con su causa; parches de aurora 0003 (mag/min con el LOD sin recortar: los cerezos) y 0004 (centro de píxel en 7/12: moiré, agua, hierba, bordes); polvo y libro de Kakashi = azar, estado 7 = fase; 18 estados de combate de 0,951-0,985 a 0,991-0,9996 frente a Dolphin manual (`FastTextureSampling=False`, la referencia desde ahora); sesión con el usuario: la partida de los cerezos sale igual en Dolphin y se arregló la pausa sola de P2 al pasar al vivo; docs/f7/imagen.md §18 y docs/verify/combate.md. Pasan a T7.17 el fundido del vuelo de cámara que no recoge el .dff) | 3 | sí |
| T7.17 | Copias del EFB, sombras y efectos (<!-- RKO (06/11/26 20:54) -->**hecho**, 06/11/26: censo de las copias en los 75 escenarios (3 tipos: XFB, copia de pantalla 320×240 y sombras); parches de aurora 0005 (truncar a 8 bits), 0006/0007 (copias que reducen a su tamaño lógico o, por defecto y elegido por el usuario, a la resolución interna: `SCON4_VENTANA_COPIAS`) y 0008 (filtro antiparpadeo como el hardware, `SCON4_VENTANA_ANTIPARPADEO=1`, apagado por defecto); el fundido del vuelo de cámara era una copia anterior al .dff (`SCON4_GXFIFO_DFF_PREVIO`); las manchas de la valla son sombras; 36 estados de efectos frente a Dolphin manual; sesión con el usuario con MangoHUD y dos mandos nuevos; docs/f7/imagen.md §19 y docs/verify/efectos.md) | 3 | sí |
| T7.18 | Captura en el port y puerta de imagen triple (<!-- RKO (06/11/26 23:03) -->**hecho**, 06/11/26: captura canónica 640×480 determinista, reducción «caja» desde la escala de ventana y captura nativa; SSIM con ventanas enteras y peor tesela 16 con borde; umbrales 0,99 / 0,50 / 2,0 calibrados con pares reales y defectos simulados; 64 estados en el manifiesto tools/verify/estados.tsv con referencias de Dolphin manual y golden fuera de git; ctest `imagen` (opcional, 109 s con -j 3): Dolphin PASA 49 + OMITE 15, golden IGUAL 64/64; falla sin el 0004 o el 0003; docs/verify/puerta.md) | 3 | |
| T7.19 | Lockstep L1 con imagen y estado de GX serializable (<!-- RKO (07/11/26 10:59) -->**hecho**, 07/11/26: L1 en verde, 75/75 escenarios IGUAL en sin aurora, aurora con Dawn Null y aurora con Vulkan oculta (y byte a byte sin la variable nueva), con el hash de la FIFO por frame como 8.ª columna de SCON4_PAD_LOG (`SCON4_PAD_FIFO=1`, ~0,19 ms por frame) y `tools/verify/lockstep.sh` (2 h 18 min con 3 ranuras); el estado de GX serializable (GXES v1, 9400 B, BE y sin punteros; análisis sin dibujar; reemisión en un frame de aurora anterior al presentado) bit a bit en .dff reales y en directo; inventario del estado del host (211 variables, 51 del juego) con su regla automática; docs/f7/estado_gx.md, estado_host.md y verificacion.md §4.1. Pendiente: dffview (`strtol` sin validar en `--resimular`/`--dibujar-ultimos`, `fclose` tras un `fwrite` fallido, aviso si el lote no llega a N), `ESTADO_GX_ERR_CAMPO` (rangos semánticos al cargar, para L3 y red), las copias del EFB a textura en el estado para L3 (hoy el aura tarda ~20 frames en casar) y quizá la columna 8 en la puerta rápida (`ctest -L lockstep`)) | 3 | |
| T7.20 | Ritmo (limitador a 59,94 y modo de 59,94 Hz) y p99; rendimiento (<!-- RKO (11/11/26 18:36) -->**hecho**, 11/11/26: **espera híbrida** del limitador (`SCON4_VENTANA_ESPERA`, 500 µs por defecto: retraso p99 del despertar de ~230 µs a 4 µs con la ventana visible, por un 3 % de un núcleo); **monitor a 59,94 Hz en caliente** (`SCON4_VENTANA_MONITOR=59.94`, hyprctl sin tocar ficheros, con guardián: 4/4 salidas devuelven el monitor exacto en la sesión); **vsync atado al vblank por DRM**, experimental y apagado (en la sesión, atascos de FIFO de 90-220 ms con la imagen quieta; sin vsync a 59,94 Hz, limpio); **p99 del frame con imagen 6,58 ms** en 74 escenarios con caché caliente (punto 20 cumplido; lo único > 16,6 ms es `LZS_Encode` del juego) y la caché fría resuelta con una semilla de pipelines (`tools/pipelines_semilla.sh`, 0 tirones). A la vista del usuario, los modos iguales: queda el limitador a 99,65 Hz por defecto. Parche 0009 de aurora (la salida con MangoHUD). docs/f7/ventana.md §7) | 2-3 | sí |
| T7.21a | Visor sobre la imagen (ImGui) y tarjetas del mando; validación con imagen (<!-- RKO (12/11/26 08:10) -->**hecho**, 12/11/26: T7.21 partido en dos por el usuario el 11/11/26. Cajas de golpe y esferas de recepción proyectadas con la cámara del combate (vista del CObj, proyección del traductor; instantánea un cierre retrasada porque el juego dibuja antes de la lógica; 78,6 % de huesos casados con XF, error ≤ 1,5e-5), panel de frame data e historial, pausa del port con la última imagen y la interfaz encima (copia guardada, sin parche de aurora) y las tarjetas con el nombre del mando de cada jugador, solo en la ventana. Lockstep y puerta golden iguales con todo encendido. Sesión con el usuario: todo correcto; el panel, grande pero bien en 4:3. docs/f7/visor-imagen.md) | 3 | sí |
| T7.21b | Asistente de asignación en pantalla y menú de entrenamiento propio en lo que no toca el juego (<!-- RKO (12/11/26 21:11) -->**hecho**, 12/11/26: menú dentro de la pausa del port (toque de Back/SELECT, START en la pausa o F10 → Visor; F8 → Mandos; la misma entrada lo cierra y el juego sigue; pausa sola en F1) con pestañas Visor, Colores y Mandos y opciones en `entreno.ini`; nada de lo pulsado llega al juego; asistente en pantalla con la máquina de estados común de `scon4-mando asignar` (igual byte a byte), recarga en caliente; visor: rastro de los frames activos (30 frames), cajas ocultas con el menú del juego (SlibPause 0x80222FB0), panel compacto sin franjas, 4 jugadores como el HUD, acompañantes. Sesión con el usuario con sus ajustes. docs/f7/visor-imagen.md §8) | 3 | sí |
| T7.22 | Combate frente a Dolphin, frame a frame (<!-- RKO (12/11/26 22:43) -->**hecho**, 12/11/26: gancho `@fd` del T-DOL que lee los luchadores como el port y el mismo TSV que `SCON4_FRAMEDATA`; 12 combates de frame data (Ino, Sasuke, Kakashi; golpe y bloqueo; las dos ISO): con el azar de Dolphin por frame, iguales en todas las columnas (550 620 filas) y en sus tablas; con el azar solo en el ancla, 7/12 (lo demás, un hilo SEQ que arranca en la carga: alineación); la frame data publicada es fiel (depende de la semilla en qué golpes conectan). **El 16:9: sí, sin tocar el juego, en T7.22b** (decisión del usuario del 12/11/26). docs/verify/l2_combate.md) | 3 | |
| T7.22b | Imagen panorámica 16:9 sin tocar el juego (<!-- RKO (13/11/26 10:57) -->**hecho**, 13/11/26: EFB lógico 640×480 y físico 16:9; escena 3D a lo ancho (P0/P1 × k), HUD en el 4:3 central, regla del 2D «v5» decidida al dibujar; copias del EFB corregidas; sin parches de aurora; opción en entreno.ini y en la pestaña Pantalla; **16:9 por defecto con la ventana visible** (decisión del usuario), 4:3 con la oculta; simulación igual (lockstep 16:9 = 4:3 = T5.80; golden 64/64); en los bordes no falta nada (29 escenarios): el nivel 2 no hace falta. Sesión: «me convence mucho»; pide marcos decorativos para las pantallas en 4:3. docs/f7/panoramica.md) | 3-4 | sí |
| T7.23 | Proyectiles y agarres en el visor (opcional) (<!-- RKO (13/11/26 20:37) -->**hecho**, 13/11/26: extensión aparte de VisorFrame (`VisorExtra`, solo lectura, sin libm), opciones apagadas por defecto. **Proyectiles:** las 5 listas de `get_projectiles`, cajas del nodo +0x58 (la 1, de choque entre proyectiles), «golpea» como el juego; casan con la TOUCH. **Agarres:** no hay cajas: réplica de `is_throw_connected` (huesos 6 → 6/3 en XZ ≤ el rango de la tabla +0x54C, ±20°, estados y tipo); sector verde/ámbar con etiqueta; 1481 Y sin fallos. `SCON4_FRAMEDATA_EXTRA`, `fd_proy.py`, `fd_agarre.py`. Lockstep y golden iguales. Sesión: «los proyectiles bien», el agarre se entiende. docs/f7/proyectiles-agarres.md) | 2-3 | sí |
| T7.24a | Marcos decorativos y marcador estirado (<!-- RKO (13/11/26 22:05) -->**hecho**, 13/11/26: T7.24 partido por el usuario. Marcos en las bandas que eran negras (4:3 en ventana ancha; frames MENÚ a 16:9), solo en la ventana: el de serie, olas seigaiha generadas con código propio; PNG cargables de `~/.config/scon4/marcos/`; sin parpadeo. Marcador estirado (`gxtrad_marcador`, como el panorámico de Dolphin), **centrado por defecto**. Pestaña Pantalla: marcador, franjas y marco. Lockstep y golden iguales. Sesión: «el marco de serie con las olas me gusta». docs/f7/marcos.md) | 2-3 | sí |
| T7.24b | Cierre de F7. <!-- RKO (12/11/26 21:11) -->(<!-- RKO (14/11/26 07:48) -->**hecho**, 14/11/26: **F7 y F6 cerradas**. `scon4-core fpk` (`fpk-dump`) con el C del juego, igual a `tools/fpk_ref.py` en los 2476 ficheros de G4NJDA y los 2735 de SG4JDA; regresión de los 75 escenarios × 4 variantes IGUAL a T5.80; golden 64/64; docs/f6_cierre.md; balance de F7 en progress.md; los hitos del croquis al día). Decisión del usuario (12/11/26): **cierra también F6** sin tramos propios: `fpk-dump` (pequeño, sobre `slib_pack.c` portado), documentar qué cubre ya cada pieza (`scon4-core boot`, `SCON4_PAD_REPLAY`/`PAD_LOG`/`FRAMEDATA`/`GXFIFO_LOG`, los 75 escenarios de T5.80, el lockstep L1 de T7.19, `scon4-banco`) y marcar F6 hecha; el simulador de combate rápido de verdad, al rollback (objetivo 4) | 1,5-2 |  |

Total ≈ 60-65 h de F7, más 6-8 tramos de F5 intercalados. Hitos visibles: ventana (T7.2), mando real (T7.4), primera imagen de
GNT4 (T7.6), visor (T7.12), título (T7.14), combate (T7.16), juego con imagen, mando y visor (T7.21).

<!-- RKO (07/11/26 18:20) — pendientes abiertos al cerrar T7.12b -->
### Pendientes abiertos tras T7.12b (07/11/26)

- <!-- RKO (26/11/26 18:13) -->(**hecho en T9.4**, ADR 008: `option(SCON4_FMA_SOFT ON)`, 75 × 4 IGUAL; −18-23 % con O1 inmediato) **fma soft por defecto en Linux** (`PPCFP_FMA_SOFT=1` también en x86-64: mismos bits y un 21-25 % más rápida): decidido por el
  usuario el 07/11/26, **en un tramo aparte** con la pasada completa de lockstep 75×4 (cambia el código máquina por defecto).
- **Optimizar la simulación para la Vita** (≈ 2× en 1v1, ≈ 5× con 4 jugadores, docs/f7/vita.md §9): la fma soft en 32 bits
  (aritmética de 64 bits; ~100 000 `PPC_FMADDS` por frame en 1v1 y ~305 000 con 4 jugadores), `PSMTXConcat`/`PSMTXInvXpose`,
  la búsqueda de `gfn_host_of` en cada `GFNCALL` y el **coste fijo de ≈ 17,5 ms por frame** que se ve en los menús. Sin tramo
  asignado: es del port de la Vita (objetivo 3) y no condiciona T7.20.
- **`%zu` sin soporte en la newlib de VitaSDK:** los mensajes de port/src/input/entrada.c, anclada.c y port/src/guestmem.c salen mal
  en la Vita («zu filas …»; sin riesgo de caída: no llevan un `%s` detrás). Arreglo: `%u`/`%lu` con cast.
- **sg4_modo_4p_coop en base:** la columna 7 difiere en los frames 15109-15272 y 16819-16994 (la 6 igual y vuelve a coincidir) por un
  local `gf32 v[4]` sin iniciar en model2.c:3492 (`fn_8006CA48`), cuyo valor depende del código generado. Propuesta: iniciarlo y rehacer
  la referencia de T5.80 de ese escenario.
- **33 escenarios de i686 sin pasar** por tiempo (lista en build/t712b/a/i686-resto.txt; unas 2 h con `-j 1`,
  `BIN_SIN=build/port-linux-gcc-i686/scon4-core`).
- **protoxtu no caza un retorno float declarado `void`** (el caso de `fn_80067444`, que en i386 llenaba la pila del x87): ampliarlo a
  los retornos de coma flotante.
- **UNIMPL sin nombres en la Vita** (no hay `-rdynamic` ni `dladdr`): sale la dirección del host; una tabla de símbolos propia lo
  resolvería.
- **`gos_host_call` pide 8 MiB de pila** (`GOS_HOST_PILA`) y la zona del host del hilo de la Vita tiene 256 KiB: resolverlo (pila del
  host más pequeña en la Vita, o más zona) antes de llevar el camino con imagen a la Vita. El banco no lo usa.
- **Vita3K cae al salir** cuando el proceso termina desde el hilo secundario (SIGSEGV del emulador, también con `plat_salir`): fallo
  del emulador; los resultados ya están escritos.
- **Siguiente tramo (entonces): T7.20** (ritmo: limitador a 59,94 Hz y modo de 59,94 Hz del monitor; p99 con imagen; con el usuario;
  hecho el 11/11/26).

<!-- RKO (11/11/26 18:36) — pendientes abiertos al cerrar T7.20 -->
### Pendientes abiertos tras T7.20 (11/11/26)

- **Atascos de FIFO con vsync:** con `SCON4_VENTANA_VSYNC=1`, aurora se queda bloqueado 90-220 ms por copia en tramos de imagen quieta
  y ~4 ms fijos por copia esperando imagen libre. Medir con `wp_presentation` qué refresco toma cada imagen. Mientras, el vsync es
  experimental y está apagado (docs/f7/ventana.md §7).
- **La semilla de pipelines dentro del port:** hoy se genera aparte con `tools/pipelines_semilla.sh` y no se versiona, porque sale de
  ejecutar el juego. Decidir cómo se empaqueta o se genera en la primera ejecución.
- **`hyprctl keyword monitor`:** la regla no lleva vrr, `sdr_*` ni icc. Con Hyprland 0.57 (configuración en Lua), hay que revisarlo.
- **`ventana_aurora` guarda una muestra por frame sin TSV** (~24 MB por hora desde T7.20).
- Siguen abiertos los pendientes tras T7.12b (fma soft por defecto en Linux, optimizar para la Vita, `%zu`, sg4_modo_4p_coop, i686,
  protoxtu, `gos_host_call` en la Vita).
- **Siguiente tramo: T7.21** (visor y asistente sobre la imagen con ImGui y validación con imagen, más las tarjetas con el nombre del
  mando de cada jugador; con el usuario). Antes, decidir con el usuario si se parte en dos y la opción 16:9.



<!-- RKO (12/11/26 08:10) — pendientes abiertos al cerrar T7.21a -->
### Pendientes abiertos tras T7.21a (12/11/26)

- **Decisiones del usuario (11/11/26):** T7.21 se parte en **T7.21a** (visor sobre la imagen y tarjetas: hecho) y **T7.21b** (asistente en
  pantalla y menú de entrenamiento); la opción 16:9 se decide en **T7.22**. Con 16:9, los paneles ya no caben en las franjas: reducirlos.
- **Del visor, para T7.21b:** en ventana 4:3 los paneles tapan a los luchadores; la etiqueta de acompañantes («P5 sas») se confunde con
  jugadores; las esferas se pintan sobre el menú de pausa del juego; afinar colores, opacidades y tamaños; qué número enseña «PAUSA».
- **Del visor, para M8/T7.23:** proyectiles y agarres; hitstun/blockstun son «del último golpe»; la cifra «5Y +207» con activos 0 de
  `visor_fd`.
- **Menores:** elipse en vez de silueta exacta; `ss_componer` sin HiDPI; `SCON4_VENTANA_FUENTE` solo comprueba que se abre; coste de GPU
  de la copia guardada sin medir; la pausa presenta a ~50 Hz.
- Siguen abiertos los pendientes tras T7.20 y T7.12b.
- **Siguiente tramo: T7.21b** (con el usuario).


<!-- RKO (12/11/26 21:11) — pendientes abiertos al cerrar T7.21b -->
### Pendientes abiertos tras T7.21b (12/11/26)

- **El aspecto final del menú de entrenamiento** lo definirá el usuario más adelante (retoques: hueco bajo las filas, «× 1.00» sobre el
  tirador, resalte de Z en el dibujo del mando).
- **16:9 (T7.22):** si sale adelante, habilitar la pestaña Pantalla del menú y reducir los paneles (sin franjas no caben).
- **Del asistente:** sin la cruceta de GameCube (como la terminal), sin el teclado en la lista, sin modo «en crudo»; con el Qanba, los
  pasos del stick C esperan 8 s. Sticks y gatillos se tragan solo por encima del 50 % al cerrar el menú.
- **Del visor:** esferas sobre la pantalla 2D de «VS / 3 Man Elimination» (de T7.21a); proyectiles y agarres (T7.23).
- **F6 se cierra en T7.24** (decisión del usuario del 12/11/26).
- Siguen abiertos los pendientes tras T7.21a, T7.20 y T7.12b.
- **Siguiente tramo: T7.22** (combate frente a Dolphin frame a frame; decidir el 16:9).


<!-- RKO (12/11/26 22:43) — pendientes abiertos al cerrar T7.22 -->
### Pendientes abiertos tras T7.22 (12/11/26)

- **Resembrar el azar en las anclas** en el port y en el T-DOL sin gdb (quitaría la diferencia por las cargas; no la de lo que arranca
  durante la carga). Sin tramo.
- El stub `@fd=cajas,esferas` no guarda FPSCR (sin efecto medido). Más personajes y los proyectiles y agarres (T7.23).
- Siguen abiertos los pendientes tras T7.21b, T7.21a, T7.20 y T7.12b.
- **Siguiente tramo: T7.22b** (16:9 sin tocar el juego, con el usuario).


<!-- RKO (13/11/26 10:57) — pendientes abiertos al cerrar T7.22b -->
### Pendientes abiertos tras T7.22b (13/11/26)

- **Marcos decorativos** (petición del usuario, 13/11/26) para las pantallas que siguen en 4:3 con el 16:9 (título, menús, selección,
  carteles): opción «Franjas: negras / marco» en la pestaña Pantalla, imágenes cargables y uno de serie propio. Propuesto en T7.24.
- Escenarios 14, 18 y 30 sin medir en 16:9; la clase MENÚ con un frame de retraso; el cartel 対戦 → combate con el escenario asomando; los
  rótulos que entran desde fuera aparecen en el borde del 4:3; dffview y hsdview sin 16:9.
- Siguen abiertos los pendientes tras T7.22, T7.21b, T7.21a, T7.20 y T7.12b.
- **Siguiente tramo: T7.23** (proyectiles y agarres en el visor; opcional en el plan).


<!-- RKO (13/11/26 20:37) — pendientes abiertos al cerrar T7.23 -->
### Pendientes abiertos tras T7.23 (13/11/26)

- **Opción «Marcador: centrado / estirado»** para el 16:9 (decisión del usuario del 13/11/26, en T7.24; preguntarle el valor por defecto):
  el HUD a lo ancho, como el panorámico del FIFO Player de Dolphin, clasificándolo «tal cual».
- **Del visor:** el sector del agarre aéreo puede quedar sobre el marcador; sin la rama de las repeticiones ni la ruptura de agarres; el
  choque de agarres no se predice; en 4 jugadores, contra el objetivo o el más cercano. Proyectiles sin la prueba a ras de suelo ni la
  caja orientada. Con las opciones encendidas en modo «vivo», la extensión se lee aunque la capa de cajas esté apagada.
- Las acciones del muñeco ya están en la pausa del juego (相手の動作 / 2P Action): no hace falta opción propia (usuario, 13/11/26).
- Siguen abiertos los pendientes tras T7.22b, T7.22, T7.21b, T7.21a, T7.20 y T7.12b.
- **Siguiente tramo: T7.24** (cierre de F7 y de F6; marcos decorativos y marcador estirado).


<!-- RKO (13/11/26 22:05) — pendientes abiertos al cerrar T7.24a -->
### Pendientes abiertos tras T7.24a (13/11/26)

- **La tabla «Hitos ejecutables» del croquis está desfasada** (el usuario lo preguntó el 13/11/26): L2 y L3 están conseguidos (T7.19, T7.22;
  T7.14, T7.16), L1 a falta de `fpk-dump` y L4 a falta de F8; las horas son las del plan. Corregirla en T7.24b con el balance de F7.
- Del marcador estirado: un frame centrado al entrar en el combate (el retraso de la clase MENÚ). De los marcos: un PNG cambiado no se relee
  hasta reiniciar; tope de 16 por ejecución; dffview y hsdview siguen escribiendo `<datos>/user/imgui.ini`.
- Siguen abiertos los pendientes tras T7.23, T7.22b, T7.22, T7.21b, T7.21a, T7.20 y T7.12b.
- **Siguiente tramo: T7.24b** (cierre de F7 y de F6: `fpk-dump`, la regresión de los 75 escenarios, el balance de F7 y los hitos).


<!-- RKO (14/11/26 07:48) — F7 cerrada -->
### F7 cerrada (14/11/26)

Con T7.24b se cierran **F7 y F6** (balance en docs/progress.md; F6 en docs/f6_cierre.md). Quedan abiertos, para F8 y después, los
pendientes de las secciones anteriores que no se han resuelto, y además:
- **De `fpk`:** `gos_dvd_mount` se fía del FST de la ISO (`n_entries` y nombres sin acotar); ahora que `fpk` lee ISOs ajenas convendría
  acotarlo. GNTool no se ha comparado (pide Gradle y dependencias).
- **Siguiente: el plan de F8** (sonido MusyX/DTK, tarjeta de memoria y vídeos HVQM4; ADR 007), a decidir con el usuario.
- <!-- RKO (14/11/26 08:26) -->**Hecho en T8.0 (14/11/26):** el plan de F8 está en la ADR 007 (`docs/adr/007-f8-sonido-tarjeta-video.md`), con las
  decisiones del usuario; los pendientes de arriba siguen abiertos fuera de F8.

## Riesgos principales

- **aurora sin releases y con un autor principal:** fijar el SHA, aislar el traductor del dialecto `GX_AURORA`, parches propios.
- **TEV que WebGPU no reproduce igual** (operaciones lógicas, líneas y puntos anchos, textura Z, indirectas, copias del EFB): la
  puerta de imagen y el spike dffview lo destapan pronto.
- **No determinismo:** nada de la GPU (GXPeekZ, draw done, tiempos) llega a la RAM de consola ni al tiempo virtual; lockstep L1.
- **Oráculo frágil:** el nogui 2606 dejará de cargar con la próxima subida de ffmpeg, Qt6 o glslang; plan B, compilarlo.
- **Rollback:** dibujar escribe estado del juego, así que no se puede saltar el dibujo al re-simular; con 4 luchadores, 7 frames de
  re-simulación van justos incluso con la caché de NI.
- **Mandos:** el modo 6013 del 8BitDo puede no abrirse con SDL 3.4 (el XInput sí); codificadores de arcade con mapeo erróneo.
