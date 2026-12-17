<!-- RKO (22/10/26 15:10) — T5.74: plan de F7, parte «mando»: mando por SDL3, controles reasignables y visor de entrenamiento -->
# T5.74 · Plan de F7: mando y visor de entrenamiento (clave «mando»)

Investigación y diseño, sin tocar el repo. Todo lo de este informe está en `build/t574/mando/`: este fichero,
`mandos.ini` (ejemplo del fichero de controles) y `sonda/` (dos programas pequeños de prueba con SDL3 y lo que han
producido). Las otras dos partes del plan (imagen y verificación) las llevan otros agentes. Aquí solo aparecen cuando
algo del mando o del visor depende de ellas.

## Resumen
1. **La entrada en vivo entra por el mismo gancho que `SCON4_PAD_REPLAY`** (al entrar en `HSD_PadRenewMasterStatus`),
   una vez por frame lógico. Una fila se lee de SDL3 y se escribe en la entrada de la cola de HSD que el juego va a
   consumir. `PADRead` no cambia: sigue devolviendo un valor constante y **no lee nunca SDL**. Así, lo vivo, la
   reproducción, la grabación y, más adelante, el rollback pasan por una sola interfaz: «fila de 13 palabras del frame N».
   Una partida en vivo grabada (`SCON4_PAD_RECORD`, nueva) se reproduce bit a bit con el `SCON4_PAD_REPLAY` de hoy.
2. **No se usa el módulo de mando de aurora** (`aurora_pad`). Hay cuatro motivos: solo abre gamepads de SDL (no
   joysticks en crudo, así que no sirve para muchos arcade sticks); guarda la configuración en binario (`.controller`,
   `keyboard_bindings.dat`), que no se puede editar a mano; su `PADStatus` no es el del juego (lleva `extButton` y está
   en el orden de bytes del PC); y es C++ atado a aurora. Se escribe un módulo propio en C: una parte sin SDL
   (conversión, perfiles, fichero) y otra con SDL3. Las dos se pueden llevar a Windows y, por SDL3, también a la Vita.
3. **El 8BitDo funciona hoy con SDL 3.4.18 sin hacer nada.** En modo XInput (2dc8:310b), SDL lo ve como gamepad
   «standard» por evdev, con mapeo automático. Tiene 6 ejes, 11 botones y 1 hat, y un ruido en reposo de 0
   (`sonda/lista.txt`).
4. **Controles reasignables:** el fichero `~/.config/scon4/mandos.ini` usa un formato INI propio, con perfiles por
   dispositivo y, si se quiere, por jugador. Hay entrada de gamepad por posición, de joystick en crudo (botón, hat o eje)
   y de teclado, y atajos del port. El asistente tiene un prototipo en terminal (`padprobe asignar`) que se puede probar
   ya, antes de que haya imagen.
5. **Visor:** framedata.c ya lee todo lo necesario para las cajas de golpe y las esferas de recepción. El prototipo
   `visor2d` las dibuja en 2D a partir de un volcado real, sin imagen y sin ventana, con el renderizador por software de
   SDL3 (`sonda/visor_*.png`). Antes de F7 se puede tener una ventana SDL 2D en directo; con imagen, se superpone con el
   ImGui que trae aurora. Regla: el visor no usa nunca las funciones GX del juego, porque escriben `__GXData` en la RAM
   de consola y cambiarían el hash y el estado de rollback.
6. **Pruebas sin el usuario:** el mando virtual de SDL3 (`SDL_AttachVirtualJoystick`) recorre toda la ruta de SDL sin
   hardware ni ventana. `padprobe virtual` ya produce filas en el formato de `SCON4_PAD_REPLAY`, idénticas en
   codificación a las grabaciones de Dolphin.

---

## 1. Cómo llega hoy la entrada al juego en el port

```
alarma VI (59,94 Hz, tiempo virtual)  port/src/os/vi.c  vi_retrace → post_cb
  └─ fn_800143AC (src/game/pad.c)  → HSD_PadRenewRawStatus (src/sysdolphin/baselib/controller.c)
        └─ PADRead (port/src/os/pad.c)  → entrada nueva en la cola de HSD_PadLibData (0x8024C7C0; 5 entradas de 0x34 B
                                          = PADStatus[4] big-endian + la palabra que devuelve PADRead)
bucle del juego, una vez por frame lógico:
  handle_controller_inputs (src/game/pad0.c)  GameState+0x34 += 1
     └─ HSD_PadRenewMasterStatus (src/sysdolphin/baselib/controller3.c)
          ├─ gos_pad_replay_hook()  ← AQUÍ: SCON4_PAD_REPLAY sustituye la entrada que se va a consumir (la de qread),
          │                            SCON4_PAD_LOG escribe la traza y SCON4_FRAMEDATA vuelca el estado (solo lectura)
          └─ consume una entrada: HSD_PadClamp, HSD_PadADConvert, normalizado, cruceta → estado maestro (0x8024C7F4)
     └─ HSD_PadRenewCopyStatus → mandos del juego (0x80222EB0) → handle_stick_movement → … → fn_80042554 por luchador
```

- **Hoy** `PADRead` devuelve el canal 0 conectado y en reposo, y los canales 1 a 3 sin mando (`err = -1`). La entrada
  real solo llega por el gancho (`port/src/os/pad.c`, `padr_consume`). Las filas tienen el formato de
  `tools/tdol/padlog.py` y las generan `tools/pad/padgen.py` (guiones `.pad`) o las películas de Dolphin.
- **Una entrada por frame:** en el port, la cola tiene exactamente una entrada al llegar al gancho en todos los frames
  (`qcount = 1` en los 11 996 frames de `build/t571/entrada/ctx/entreno.fix.c.frames`). Es lo que cabe esperar con tiempo
  virtual: la lógica no consume tiempo virtual, así que hay un retrace por frame y nunca hay frames con retraso.
