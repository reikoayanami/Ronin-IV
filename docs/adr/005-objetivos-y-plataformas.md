<!-- RKO (16/10/26 08:05) — ADR 005: objetivos del proyecto por prioridad y restricciones de diseño que impone el port a PS Vita -->
# ADR 005 — Objetivos y plataformas

**Estado:** aceptada (16/10/26, decisión del usuario).

## Prioridades
<!-- RKO (15/11/26 15:25) — decisión del usuario (15/11/26, durante T8.4): la Vita pasa delante de Windows -->
**Desde el 15/11/26 (decisión del usuario):** «haciendo el port a PSVita antes que a Windows. Ya una vez acabemos el port a Windows,
continuará con el rollback». Orden vigente: **1. Linux (F5-F8) · 2. PS Vita sin rollback (F9) · 3. Windows (F10) · 4. Rollback (F11).**
<!-- RKO (16/11/26 16:09) — subhito pedido por el usuario el 15/11/26 -->
**Subhito entre Linux y la Vita (usuario, 15/11/26): probarlo en la Steam Deck** («doy por hecho que no habrá que aplicar ninguna
optimización»): tramo T8.27 tras el cierre de F8 (ADR 007). Es Linux x86-64 (Zen 2), así que la simulación es la misma; lo que hace falta es
una build portable (SteamOS trae un glibc y unas bibliotecas más viejos que EtrOS), la pantalla de 1280×800, Steam Input y el botón «Salir»
del menú F10. Mismos hashes que en el PC.

<!-- RKO (24/11/26 22:46) — decisión del usuario (24/11/26, durante T8.27) -->
**Alcance por versión (usuario, 24/11/26): la PS Vita (F9), Windows (F10) y el rollback (F11) son solo para SCON4** (SG4JDA, la versión que juega la
comunidad: hoy la 2.1.0; hay una nueva en beta). G4NJDA (la japonesa,
la única con vídeos) queda como base del decomp y del port de Linux (con la Steam Deck). Consecuencias: en F9-F11 no se porta lo que solo usa
G4NJDA (los vídeos HVQM4); los lanzadores fuera de EtrOS arrancan SCON4 por defecto; si la beta de SCON4 cambia el DOL, habrá que casar esa versión.
**El subhito Steam Deck, hecho (T8.27, 24/11/26):** mismos hashes que el PC en la propia Deck (`docs/f8/deck.md`).
<!-- RKO (11/12/26 17:58) — decisión del usuario (11/12/26, T9.19b) -->
**La Vita, APARCADA (usuario, 11/12/26):** la puerta de viabilidad de T9.19b no pasa (el A9 no corre la simulación de SCON4 a 60 tics/s con
imagen; `docs/f9/cierre.md`). Se queda la app jugable a cámara lenta y se retomará «en el futuro con un recompilado más agresivo». **Siguiente:
Windows (F10)**, hecho en conjunto con una sesión de Claude Code en el PC con Windows 10 del usuario (repo «Scon4-port»; `docs/f10/traspaso.md`).

La lista de abajo es la histórica (16/10 y 25/10/26) con la numeración de entonces.

1. **Port a Linux** (x86-64): el objetivo en curso (F5-F8).
2. **Port a Windows** (MinGW-w64): F9 (desde el 15/11/26, F10: tras la Vita).
<!-- RKO (25/10/26 09:40) — decisión del usuario (25/10/26): la Vita pasa delante del rollback -->
3. **Port a PS Vita** (VitaSDK, ARM Cortex-A9, 32 bits, vitaGL), **sin rollback** (desde el 15/11/26, el 2.º: F9), con las opciones del port de escritorio
   (controles reasignables, entrenamiento, visor…).
4. **Rollback netcode** sobre el port de escritorio (ver la sección del manual): requiere estado determinista y serializable y, además,
   **menús nuevos de emparejamiento en línea**, que hay que diseñar; por eso va el último (decisión del usuario, 25/10/26; antes era el 3).

<!-- RKO (22/10/26 21:59) — decisión del usuario (22/10/26): la Vita no tendrá rollback -->
**La Vita, sin rollback** (decisión del usuario, 22/10/26): el rollback re-simula 5-7 frames dentro de cada frame, y en el A9 un
solo frame ya puede ir justo (la simulación tarda 0,6 ms en un 5800X3D; en la Vita, 30-60 veces más). Si la Vita tiene juego en
red, será por retardo (lockstep, como el netplay de Dolphin) y solo si la simulación da 60 fps. El rollback es de escritorio
(Linux y Windows). Un spike de rendimiento de la simulación en la Vita va dentro de F7 (ADR 006, T7.12b).