- **Lo que hace el juego con los valores.** Con la configuración 1 de GNT4 (`lbl_802062C8`, leída del DOL; es igual en
  G4NJDA y en SG4JDA), `fn_80014284` la reparte en HSD_PadLibData:

  | parámetro | valor | efecto (controller3.c, pad0.c) |
  |---|---|---|
  | stick: mínimo / máximo | 15 / 87 (radial) | por debajo de 15, 0; por encima de 87, se recorta a 87; luego se resta 15 → 0…72 |
  | stick: divisor | 72 | normalizado = módulo / 72 (1,0 a partir de 87) |
  | gatillos: mínimo / máximo / divisor | 40 / 170 / 130 | por debajo de 40, 0; normalizado (v − 40) / 130 |
  | cruceta | modo 3 | nunca dos ejes a la vez: se queda el último |
  | anchura de sector (ADConvert de HSD) | 0,0 rad | cuadrantes exactos a ±45° |
  | handle_stick_movement | 15 / 69 / +5 / −2,5 | «inclinado» con módulo > 69 o si sube > 5 en un frame; se suelta con < 15 o si baja > 2,5 |
  | repetición | 30 y 4 frames | primer repetido y periodo |

  Consecuencias. (a) Cualquier inclinación completa que llegue a un radio de 87 es «1,0» para el juego: las cifras de
  Dolphin (101 en los ejes y 71/71 en la diagonal, radio 100,4) llegan de sobra. (b) El juego ya tiene una zona muerta
  de 15 sobre ~100, así que la del port solo hace falta para la deriva del mando físico. (c) Una entrada digital pasa de
  0 a 72 en un frame, así que siempre cuenta como «golpe de stick» (el juego enciende el bit de inclinado por la subida
  de más de 5).
- **La cruceta de GameCube:** en G4NJDA, `fn_80042C40` (`src/game/code_80042c40.c`) lleva la cruceta a los bits
  0x100000-0x800000 (no mueve al personaje). En **SCON4** el parche la convierte en dirección (bits 1, 2, 4 y 8). Por eso
  el usuario tiene la cruceta del 8BitDo asignada también al stick principal en su `GCPadNew.ini`. El perfil del port
  hace lo mismo.
- **El juego tiene su propia configuración de botones** por puerto (`lbl_80224B58 + 0x162C + 0x10·puerto`, en los datos
  guardados; la pone por defecto `code_80042de8.c:2170`, y `fn_80042C40` la aplica). Hay, por tanto, dos capas:
  - **la del juego:** botón de GameCube → acción. Es estado del juego, va en la tarjeta y entra en el rollback;
  - **la del port:** botón físico → botón de GameCube. Queda fuera del estado del juego.

  El port no toca la primera.

## 2. SDL3 en el port: diseño

### 2.1 La regla: una fila por frame lógico, en el gancho
- **Fuentes** (producen la fila del frame N): `tabla` (`SCON4_PAD_REPLAY`, la de hoy), `vivo` (SDL3, nueva) y, en el
  futuro, `red` (rollback: la fila local más la remota, prevista o confirmada). Combinación útil desde el primer día:
  **«guion y después vivo»**. Las filas de la tabla mandan mientras las haya (los menús, a ciegas, con un `.pad` que ya
  existe) y después manda el mando (`SCON4_PAD_LIVE=1` junto con `SCON4_PAD_REPLAY`). Así se puede jugar el
  entrenamiento antes de tener imagen.
  <!-- RKO (06/11/26 10:42) — T7.16 --> Con una tabla anclada, los puertos que la tabla deja conectados (err = 0 en su w2)
  siguen conectados y en reposo en el vivo hasta que un mando pulse START y los tome (`EntradaConfig.puertos_tabla`). Antes
  quedaban «sin mando» y SCON4 se pausaba solo («PAUSED BY P2», una pausa que solo quita P2); lo vio el usuario en T7.16.
- **Sumideros** (leen la fila consumida): `SCON4_PAD_LOG` (hoy), **`SCON4_PAD_RECORD=partida.tsv`** (nuevo: escribe
  exactamente el formato de `SCON4_PAD_REPLAY`, `FRAME w0 … w12`, incluido el byte de relleno), `SCON4_FRAMEDATA`, el
  visor y la presentación de la entrada.
- **`PADRead` sigue siendo constante.** Las entradas de la cola que el juego no consume también están en `.bss` (la
  cola vive en `lbl_80222BC0+0x180`) y entran en el hash de `SCON4_PAD_LOG`. Si `PADRead` leyera SDL, una partida en
  vivo y su reproducción tendrían hashes distintos aunque el juego hiciera lo mismo. Por eso lo vivo entra **solo** por
  el gancho.
- **Si `qcount = 0`, no se consume nada** (como hoy en la reproducción). La fila viva de ese frame se pierde, igual que
  en la consola sin retrace nuevo, y no se graba. En el port no pasa (siempre 1), pero el código lo trata.
- **Determinismo con floats del host.** La conversión del stick (atan2 y cos en `double`) es del PC, y está bien así,
  porque lo que entra en el juego, se graba y se envía por red son los **enteros** del `PADStatus`. Cada máquina
  convierte su propio mando una vez y las demás reciben la fila.
- **Vibración:** `PADControlMotor` guarda la orden por canal (`gos_pad_motor`, desde T5.39). El backend de SDL la pasa
  a `SDL_RumbleGamepad` del dispositivo asignado a ese puerto. Es solo salida: no vuelve al juego y no afecta al
  determinismo. La palabra de estado de la fila lleva un bit por canal conectado (0x80000000 el 1, 0x40000000 el 2…),
  como las grabaciones de Dolphin y `padgen.py`.

### 2.2 Cuándo se lee SDL
- **En el gancho:** se llama a `SDL_UpdateJoysticks()` y se leen los estados (`SDL_GetGamepadButton/Axis`,
  `SDL_GetJoystickButton/Hat/Axis`). La latencia es la mínima, la misma que en la consola: lo que lee el frame N afecta a
  la imagen N. El gancho corre en la pila de una corrutina, pero son 256 KiB (`port/include/coro.h`): de sobra para
  esas lecturas.
- **Eventos** (conexión en caliente, teclado y el asistente): se leen del bucle de eventos.
  - Sin ventana: un `SDL_PollEvent` en el bucle ocioso del planificador (`port/src/os/gos.c`, `gos_idle_hook` o justo
    antes de saltar a la alarma VI).
  - Con aurora: de `aurora_update()`, que reenvía todos los eventos de SDL como `AURORA_SDL_EVENT`
    (`lib/window.cpp:process_event`).
- **Teclado:** SDL solo entrega teclas a una **ventana con foco**. Sin ventana (el `scon4-core` de hoy) no hay teclado
  ni atajos de teclado: solo mandos. Con la ventana del visor 2D (sección 4.3) o con la de aurora, sí.
- **Hyprland y el foco:** `SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS = 1`, configurable (en Dolphin hizo falta
  `Input.BackgroundInput=True`, ver `docs/oracles.md`).

### 2.3 API de gamepad y API de joystick en crudo
- **Gamepad** (`SDL_IsGamepad(id)`): mandos con mapeo, que puede venir de la base de datos de SDL, de su autodetección en
  evdev o de `SDL_GAMECONTROLLERCONFIG`. Los botones se nombran por **posición** (sur, este, oeste, norte), así que un
  mismo perfil vale para Xbox, 8BitDo o PlayStation.
- **Joystick en crudo** (`SDL_OpenJoystick`): para todo lo demás, y para lo que el usuario fuerce con `tipo = joystick`.
  - Botones por número (`b3`), hats (`h0.arriba`) y medios ejes (`a1-`), con umbral y respecto al reposo inicial
    (`SDL_GetJoystickAxisInitialState`: hay gatillos que reposan en −32768).
  - Muchos arcade sticks baratos (codificadores «DragonRise», 0079:0006…) dan la palanca como ejes −32768/0/32767 o como
    hat, y comparten VID:PID con otros aparatos. Si la base de datos de SDL les pone un mapeo equivocado, `tipo =
    joystick` lo evita.
  - Los sticks modernos con modo XInput o PC son gamepads, con la palanca en la cruceta (o en un stick, según el
    interruptor LS/DP/RS): el perfil la lleva a `stick.*`.
- **Duplicados de Steam:** con Steam abierto puede aparecer un «Steam Virtual Gamepad» (28de:11ff) además del mando real.
  Se comprueba en el tramo con el usuario. Si molesta, se usa `SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES`.

### 2.4 Conexión en caliente y varios jugadores
- `SDL_EVENT_JOYSTICK_ADDED/REMOVED` (y los de gamepad) abren o cierran el dispositivo y lo identifican: VID:PID, GUID,
  nombre y número de serie si lo hay (el 8BitDo da `ADE09D2539`). El perfil se busca en el orden
  `guid > dispositivo+jugador > dispositivo > nombre > tipo`.
- **Asignación a los puertos 1-4:** los `[jugador.N] dispositivo = …` del fichero mandan. Los puertos libres los toma el
  primer dispositivo sin asignar que pulse START (o A). La asignación es estado del port, no del juego.
- **Un mando que se desconecta en mitad de una partida:** el puerto sigue «conectado en reposo» (`err = 0`, sin
  botones) y el port se pausa con un aviso. Poner `err = -1`, como la consola, hace que HSD ponga a cero ese mando y
  cambia lo que ve el juego: en el rollback sería una entrada más que sincronizar. Es la decisión 6.
- Antes del primer frame (desde `PADInit`), los puertos con dispositivo asignado salen conectados en la fila. Los demás,
  con `err = -1`, como hace hoy `padgen.py` con `ports N`.

### 2.5 Valores analógicos
Medido con `sonda/padprobe puerta` (`sonda/puerta.txt`). Ajustes: zona muerta del 10 %, saturación del 95 % y puerta
octogonal de radio 101, que es la de Dolphin: `MAIN_STICK_GATE_RADIUS = 0,7937125 × 127 = 100,8`, «valores promediados
de varios mandos de GameCube auténticos», y `C_STICK_GATE_RADIUS = 0,7221375 → 92`.

| entrada | stickX, stickY | lo que ve el juego (/72) | inclinado (>69) |
|---|---|---|---|
| derecha entera | 101, 0 | 1,000 | sí |
| diagonal entera (círculo o esquina cuadrada) | 71, 71 | 0,982 | sí |
| 22,5° entera | 86, 36 | 0,990 | sí |
| 12 % a la derecha | 2, 0 | 0 | no |
| 30 % a la derecha | 24, 0 | 0,125 | no |
| 60 % a la derecha | 59, 0 | 0,611 | no |
| digital → / ↗ | 101, 0 / 71, 71 | 1,000 / 0,982 | sí |
| digital ← + → (SOCD neutro) | 0, 0 | 0 | no |

- Los 101 y los 71/71 son **exactamente** las cifras de las grabaciones de Dolphin (`0x65`, `0x9b`, `0x47` en
  `build/tdol/G4NJDA/play.tsv`) y de `padgen.py` (`FULL = 101`, `DIAG = 71`). No son «cosa del teclado»: es la puerta del
  mando emulado. Con el octágono, una partida jugada en el port y una grabada en Dolphin dan los mismos valores.
- **Zonas muertas por defecto: 5 %** (en el prototipo, 10 %). Se suman a la del juego: con un 10 %, el stick físico no
  hace nada hasta ~23 % (10 % + 85 % × 15/101); con un 5 %, hasta ~18 %. El 8BitDo no tiene deriva en reposo (los seis
  ejes leen 0 durante 1 s), así que un 5 % sobra.
- **Gatillos:** analógico = eje × 255 / 32767. L y R digitales pasado el `gatillo.click` (85 %) o con un botón asignado,
  y entonces el analógico vale 255, como Dolphin. Con el mínimo de 40 del juego, la parte baja del recorrido no cuenta.
- **A y B analógicos:** siempre 0, como Dolphin (en `play.tsv` nunca cambian).
- **SOCD** (entradas digitales a la vez: hitbox, teclado o la cruceta del mando): izquierda + derecha = neutro, y arriba
  + abajo = neutro. La alternativa es «gana la última». Una palanca de arcade no puede dar las dos a la vez.

### 2.6 Convivencia con aurora (F7)
- Se enlaza `aurora::core` (ventana, eventos, ImGui) y **no** `aurora::pad` (`cmake/aurora_pad.cmake` es una librería
  aparte). El `PADRead` del juego sigue siendo el del port.
- `aurora::core` abre él solo cada gamepad que se conecta y le pone un índice de jugador (`lib/input.cpp:add_controller`
  y las preferencias de puerto de `controller_ports.dat`). Que SDL abra un dispositivo dos veces no es un problema:
  lleva la cuenta. Lo que sí puede pasar es que los LED del mando muestren el jugador que pone aurora. Si molesta, el
  port vuelve a llamar a `SDL_SetGamepadPlayerIndex` después, o se aplica un parche pequeño en `patches/aurora/`.
- **Un único SDL3:** aurora fija la 3.4.10 (`cmake/AuroraDependencyVersions.cmake`) y el sistema tiene la 3.4.18 con
  `SDL3Config.cmake`. Se configura con `AURORA_SDL3_PROVIDER=system` para que el port y aurora usen la misma.
- Patrones de **Dusklight** (`src/dusk/ui/controller_config.cpp`, CC0) que se copian para el asistente:
  - esperar a que el mando esté en neutro y solo entonces armar la captura;
  - capturar la primera entrada que pase del 50 % (`PADGetNativeButtonPressed` / `PADGetNativeAxisPulled`);
  - pulsar otra vez la misma entrada la quita;
  - Esc del teclado quita la asignación.

  Lo que **no** se copia: guarda la configuración en JSON (`config.json`) y los mandos en los `.dat` binarios de aurora.
  Sus atajos son F2-F11 (`src/dusk/hotkeys.h`).