## Restricciones de diseño desde ya (para no cerrar la puerta a la Vita)
- **Base de memoria configurable.** Hoy la RAM de consola está en identidad en 0x80000000 (ADR 003). En la Vita no se puede
  elegir esa dirección: `DP`, `GADDR`, `GA_RAW` y compañía deben poder sumar una base variable. Todo acceso pasa ya por esas
  macros; no introducir accesos que dependan de la identidad.
  <!-- RKO (07/11/26 18:19) -->**Hecho en T7.12b:** opción `SCON4_GMEM_BASE` (ADR 003, «T7.12b»), validada en el PC con los presets
  `linux-gcc-base` y `linux-gcc-i686` y en la Vita real.
- **Renderizador con backends intercambiables (F7).** Una capa GX propia con interfaz de backend: aurora (Vulkan, D3D12, Metal)
  en PC y, más adelante, vitaGL (OpenGL ES) en la Vita. No atar el código del juego ni los shims de GX a aurora.
- **Nada específico de x86.** Sin intrinsics SSE ni ensamblador de PC en el juego; el cambio de contexto de los hilos, aislado
  en un fichero por arquitectura.
  <!-- RKO (07/11/26 18:19) -->**Hecho en T7.12b:** `coro_x86_64.S`, `coro_i386.S` y `coro_armv7.S`, con el marco inicial por arquitectura en
  `coro.c`; el juego entero, HSD y el SO del port compilan para ARM sin cambios de lógica.
- **Coma flotante de Gekko portable** (ADR 004): ppcfp.h no puede depender de un fma de hardware (el A9 no lo tiene).
  <!-- RKO (07/11/26 18:19) -->**Hecho en T7.12b:** `PPCFP_FMA_SOFT` (ADR 004, «T7.12b»); la `fma()` de newlib resultó no ser fusionada.
- **Rollback:** todo el estado del juego vive en la RAM de consola o en estructuras serializables del port; nada de estado de
  juego escondido en punteros del host.

## Requisitos del port de escritorio (Linux y Windows)
<!-- RKO (16/10/26 08:15) — requisito del usuario -->
- **Controles reasignables por el usuario.** Cualquier botón del mando o del arcade stick debe poder asignarse a cualquier
  acción del juego (A, B, X, Y, L, R, Z, Start, cruceta y sticks de GameCube), con perfiles por dispositivo y por jugador.
  - Entrada por SDL3 con las dos vías: la API de *gamepad* (mandos reconocidos) y la de *joystick* en crudo (muchos arcade
    sticks y codificadores no traen mapeo de gamepad; se asignan por número de botón, eje o hat).
  - Configuración guardada en un fichero legible (por ejemplo, TOML o INI en el directorio de configuración del usuario),
    editable a mano, y una pantalla o asistente para asignar pulsando el botón.
  - Varios dispositivos a la vez (P1 y P2), conexión en caliente y teclado como dispositivo más.
  - La entrada reasignada se convierte en el PADStatus de GameCube en el mismo punto que `SCON4_PAD_REPLAY`, así que el
    rollback y las repeticiones siguen viendo la entrada de la consola.

## Herramientas de entrenamiento (escritorio)
<!-- RKO (16/10/26 08:19) — petición del usuario -->
- **Visor de hitboxes:** cajas de golpe, cajas de recepción (las esferas de colisión de los huesos), agarres y proyectiles,
  dibujadas encima del combate con colores distintos y activables por separado.
- **Frame data:** por acción, arranque, frames activos, recuperación y ventaja en golpe y en bloqueo; y en directo, el
  estado de cada personaje (acción, frame de la acción, hitstun y blockstun), daño y guardia de la caja que conecta.
- **Controles de entrenamiento:** pausa y avance frame a frame, y presentación de la entrada.
- **Fuentes de datos:** el port lee las estructuras del juego directamente: cajas de golpe (chr_act.c: temporizador, ángulo,
  potencia, daño y guardia), esferas de colisión (model1.c), máquina de acciones (+0x23C/+0x240 del luchador) y la tabla de
  acciones del script (chr_tbl). Solo lee: no cambia el estado, así que no rompe ni el determinismo ni el rollback.
- **Por fases:** (1) volcado sin ventana por frame (TSV) en cuanto haya combate con mando en el port, útil también para
  contrastar con frame data conocida; (2) tabla de frame data por personaje generada ejecutando cada acción con un guion de
  mando en el modo entrenamiento; (3) superposición visual en F7, con el renderizador. Sirve igual para SCON4, que cambia
  los movimientos en sus scripts: el visor muestra los datos del juego que se esté ejecutando.

## Menú de opciones interno de la Vita (apuntes del usuario, 25/10/26)
<!-- RKO (25/10/26 09:57) — apuntes del usuario para el port a Vita -->
Cuando llegue el port a la Vita, un **menú de opciones propio del port** (fuera del juego), con la referencia del port de Animal
Crossing a la Vita (captura del usuario en (fichero local): pestañas Graphics / Gameplay / Save / Controls /
Online; en Graphics, Resolution, Aspect, MSAA, Tex Pack…; START guarda, «~» marca un cambio sin guardar y guardar reinicia el juego).
- **Resolución:** 480×272, 720×408 y 960×544 (la nativa de la pantalla). En las pruebas se decide si se quita alguna, por fidelidad de
  imagen y por rendimiento (el spike T7.12b medirá el coste de la simulación; la imagen, en el port).