### 2.7 Vita (ADR 005)
SDL3 tiene port de Vita (joystick y renderer; `docs/README-vita.md` de SDL). La parte sin SDL (conversión, perfiles,
fichero) es C puro. Los controles reasignables y el visor son «de escritorio» en la ADR 005, así que en la Vita basta con
un perfil fijo de sus botones.

## 3. Controles reasignables

### 3.1 Modelo
- **Perfil = dispositivo → mando de GameCube.** Tiene un identificador (VID:PID, GUID o nombre), un tipo (`gamepad`,
  `joystick` o `teclado`), las asignaciones y los ajustes analógicos. Un jugador puede elegir otro perfil para el mismo
  dispositivo (`[jugador.2] perfil = …`), o un perfil puede llevar `jugador = 2` (por ejemplo, dos 8BitDo con
  distribuciones distintas).
- **Destinos:** los 12 botones de GameCube, el stick y el stick C (analógicos enteros o sus cuatro direcciones
  digitales), y L y R analógicos.
- **Entradas:** gamepad por posición, joystick en crudo (botón, hat o medio eje) y tecla. Con `|` se combinan varias: el
  stick principal = stick izquierdo **o** cruceta (como el `GCPadNew.ini` del usuario: `` `Left Y+` | `Pad N` ``).
  - Si hay alguna dirección digital pulsada, se usa el vector digital (con SOCD) y la puerta.
  - Si no, el analógico.

### 3.2 Fichero: `~/.config/scon4/mandos.ini`
- **Formato propuesto:** INI propio (`[sección]`, `[perfil "nombre"]` al estilo de git config, `clave = valor`, `#`
  para comentarios), con una gramática de entradas propia. El ejemplo completo y comentado está en
  **`build/t574/mando/mandos.ini`**. Lleva el perfil del 8BitDo (XInput) traducido de su `GCPadNew.ini` (A = sur,
  B = oeste, X = este, Y = norte, Z = RB, L = LT | LB, R = RT, START; stick = izquierdo | cruceta; C = derecho), un
  arcade stick de ejemplo en crudo, el teclado por defecto, `[atajos]` y `[jugador.N]`.