- **Relación de aspecto:** 4:3 (la original, con bandas) y 16:9 (la pantalla de la Vita es 16:9: el ensanchado de la imagen del juego
  que se probó en T7.10 con el truco panorámico, con el HUD sin estirar).
- Lo demás, como en escritorio (controles reasignables, entrenamiento, visor) y sin rollback.

<!-- RKO (07/11/26 18:19) — T7.12b: lo medido en la Vita real y lo que implica (no cambia ninguna decisión) -->
## Medido en la Vita (spike T7.12b, 07/11/26)
La simulación sin imagen ni sonido (el banco `scon4-banco`, `docs/f7/vita.md`) en la Vita del usuario (HENkaku Ensō, CPU a 444 MHz,
`-O2` Thumb-2), en ms por frame lógico:

| Pase | p50 | p95 | p99 | PC (5800X3D) p50 | Vita / PC |
|---|---:|---:|---:|---:|---:|
| 1 contra 1, combate (chr_vs_kak_nej, 4050 frames) | **28,70** | 31,55 | 33,17 | 0,79 | ≈ 36× |
| 1 contra 1 con `-O3` | 27,09 | 29,79 | 31,54 | | |
| 1 contra 1 en modo ARM | 28,20 | 30,99 | 32,57 | | |
| 4 jugadores, combate (modo_4p_4p, 5361 frames) | **77,98** | 82,58 | 84,79 | 2,11 | ≈ 37× |
| Menús (escena 3), en todos los pases | ≈ 17,5 | | | | |

- **Corrección: OK.** Lockstep en el aparato (chr_vs_kak_nej, 3000 frames): **2996/2996 filas con las columnas 1-6 iguales** a la
  referencia del PC; la columna 7 (montón) difiere en los frames 2627-2996 por el DAZ de ARM (ADR 004, «T7.12b»), aceptado por el
  usuario con la condición de las columnas 1-6.
- **Velocidad: falta.** El factor Vita/PC (≈ 36-37×) cae dentro del 30-60× estimado. A 59,94 Hz hay 16,68 ms por frame: solo la
  simulación necesita **≈ 2× (1v1) y ≈ 5× (4 jugadores)** de mejora, antes de sumar la imagen (vitaGL) y el sonido. `-O3` (5-6 %)
  y el modo ARM (2 %) no cambian eso.

**Consecuencias para el objetivo 3 (no cambian las decisiones de arriba):**
- La Vita sigue **sin rollback**, y lo medido lo confirma: un solo frame no cabe. El juego en red por retardo solo sería posible
  tras optimizar, y necesitaría además lockstep exacto PC↔Vita (hoy difiere la columna 7 por el DAZ).
- El port de la Vita necesita **un trabajo de optimización de la simulación** antes del backend de imagen: la fma soft en 32 bits
  (aritmética de 64 bits), `PSMTXConcat`/`PSMTXInvXpose`, la búsqueda de `gfn_host_of` en cada `GFNCALL` y el coste fijo de
  ≈ 17,5 ms por frame que se ve en los menús. Va en los pendientes de la ADR 006; no condiciona T7.20 (en el PC sobra margen).
- El modo de 4 jugadores es el que más se aleja (≈ 5×): si tras optimizar no llega, es candidato a limitarse en la Vita (decisión
  del usuario cuando haya cifras nuevas).
- El coste estimado del port (60-150 h, abajo) tiene que contar con ese ajuste de rendimiento; el spike ya hizo la base de memoria,
  la compilación con VitaSDK, el cambio de contexto en ARM y la coma flotante.

<!-- RKO (25/11/26 19:52) — T9.0: el plan de F9 en la ADR 008 -->
## El plan de F9 (T9.0, 25/11/26)
El port a la Vita tiene su ADR propia: **`docs/adr/008-f9-vita.md`** (21 tramos, ≈ 111-150 h). Lo que corrige o concreta de esta ADR:
SCON4 pide **≈ 3×** en 1v1 (no 2×: pesa más que G4NJDA, que era lo medido); el 4 jugadores (≈ 5×) se decide en T9.7 con la cifra real;
**CapUnlocker da el 4.º núcleo, no una frecuencia**; con `ATTRIBUTE2=12` la aplicación tiene 365 MiB y DMR no hace falta; el menú de la Vita
ofrece 720×408 y 960×544 (480×272 fuera salvo que las pruebas digan otra cosa), 4:3/16:9 y MSAA; multijugador local con MiniVitaTV.

## Coste estimado del port a Vita (orientativo)
60-150 h tras el port de PC (F7-F8): base de memoria y compilación con VitaSDK, cambio de contexto en ARM, backend GX sobre
vitaGL (lo más grande) y ajuste de rendimiento.