- **Ruta:** `$XDG_CONFIG_HOME/scon4/` en Linux (la ADR dice «directorio de configuración»; ojo, `SDL_GetPrefPath` daría
  `~/.local/share`), `%APPDATA%\scon4\` en Windows, `ux0:data/scon4/` en la Vita. `SCON4_CONFIG_DIR` la cambia (para los
  tests).
- **Por qué INI y no TOML ni JSON:**
  - el parser son ~150 líneas de C sin dependencias (también para la Vita);
  - el usuario ya conoce el estilo de Dolphin;
  - la parte difícil (la gramática de entradas) es nuestra de todas formas.

  TOML con `tomlc17` (MIT, un fichero) es la alternativa si se quieren tablas anidadas (decisión 1).
- **Escritura:** el asistente reescribe solo la sección del perfil que asigna y conserva los comentarios del resto
  (se reescribe línea a línea, no se vuelca la estructura).
- **Errores:** si una línea no se entiende, se dice la línea y el fichero, se ignora esa asignación y el port sigue con
  las demás. Un dispositivo sin perfil y sin mapeo de gamepad avisa: «arcade stick sin perfil: `scon4-mando asignar`».

### 3.3 Asistente de asignación
- **Antes de la imagen (recomendado), en terminal:** `scon4-mando`, un programa pequeño que enlaza solo SDL3 y el módulo
  de entrada, sin la ISO ni el juego. Tiene cuatro órdenes:
  - `lista`: dispositivos, GUID, tipo y mapeo;
  - `ver`: eventos en crudo y estado en unidades de GameCube, con lo que ve el juego (normalizado y «inclinado»): es la
    presentación de la entrada en terminal;
  - `asignar`: «pulsa A…», paso a paso, y se salta un paso con tiempo agotado o con Intro;
  - `probar`: el perfil del fichero en vivo.

  El prototipo es `sonda/padprobe` (órdenes `lista`, `ver`, `asignar`, `puerta` y `virtual`). Sirve para probar
  mandos con el usuario en cuanto se quiera, antes de F7.
- **Con imagen (F7), en pantalla:** la misma máquina de estados (neutro → armado → primera entrada → siguiente), dibujada
  con ImGui. Se abre con un atajo y pausa el juego (pausa del port, sección 4.5), así que no queda ninguna fila «a medias»
  en la grabación.

### 3.4 8BitDo Ultimate 2 y arcade stick
- **Modo XInput (Home+X, 2dc8:310b), probado hoy** con `padprobe lista`:
  - «8BitDo Ultimate 2 Wireless Controller», `/dev/input/event23`, GUID `0300f6b6c82d00000b31000014010000`;
  - gamepad «standard» con mapeo automático de Linux (`a:b0,b:b1,x:b2,y:b3,…,lefttrigger:a2,righttrigger:a5,dpup:h0.1…`);
  - 6 ejes, 11 botones y 1 hat; reposo 0 en todos los ejes (los gatillos reposan en −32768 en crudo).

  Ojo: el GUID lleva una suma del nombre (`f6b6`), así que los perfiles se buscan **por VID:PID** y el GUID queda como
  desempate. Los botones traseros salen como un teclado y un ratón aparte (la memoria del 8BitDo: «crea js0 + un Keyboard
  y un Mouse»). Solo sirven como teclas, con ventana: buenos para los atajos del port.
- **Modo DInput (Home+B):** otro PID y otro mapeo. Se prueba con el usuario y sale otro perfil.
- **Modo 6013:** sin `js0` (hid-generic). SDL 3.4 trae un driver HIDAPI para 8BitDo (`SDL_HINT_JOYSTICK_HIDAPI_8BITDO`,
  «8Bitdo Ultimate 2 Wireless Controller» entre sus cadenas), y la regla de Steam da acceso a `hidraw` del VID 2dc8
  (`/usr/lib/udev/rules.d/60-steam-input.rules:224`). Puede que SDL lo abra también en ese modo. Está **sin probar**:
  se comprueba en el tramo con el usuario con `padprobe lista` en cada modo.
- **Arcade stick:** se desconoce el modelo. Hay dos casos: modo PC/XInput, que es gamepad (palanca → cruceta → `stick.*`
  en el perfil), o codificador genérico, que va en crudo con el asistente.

### 3.5 Atajos del port
Son acciones del port: no van al juego ni se graban. Por defecto, F1-F11 en el teclado y **Back como modificador** en
el mando (GameCube no tiene Back, así que está libre; casi todos los arcade sticks tienen Select o Back):

| acción | teclado | mando |
|---|---|---|
| pausa del port (congela el juego; no es el START del juego) | F1 | Back+Start (T7.4: toque de Back; ver mando-uso.md §4.4) |
| avance de un frame lógico | F2 | Back+RB |
| visor de cajas y esferas | F3 | Back+Norte |
| panel de frame data y estado | F4 | Back+Oeste |
| historial de entrada | F5 | Back+Este |
| grabar / parar (`SCON4_PAD_RECORD`) | F6 | Back+LB |
| volcado (RAM + fila de frame data del frame actual) | F7 | — |
| asistente de asignación | F8 | — |
| pantalla completa | F11 | — |

Mientras Back está pulsado, los botones de la combinación no se pasan al juego. Ojo con la combinación de reset del
propio juego: B+X+START durante 30 frames (`handle_controller_inputs`, máscara 0x1600). No se usa en ningún atajo.

## 4. Visor de entrenamiento

### 4.1 Qué datos hay ya
`port/src/os/framedata.c` (columnas en `tools/framedata/README.md`) lee, por luchador y frame, todo lo que pide la ADR
005:
- **Cajas de golpe:** cápsulas de barrido p0 (frame anterior) → p1 (actual), con radio y hueso, ya en coordenadas de
  mundo. `g_activo` y `g_aturd ≠ 0` = la caja golpea. También los temporizadores `g_espera`, `g_dur` y `g_fin`, y el
  daño, el aturdimiento, la guardia, el ángulo y la dirección.
- **Esferas de recepción:** centro y radio (las de tipo 8 son cápsulas), con el recuento de desactivadas
  (invulnerabilidad por hueso).
- **Estado:** acción pedida o en curso, `fa`, velocidad, hitstun y blockstun, `libre`, vida, guardia, chakra y la
  entrada interpretada del personaje (`ent`: direcciones ya en espejo, botones de golpe, guardia), que es la mejor fuente
  para el historial de entrada en notación numérica.

**Lo que falta** para cumplir la ADR:
- **proyectiles:** sus golpes salen marcados `*` en la tabla, pero sus cajas están en otros objetos (`apply_projectile_flags`) y el
  volcado solo recorre `GameCfg.chr[0..11]`;
- **agarres:** el tipo 0x1000 de +0x138 y `throw_check`, que mide distancias, no cajas. <!-- RKO (13/11/26 20:37) -->**Corregido en T7.23:** ni
  el 0x1000 (deja golpear a un rival «intocable») ni `throw_check` (aplica lo ya decidido): lo decide `is_throw_connected` (distancia XZ de
  huesos y ángulo; docs/f7/proyectiles-agarres.md §3).

Las dos cosas son investigación (tramo M8). GNT4 es 3D: x y z van de −79 a +79 en `kak_con.fd.tsv`.

### 4.2 Reglas del visor
- **Solo lectura**, con el mismo código que framedata.c. Hay que separar la lectura (`visor_data.c` → una estructura
  `VisorFrame`) de la salida (TSV, ventana 2D o ImGui), para que el TSV y el visor no puedan divergir.
- **Nunca se dibuja con las funciones GX del juego.** Los shims de `port/src/os/gx.c` escriben `__GXData` en la RAM de
  consola (es lo que «el juego relee»), y eso cambiaría el hash de `SCON4_PAD_LOG` y el estado del rollback. El visor
  dibuja en el host, en el backend (ImGui o SDL), después del frame del juego.
- **Cuándo se toma la instantánea.** Para que case con la imagen, se toma cuando se presenta el frame (copia del XFB o
  `VISetNextFrameBuffer`, punto de la parte de imagen). En el gancho del mando, la fila es «estado tras el frame N−1», que
  es lo correcto para el TSV y para la imagen que ya se ve.
- La comprobación de siempre: el hash de `SCON4_PAD_LOG` (columnas 6 y 7, con `SCON4_PAD_HEAP=1`) tiene que salir igual
  con y sin visor.

### 4.3 Antes de la imagen
- **Prototipo hecho:** `sonda/visor2d volcado.fd.tsv FRAME salida.png` dibuja con el renderizador por software de SDL3,
  sin ventana. Tiene una vista lateral sobre el eje P1→P2 con la altura, una vista cenital (x, z) y un panel con
  `SDL_RenderDebugText`. Los ejemplos son tres frames reales de `build/t568/rev-framedata/kak_con.fd.tsv`, un VS COM de
  Kakashi contra Neji:
  - `sonda/visor_2697.png`: el B (acción 160) de Neji con la caja ocupada pero aún sin golpear (naranja, `g_espera 2`);
  - `sonda/visor_2699.png`: la caja activa (roja) sobre las esferas de Kakashi, que ya está en hitstun 20;
  - `sonda/visor_2700.png`: el frame siguiente.
- **Siguiente paso (tramo M4):** la misma vista en una **ventana SDL3** (`SDL_CreateWindow` + `SDL_Renderer`) que lee la
  RAM en directo cada frame. También pinta el historial de entrada y acepta los atajos de teclado (con esa ventana sí hay
  teclado). Es C puro con SDL3: sin aurora, sin ImGui y sin depender de la parte de imagen. Con «guion y después vivo»,
  el usuario puede jugar el entrenamiento con su mando y ver las cajas antes de F7.
- **Tiempo real:** hoy el port corre todo lo rápido que puede (36 000 frames en ~47 s). Para jugar en vivo hace falta
  sincronizar el bucle ocioso con el reloj: dormir hasta el plazo de la siguiente alarma VI, a 59,94 Hz. Si la parte de
  imagen no lo trae ya, va en M2.

### 4.4 Con la imagen (F7)
- **ImGui de aurora** (recomendado en escritorio): `aurora_begin_frame()` abre el frame de ImGui y `aurora_end_frame()`
  lo pinta encima de GX (`lib/imgui.cpp`). En medio, una unidad en C++ (`visor_imgui.cpp`) dibuja en
  `ImGui::GetForegroundDrawList()`:
  - círculos y cápsulas proyectados con la cámara del combate;
  - los paneles de frame data, el historial de entrada y el asistente.
- **La cámara:** las vistas y la proyección del CObj del combate (`HSD_CObjGetCurrent`,
  `HSD_CObjGetViewingMtxPtrDirect`, `src/sysdolphin/baselib/jobj3.c`) en el momento en que se dibujan los luchadores. Se
  leen de la RAM o las anota la capa GX en su lado del host. Es lo único que el visor necesita de la parte de imagen.
- La alternativa, primitivas propias por el backend GX, sirve también para vitaGL pero obliga a tener una fuente de texto
  propia. La ADR 005 pone el visor como herramienta de escritorio, así que ImGui basta (decisión 4).
- **Capas activables por separado** (ADR 005):
  - cajas de golpe: rojo si golpean, naranja si solo están ocupadas;
  - esferas: color del jugador; gris si están desactivadas;
  - proyectiles y agarres (M8);
  - panel de estado y historial de entrada.

### 4.5 Pausa del port y avance de frame
Se pausa **dentro del gancho**, antes de consumir la fila. Mientras tanto, el bucle del host atiende eventos, vuelve a
presentar la última imagen con el visor encima y espera a «seguir» o «avanzar». Con «avanzar», el gancho vuelve y se
ejecuta exactamente un frame lógico. El tiempo virtual no avanza (nada pasa por el bucle ocioso), así que el estado del
juego no se toca y el hash sale igual con y sin pausas.

Con imagen, aurora tiene que poder volver a presentar el último frame sin que el juego dibuje: hay que coordinarlo con la
parte de imagen. Para el visor 2D es trivial.

## 5. Pruebas
- **Sin el usuario:**
  - **Mando virtual de SDL3.** `padprobe virtual` crea un gamepad virtual y lo mueve con un guion: A, B+→, ↗ analógica,
    deriva del 6 %, cruceta ↗, LT a medias y al fondo, C↑, START y SOCD. Escribe las filas en formato `SCON4_PAD_REPLAY`
    (`sonda/virtual.tsv`) y comprueba `101,0` (OK). Las filas codifican igual que Dolphin: B+→ = `02006500`, diagonal =
    `00004747`, L = `00400000` + `0000ff00`.
  - **En el repo (M2):** un test con el mando virtual, siguiendo esta cadena:
    1. guion `.pad`;
    2. mando virtual;
    3. fuente `vivo`;
    4. `SCON4_PAD_RECORD`;
    5. `SCON4_PAD_REPLAY` de lo grabado;
    6. hashes de `SCON4_PAD_LOG` idénticos frame a frame.

    Además, tests unitarios de la conversión y del parser INI (test_input).
- **Con el usuario delante:** los mandos de verdad (8BitDo en sus tres modos y el arcade stick), el asistente, las zonas
  muertas y la sensación de juego, el visor jugando y, con imagen, la latencia percibida. Ver los tramos M3, M5 y M7.

## 6. Tramos propuestos (parte mando y visor de F7)

| tramo | horas | contenido | ¿usuario delante? |
|---|---|---|---|
| **M1** · módulo de entrada sin SDL | 2 – 2,5 h | `port/src/input/` en C: `GcPad`; conversión (zona muerta, saturación, puerta octogonal, SOCD, gatillos); modelo de perfiles; parser y escritor del INI. Tests unitarios (`test_input`, con la tabla de `puerta.txt` como oráculo). Refactor de `pad.c` en fuentes y sumideros, sin cambiar el comportamiento: todos los tests de ctest y la ejecución larga idénticos. `SCON4_PAD_RECORD`, con la prueba «reproducir → grabar → reproducir lo grabado = mismo hash» | no |
| **M2** · SDL3 en el port | 2 – 3 h | `find_package(SDL3 3.2 CONFIG)` y la opción `SCON4_SDL` (los tests sin SDL siguen igual); `input_sdl.c`: fuente `vivo` en el gancho (`SCON4_PAD_LIVE=1`), conexión en caliente, puertos (fijos o START), vibración, «guion y después vivo», sondeo de eventos en el bucle ocioso; ritmo de 59,94 Hz con el reloj si no lo trae la parte de imagen; test de integración con el mando virtual (cadena de la sección 5) | no |
| **M3** · probar mandos | 1,5 – 2 h | `scon4-mando` (`lista`, `ver`, `asignar`, `probar`) a partir de `padprobe`. Sesión: 8BitDo en XInput, DInput y 6013; arcade stick; perfiles reales en `mandos.ini`; zonas muertas; SOCD; Steam abierto o cerrado. Partida a ciegas: `entreno.pad` hasta el combate y después en vivo (PAD-ESCENA y volcado de frame data para comprobar que el personaje responde) | **sí** |
| **M4** · visor 2D en directo | 2 – 3 h | `visor_data.c` (lectura compartida con framedata.c, que pasa a usarla: el TSV no cambia byte a byte); ventana `SDL_Renderer` (lateral, cenital, panel, historial de entrada con `ent`); atajos de teclado; pausa y avance en el gancho. Comprobación: hash igual con y sin visor (`SCON4_PAD_HEAP=1`) | no (al final, opcional) |
| **M5** · probar el visor | 1 – 1,5 h | El entrenamiento con P1 en vivo y el muñeco: cajas y esferas, frame data en directo frente a la tabla del manual, pausa y avance, atajos del mando (Back+…), grabar y reproducir una partida en vivo | **sí** |
| **M6** · visor y asistente sobre la imagen | 2 – 3 h | (después del primer combate con aurora) `visor_imgui.cpp`: proyección con el CObj del combate, instantánea en la presentación, capas activables, paneles; asistente en pantalla con ImGui; volver a presentar el último frame durante la pausa (con la parte de imagen) | no |
| **M7** · validación con imagen | 1 – 1,5 h | Mandos, asistente en pantalla, visor encima del combate (que las cajas casen con los golpes que se ven) y latencia percibida frente a Dolphin | **sí** |
| **M8** · proyectiles y agarres (opcional; **hecho en T7.23**) | 2 – 3 h | Dónde viven las cajas de los proyectiles (`apply_projectile_flags`, objetos de efecto) y la distancia de agarre (`throw_check`); el volcado y el visor los incluyen; arranque, activos y recuperación calculados al vuelo, como framedata.py | no |

Total: **~14 – 20 h**. M1, M2 y M4 no dependen de la imagen y se pueden hacer antes que ella o a la vez. M6 y M7
necesitan el primer frame con aurora.

## 7. Riesgos
- **Teclado sin ventana:** no existe en SDL. Antes de M4 solo hay mandos, y los atajos en terminal irían por stdin.
- **aurora::core abre los gamepads y pone el índice de jugador:** solo afecta a los LED. Se corrige después o con un
  parche pequeño.
- **Codificadores de arcade con un mapeo de SDL equivocado** (choque de VID:PID): `tipo = joystick`.
- **8BitDo en modo 6013:** puede que no lo abra SDL. Entonces se queda en XInput, que funciona hoy.
- **Steam Virtual Gamepad duplicado:** `SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES`.
- **Romper el determinismo:**
  - leer SDL en `PADRead` (no se hace);
  - dibujar con la GX del juego (no se hace);
  - pausar fuera del gancho (no se hace).

  En cada tramo se comprueba el hash con y sin la novedad.
- **Pausa y nueva presentación del último frame con aurora:** depende de cómo se integre la imagen (M6).
- **Doble zona muerta** (la del port y la del juego): con un 5 % por defecto se nota poco; se ajusta en M3.

## 8. Fuentes
- Repo: `port/src/os/pad.c`, `port/src/os/framedata.c`, `port/src/os/vi.c`, `port/src/os/gos.c` (bucle ocioso),
  `port/include/coro.h`, `port/CMakeLists.txt`, `src/sysdolphin/baselib/controller.c` y `controller3.c`,
  `src/game/pad.c`, `src/game/pad0.c`, `src/game/code_80042c40.c`, `src/game/chr_phys.c` (`fn_80042554`),
  `src/game/code_80042de8.c:2170`, `docs/oracles.md`, `tools/pad/README.md`, `tools/tdol/padlog.py`,
  `tools/pad/padgen.py`, `tools/framedata/README.md`, `docs/adr/005-objetivos-y-plataformas.md`.
- Datos: `orig/G4NJDA/sys/main.dol` y `orig/SG4JDA/sys/main.dol` (`lbl_802062C8`, `lbl_802062E8`, floats
  0x80277DC8-0x80277E18), `build/tdol/G4NJDA/play.tsv`, `build/t571/entrada/ctx/entreno.fix.c.frames`,
  `build/t568/rev-framedata/kak_con.fd.tsv`.
- Usuario: `tu GCPadNew.ini de Dolphin`, `Dolphin.ini` y `README.md` (solo leídos); memoria
  `8bitdo-ultimate2-controller.md`.
- aurora (`~/Projects/scon4-mirrors/aurora.git` en 08122911, clonado en `build/t574/mando/aurora`):
  - `include/dolphin/pad.h`, `lib/dolphin/pad/pad.cpp`, `lib/input.cpp`;
  - `lib/window.cpp` (`process_event`), `include/aurora/event.h`, `include/aurora/aurora.h`, `lib/imgui.cpp`;
  - `cmake/aurora_pad.cmake`, `cmake/AuroraDependencyVersions.cmake`.
- Dusklight (`dusklight.git` en b245c6be, clonado en `build/t574/mando/dusklight`, CC0): `src/dusk/ui/controller_config.cpp`,
  `src/dusk/action_bindings.h`, `src/dusk/hotkeys.h`, `src/dusk/config.cpp`.
- SDL 3.4.18 del sistema: `/usr/include/SDL3/SDL_gamepad.h`, `SDL_joystick.h`, `SDL_hints.h`
  (`SDL_HINT_JOYSTICK_HIDAPI_8BITDO`, `SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS`,
  `SDL_HINT_JOYSTICK_ARCADESTICK_DEVICES`, `SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES`), `SDL_render.h`
  (`SDL_RenderDebugText`), `/usr/lib/cmake/SDL3/SDL3Config.cmake`; `/usr/lib/udev/rules.d/60-steam-input.rules`.
- Web:
  - Dolphin, `Source/Core/Core/HW/GCPadEmu.h`
    (https://raw.githubusercontent.com/dolphin-emu/dolphin/master/Source/Core/Core/HW/GCPadEmu.h): puertas 0,7937125 y
    0,7221375;
  - SDL, `docs/README-vita.md` (https://raw.githubusercontent.com/libsdl-org/SDL/main/docs/README-vita.md).
- Pruebas de este tramo: `build/t574/mando/sonda/` (`padprobe.c`, `visor2d.c`, `lista.txt`, `puerta.txt`,
  `virtual.tsv`, `visor_2697.png`, `visor_2699.png`, `visor_2700.png`). Se compilan con
  `nice -n 10 gcc -std=c11 -D_DEFAULT_SOURCE -O1 -o padprobe padprobe.c $(pkg-config --cflags --libs sdl3) -lm` (igual
  `visor2d`).

## 7. Hecho en T7.11 (24/10/26): el visor 2D en directo
<!-- RKO (24/10/26 21:41) — T7.11 -->
- **La lectura, separada de la salida** (§4.2): `visor_leer` (`port/src/os/visor_data.c`, contrato `include/os/visor_data.h`) lee lo
  que leía framedata.c y deja un `VisorFrame`; framedata.c solo formatea (TSV igual byte a byte que antes). ~2 µs por frame.
- **Frame data en vivo** (`port/src/os/visor_fd.c`, contrato `include/os/visor_fd.h`): las reglas de `tools/framedata/framedata.py`
  aplicadas frame a frame (lo que framedata.py mira «hacia delante» se resuelve esperando, con el movimiento «en curso» mientras), y la
  notación numérica desde la entrada interpretada (`ent`). Mismas cifras que framedata.py en todos los movimientos comparados. ~0,2 µs
  por frame.
- **La ventana** (`port/src/visor/visor2d.{h,c}`, `--visor`): §4.3 hecho, con las capas, la pausa y el avance de §4.5 y capturas por
  lotes. Uso en mando-uso.md §5.1. Instantánea en el gancho del mando antes de consumir la fila. SDL3 en Wayland carga Mesa/libLLVM aunque
  se use el renderizador por software: scon4-core enlaza siempre el mapa de símbolos que deja local `srand`.
- **Revisión** (<!-- RKO (24/10/26 22:18) -->): en los 21 escenarios, el juego idéntico sin visor frente a HEAD y con y sin `--visor` (las 7 columnas
  de SCON4_PAD_LOG, PAD-ESCENA, UNIMPL); cada F2 avanza exactamente un frame lógico; el TSV de frame data igual byte a byte en 18
  volcados más; 0 choques de símbolos con las 103 bibliotecas que carga SDL; las capturas cuadran con el TSV del mismo frame. Arreglado:
  la frame data en vivo cerraba antes de tiempo el movimiento más viejo en combos de más de 8 ataques que golpean (VFD_NMOV 8 → 32) y sus
  pruebas no cubrían los bordes de las reglas (7 casos nuevos; 7 de 9 mutantes detectados).
- **Abierto:** `--visor` con `--ventana` (los eventos de SDL no se filtran por ventana: cerrar o pulsar teclas en una actúa en la otra);
  colores de los acompañantes por `hueco & 3`; el panel dice «caja: espera 0 dur 0 ocupada» en reposo; adelante+atrás a la vez sale como
  «3/7/b» en hexadecimal en la notación de visor_fd; esferas desactivadas en gris; `--visor` sin pantalla sale con rc 1 sin sugerir las
  capturas sin ventana; las esquivas «e1/e2» (qué bit es L y cuál R); framedata.py no reinicia entre combates de un mismo volcado.

## 8. Hecho en T7.12 (25/10/26, con el usuario): el visor jugando y un barrido de técnicas de chakra
<!-- RKO (25/10/26 09:09) — T7.12 -->
- **El usuario jugó** el entrenamiento y un VS con su 8BitDo, `--mando --visor` (Ino, Temari, Itachi, Kabuto): «aparecen los datos
  que me interesan»; el diseño legible y con contraste, cuando haya imagen (las preferencias de los menús de entrenamiento, también
  entonces: T7.21).
- **«El control cambia de lado» tras una técnica de chakra: era el visor.** Con su partida reproducida y pintada con dffview: el
  teletransporte de Itachi lo deja a la derecha de la pantalla (la cámara no gira) y «hacia el rival» pasa a ser el otro lado del stick,
  como en el juego; la vista lateral del visor seguía la línea P1→P2 y lo pintaba siempre a la izquierda. Ahora el eje conserva el
  sentido del frame anterior (como la cámara).
- **Temari se quedaba congelada al acabar su técnica de chakra** (cuando 5X no conecta): la técnica final 403 llamaba a
  `fn_801326DC`, sin C porque ningún escenario la alcanzaba; el stub devuelve NULL y la VM repetía la instrucción para siempre.
  Portada (ppcdiff 2000 casos, 0 DISTINTOS); comprobada con guiones y en las partidas del propio usuario.
- **Barrido, a petición del usuario** («simula todas las técnicas de chakra de cada personaje»): fd_todos.sh con los 20 personajes de
  G4NJDA y los 38 de SCON4 (fd_golpe/bloqueo/aire: 5X, 2X, 6X, 4X y sus finales, conectando, bloqueadas y al aire; 174 pasadas) y
  pasadas nuevas de técnicas en el aire (`tools/pad/fd_jx*.pad`: j.X, ↑X y j.X tarde pegado al muñeco y al aire; 116 pasadas). Resultado:
  **3 personajes se congelan igual** (Hinata en las dos versiones, `fn_8011BB64`; Anko, `fn_80145AE8`; Tsunade, `fn_80133184`, en la
  acción 291) y **24 funciones del juego sin portar** que solo alcanzan las técnicas de chakra: fn_800716A4 (Sarutobi), show_character_
  specific_gfx y _2_gfx (Kabuto, Kisame), fn_8011BB64 (Hinata), fn_80122298 y fn_801228BC (Karasu), fn_80125C70 y fn_80127C08 (Lee,
  Orochimaru, Tenten), fn_801273F0 (Lee), fn_80129424 (Sarutobi), fn_80132574 (Temari), fn_80133184 (Tsunade), fn_80133AFC (Kiba,
  Akamaru), fn_80133F34 y fn_8013441C (Gaara), fn_801393F8 (Jiraiya), fn_8013ABE4 (Sasuke con el sello), fn_8013BC0C (Sasuke, j.X),
  fn_8013E444 (Sarutobi), fn_80142B20 (Temari, j.X), fn_80145AE8 y fn_80145BB0 (Anko), fn_801571C4 (Kidōmaru), fn_80161AF8 (Kisame,
  Zabuza). Resúmenes en build/t712/barrido/ (resumen_principal.txt, resumen_jx.txt). Los 21 escenarios no las alcanzaban: hacen falta
  escenarios por personaje y técnica (estos guiones) para cerrar la frontera.
- **El historial de entrada:** L del mando = bit 0x800 y R = 0x1000 (cruzando los botones crudos de las partidas del usuario con `ent`:
  cientos de frames sin excepción); se pintan como L y R.
- `tools/jugar.sh` (el lanzador de las partidas con el visor; todo en build/partidas/) y arreglos pequeños del visor: acompañantes en
  gris, «caja: -» en reposo, la carpeta de capturas se crea sola y, sin pantalla, explica cómo sacar PNG sin ventana.
- **«Se ralentiza al golpear o agarrar» (comentario del usuario): es el parón del propio juego** (hitstop). En sus partidas, en cada
  golpe la acción de los dos luchadores se congela 1-4 frames (29 en los golpes fuertes; 42-95 en las técnicas finales y algunos
  agarres); `vel` no cambia, así que el parón va por otro lado. El port no va lento: 1,3 ms por frame de media sin visor y 1,8 ms con
  él (presupuesto 16,7 ms); los picos y el p99, en T7.20. Idea para nuestro entrenamiento: enseñar el parón en el panel.
- **Los kunais (proyectiles) no tienen caja visible** (comentario del usuario): sus cajas están en objetos aparte y VisorFrame solo lee
  GameCfg.chr[]; es la parte de proyectiles y agarres del visor (§4.1, M8; T7.23 en la ADR 006).

## 9. Hecho en T5.75 (28/10/26): las funciones del barrido, portadas
<!-- RKO (28/10/26 21:25) — T5.75 -->
- **Las 24 funciones del §8 tienen C del port** y, con ellas, las que aparecieron al portarlas: 57 en total (detalle en
  docs/progress.md, fila T5.75). **Ya no se congela nadie:** Hinata, Anko y Tsunade acaban la técnica final (289 → 403 → 1) y devuelven
  el control.
- **El mismo barrido otra vez** (290 pasadas: 58 personajes, las dos versiones, fd_* y fd_jx*; build/t575/rev/barrido.sh, 37 min con
  JOBS = 3): **0 funciones del juego sin portar y 0 tramos sin control.** Cambian 19 tablas de frame data, todas porque las técnicas ya
  acaban, conectan o siguen (comparación en build/t575/rev/cmp_tablas.txt); las de Lee, Orochimaru, Tenten, Karasu, Akamaru y Kabuto no
  cambian (lo suyo es efecto o dibujo).
- Quedan sin C 616 funciones del juego que este barrido no alcanza: el inventario es T5.76.
