<!-- RKO (22/10/26 20:38) — T7.3: el mando en el port (módulo de entrada, SDL3, mandos.ini y asistente), para el usuario -->
<!-- RKO (23/10/26 16:21) — T7.4: probado con el 8BitDo y el Qanba Obsidian del usuario; pausa = toque de Back, mandos que
     vuelven (SDL_PumpEvents), espera de START (acorde) y resultados en el §10 -->
# El mando en el port (T7.3, probado en T7.4)

Desde T7.3, `scon4-core` puede leer los mandos del PC en directo con SDL3 (la fuente «vivo»), grabar lo que se juega y
reproducirlo, y hay un asistente en terminal, `scon4-mando`, para ver los mandos y asignar los botones en `mandos.ini`.
Todavía no hay imagen: se juega «a ciegas» (los menús con un guion y después el mando, o mirando la salida del port). Lo que
hay que probar con el mando en la mano está en el §7 (tramo T7.4).

Las decisiones vienen de la ADR 006 (puntos 9-14) y la investigación de `docs/f7/mando.md`.

## 1. Compilar

```
cd port
cmake --preset linux-gcc                 # con SDL3 (por defecto)
cmake --build --preset linux-gcc
```

- **`linux-gcc` lleva SDL3** (opción de CMake `SCON4_SDL=ON`, el SDL3 3.4.18 del sistema). Deja dos binarios en
  `build/port-linux-gcc/`: `scon4-core` (el port, con la fuente «vivo») y `scon4-mando` (el asistente).
- **`linux-gcc-sin-sdl`** (o `-DSCON4_SDL=OFF`): el port de antes, sin SDL en ningún binario y sin `scon4-mando`. Pasa los
  45 tests de antes más `entrada` (el módulo sin SDL). `--mando` y `SCON4_PAD_LIVE` dan error en ese binario.
- `linux-gcc-ventana` también lleva SDL3 (aurora ya lo usa).

**Por qué SDL va en el preset por defecto.** Es una biblioteca del sistema pequeña (una `.so` de 4,7 MB), ya instalada y
la misma que usa aurora. El port de verdad necesita el mando y el binario de todos los días es el de `linux-gcc`. Sin
`--mando` ni `SCON4_PAD_LIVE`, SDL no se inicia, el port no cambia (comprobado frente a HEAD con los hashes, el informe de
UNIMPL y la salida, §8) y los 45 tests siguen igual. Los tests nuevos que necesitan SDL no abren mandos reales: usan
mandos virtuales de SDL. Como en T7.2, se comprobó que ningún símbolo que exporta `scon4-core` (con `-rdynamic`) choca con
lo que importan las bibliotecas que carga SDL (`libSDL3`, `libudev`, `libdbus-1`, `libusb-1.0`, `libsystemd`, `libgcc_s`),
así que no hace falta un mapa de símbolos como el de la ventana.

## 2. Ver qué mandos ve SDL

```
build/port-linux-gcc/scon4-mando lista          # dispositivos, datos y ejes en reposo (1 s)
build/port-linux-gcc/scon4-mando ver 30         # 30 s mirando lo que llega (Ctrl-C para salir antes)
```
(`scon4-core mando lista` es lo mismo.)

- **`lista`** da por dispositivo: nombre, VID:PID, GUID, número de serie, si SDL lo abre como **gamepad** (con mapeo:
  botones por posición) o solo **en crudo** (botones por número), el mapeo, cuántos ejes, botones y hats tiene, el ruido
  de cada eje en reposo, el perfil de `mandos.ini` que le toca y cómo lo vería el juego ahora mismo.
- **`ver`** escribe una línea cada vez que algo cambia: a la izquierda, lo crudo (`b3`, `h0=1`, `a2=32767`); a la derecha,
  el mando de GameCube que saldría con su perfil (`GC A stick 101,0 (juego 1.00 inclinado) C 0,0 L 0 R 0`). «juego» es
  lo que hace el juego con el stick (normalizado /72) e «inclinado» el umbral de 69 de `handle_stick_movement`. Si se
  pulsa un atajo (Back+Start…), sale `[atajo pausa]`. También se ven las conexiones y desconexiones.

**Visto hoy (22/10/26), sin tocar nada:** el 8BitDo estaba conectado en modo `2dc8:6013` («8BitDo Ultimate 2», solo
`hidraw`) y **SDL 3.4.18 no lo ve: 0 dispositivos**, aunque el `hidraw` tiene permiso de lectura (regla de Steam,
`60-steam-input.rules`) y SDL busca los HID por udev. Es el riesgo que apuntaba T5.74: en ese modo no hay mando para el
port. En modo XInput (`2dc8:310b`), T5.74 lo vio como gamepad «standard» con 6 ejes, 11 botones y 1 hat.

**Visto en T7.4 (23/10/26):** con el receptor USB, el 8BitDo **siempre** acaba en XInput (`2dc8:310b`), tanto con Home+X
como con Home+B: el `2dc8:6013` es el receptor solo, durante los 2-10 s que tarda en emparejarse, y luego se reconecta como
310b. El Qanba Obsidian sale como «Xbox 360 Controller» (`045e:028e`, serie `04F1B2D`), gamepad «xbox360», con la palanca
como cruceta. Resultados completos en el §10.

## 3. Asignar los botones: `scon4-mando asignar`

```
build/port-linux-gcc/scon4-mando asignar                       # escribe en ~/.config/scon4/mandos.ini
build/port-linux-gcc/scon4-mando asignar --perfil "8BitDo XInput" --jugador 1
build/port-linux-gcc/scon4-mando asignar --crudo                # arcade stick: botones por número aunque SDL lo vea como gamepad
```

1. Si hay más de un mando, pide que se pulse un botón del que se quiere asignar (o `--mando N`, el número de `lista`).
   Si SDL no ve ninguno (el 8BitDo en modo 6013, por ejemplo), lo dice y sale: hay que conectarlo y volver a lanzarlo.
2. Va paso a paso: **A, B, X, Y, Z, L, R, START**, las cuatro direcciones del **stick** y las cuatro del **stick C**.
   En cada paso espera a que todo esté suelto y coge la primera entrada que pase de la mitad. Si no se pulsa nada en 8 s
   (`--paso S`) o se pulsa **Intro** en la terminal, ese paso se queda sin asignar. Si una entrada ya estaba asignada a
   otro destino, lo avisa.
3. Con un gamepad, si las cuatro direcciones del stick son las del stick izquierdo, se guarda como `stick = izq`
   (analógico, con la puerta de Dolphin) y la cruceta del mando también mueve el stick, como en el `GCPadNew.ini` de
   Dolphin. Lo mismo con el C (`c = der`). Si L o R son los gatillos, también se asigna su analógico.
4. Escribe **solo la sección de ese perfil** (`[perfil "NOMBRE"]`) y, con `--jugador N`, la de `[jugador.N]`. El resto del
   fichero, con sus comentarios, se queda igual (se escribe a `mandos.ini.tmp` y se renombra). Si el fichero no existe, lo
   crea, con su carpeta.
5. Lo vuelve a leer y comprueba que sale el mismo perfil y sin errores.

`--fichero RUTA` cambia el fichero (también `SCON4_MANDOS`).

## 4. `mandos.ini`

**Dónde:** `--mandos RUTA` en `scon4-core` (o `--fichero` en `scon4-mando`); si no, `SCON4_MANDOS=RUTA`; si no,
`$XDG_CONFIG_HOME/scon4/mandos.ini` o `~/.config/scon4/mandos.ini`. Si no existe, valen los perfiles de serie (§4.5). El
port nunca lo crea: solo el asistente.

**Formato:** INI propio. `[sección]`, `clave = valor` y `#` para comentarios (al principio de la línea o tras un
espacio, y fuera de comillas: `[perfil "Pad #2"]` es un nombre). Una línea que no se entiende se dice con su número
(`mandos.ini:12: …`), se ignora y lo demás sigue valiendo.

### 4.1 Secciones

| sección | qué lleva |
|---|---|
| `[general]` | `socd = neutro \| ultimo` · `puerta = octogono \| circulo` · `vibracion = si \| no` · `entrada_en_segundo_plano = si \| no` · `pausa_al_desconectar = si \| no` · `carpeta_grabaciones = RUTA` (atajo «grabar») · `acorde = 0-10` (T7.4: frames que un START nuevo espera a Back si hay un atajo `back+start`; 3 de serie) |
| `[atajos]` | `ACCIÓN = ENTRADA \| MOD+ENTRADA …` (§4.4) |
| `[perfil "NOMBRE"]` | a qué dispositivo se aplica (`dispositivo`, `guid`, `nombre`, `serie`, `tipo`, `jugador`), las asignaciones y los ajustes |
| `[jugador.N]` (N = 1-4) | `dispositivo = VVVV:PPPP` (o `guid`, `nombre`, `serie`, `dispositivo = teclado`): ese mando va siempre a ese puerto · `perfil = "NOMBRE"`: el perfil que usa ese puerto |

### 4.2 Perfiles

| clave | valor |
|---|---|
| `dispositivo` | `VVVV:PPPP` (VID:PID en hexadecimal, lo que da `lista`) o `teclado` |
| `guid`, `serie` | los de `lista` (el GUID cambia con el nombre: mejor el VID:PID) |
| `nombre` | un trozo del nombre del dispositivo (sin mayúsculas) |
| `tipo` | `gamepad` (botones por posición), `joystick` (en crudo, **aunque SDL crea que es un gamepad**: para codificadores de arcade con un mapeo equivocado) o `teclado` |
| `jugador` | 1-4: el perfil solo vale en ese puerto (dos mandos iguales con distribuciones distintas) |
| `zona_muerta`, `saturacion` | stick: zona muerta radial (5 %) y a partir de dónde cuenta como a fondo (95 %) |
| `c.zona_muerta`, `c.saturacion` | lo mismo para el stick C |
| `gatillo.click` | L/R digitales cuando el gatillo pasa de aquí (85 %) |
| `umbral` | un medio eje usado como botón se activa a partir de aquí (50 %) |
| `socd`, `puerta` | como en `[general]`, solo para este perfil |

Los porcentajes se escriben `5%`, `0,05` o `0.05`.

**Qué perfil le toca a un dispositivo**, de más a menos fuerte: el `perfil` de su `[jugador.N]`; `guid`;
`dispositivo` (+ `jugador`); `dispositivo`; `nombre`; un perfil sin dispositivo de su mismo `tipo` (genérico); el de
serie. Un joystick en crudo sin perfil no se puede usar: el port avisa (`… no tiene perfil: crea uno con scon4-mando asignar`).

### 4.3 Asignaciones: `DESTINO = ENTRADA | ENTRADA …`

**Destinos** (el mando de GameCube que ve el juego):

| destino | qué es |
|---|---|
| `A B X Y Z L R START` | botones (L y R digitales ponen además el gatillo analógico a 255, como Dolphin) |
| `stick` / `c` | stick / stick C enteros (analógicos): `izq`, `der` o ejes en crudo `aX,aY` (`~` invierte: `a0,a1~`) |
| `stick.arriba` `.abajo` `.izquierda` `.derecha` | las direcciones digitales del stick (cruceta, palanca, teclas…) |
| `c.arriba` … `c.derecha` | lo mismo para el stick C |
| `cruceta.arriba` … `cruceta.derecha` | la cruceta de GameCube (en SCON4 mueve al personaje; en GNT4 no) |
| `L.analogico`, `R.analogico` | gatillos analógicos: `lt`, `rt`, un eje en crudo entero `a2` (del reposo al máximo) o medio eje `a2+` |

**Entradas:**

| tipo | nombres |
|---|---|
| gamepad (por **posición**, no por la letra impresa) | `sur este oeste norte` · `lb rb lt rt` · `l3 r3` · `back start guide` · `cruceta.arriba` … · `izq.arriba` … `der.derecha` (medio eje del stick) · `izq` / `der` (stick entero) · `pala1`…`pala4` · `misc1`…`misc6` · `touchpad` |
| joystick en crudo | `b0`…`b63` (botón) · `h0.arriba` `h0.abajo` `h0.izquierda` `h0.derecha` (hat) · `a0+` `a0-` (medio eje, respecto al reposo) · `a2` (eje entero, para gatillos) · `a0,a1` (stick) |
| teclado (**solo con ventana**) | `tecla:J`, `tecla:Return`, `tecla:F1`, `tecla:Up`… (nombres de SDL, con `_` en vez de espacio) |

Con `|` vale cualquiera: `L = lt | lb`. **El stick:** si hay alguna dirección digital pulsada, manda el vector digital,
y si no, el analógico. Las direcciones digitales van por la misma puerta: → = 101,0 y ↗ = 71,71, las cifras de Dolphin y de
`padgen.py`. **SOCD** (dos direcciones opuestas a la vez, hitbox o cruceta): `neutro` (← + → = nada) o `ultimo` (gana la
última que se pulsó).

**Sin ventana no hay teclado.** SDL solo da teclas a una ventana con foco. El `scon4-core` de hoy no abre ninguna (salvo
`--ventana`, que es la de aurora), así que los perfiles de teclado y los atajos F1-F11 no hacen nada hasta que haya
ventana (con `--ventana` se leen del teclado de esa ventana, pero eso aún no se ha probado).

### 4.4 Atajos del port

No van al juego ni se graban. **Back es el modificador en el mando** (GameCube no tiene Back). Mientras Back está
pulsado, los botones de sus combinaciones no llegan al juego: Back+RB no es Z, es un frame más.

<!-- RKO (12/11/26 21:10) — T7.21b -->**Desde T7.21b, con la ventana del juego, el toque de Back abre el MENÚ de entrenamiento** (pausa + menú; otro toque lo
cierra y el juego sigue) y la pausa sola es F1. Sin la ventana (`--mando` solo o con el visor 2D) el toque de Back sigue siendo la
pausa, como se describe a continuación. **La pausa era un toque de Back** (desde T7.4; antes, Back+Start): se dispara **al soltar** Back, si mientras estuvo pulsado
no se activó otra combinación con Back ni se pulsó otro botón. Se escribe `toque:ENTRADA`. Con Back+Start, un Start pulsado
un poco antes que Back llegaba al juego y abría su pausa: «a la vez» llegó con 8-17 ms de adelanto y, pulsando Start un
pelín antes, con 117 y 200 ms. Si se vuelve a poner `pausa = back+start`, un START nuevo espera `acorde` frames (3 = 50 ms)
por si llega Back, y si llega no pasa al juego ni al soltar Back antes que Start; sin un atajo así, START no espera nunca.

**En la pausa, botones sueltos** (T7.4): `en_pausa:ENTRADA` vale solo con el port en pausa, sin modificador. De serie, **RB**
avanza un frame y **LB** guarda la partida (al momento, sin esperar al frame siguiente). En la pausa no llega nada al juego, y
el RB del avance se traga hasta soltarlo: el frame que avanza no lleva Z. Mantener RB no avanza más de un frame. Es para los
mandos que no pueden mantener Back con otro botón: el Qanba Obsidian del usuario lleva una placa RP2040 que usa Back+botón
para sus propios atajos.

| acción | de serie | qué hace hoy |
|---|---|---|
| `pausa` | `tecla:F1` | congela el port (no es el START del juego); otra vez para seguir. Hasta T7.21b, también `toque:back` |
| `menu` | `tecla:F10 \| en_pausa:start \| toque:back` | (T7.21b) pausa y abre el menú de entrenamiento en la pestaña Visor; la misma tecla (o toque) lo cierra y el juego sigue; B/Esc/F1 lo cierran dejando la pausa. Sin la ventana, es la pausa |
| `avance` | `tecla:F2 \| back+rb \| en_pausa:rb` | con la pausa puesta, un frame lógico y vuelve a la pausa |
| `grabar` | `tecla:F6 \| back+lb \| en_pausa:lb` | guarda la partida desde el arranque hasta aquí en `scon4-partida-FFFFFF.tsv` (en `carpeta_grabaciones` o la carpeta desde la que se lanza) |
| `visor` `datos` `entrada` | `F3` `F4` `F5` · `back+norte` `back+oeste` `back+este` | (T7.11) capas del visor 2D (`--visor`): cajas y esferas, panel de estado y frame data, historial de entrada; sin visor, un aviso |
| `volcado` | `F7` | (T7.11) PNG de la vista del visor (`scon4-visor-FFFFFF.png`) |
| `asignar` `pantalla` | `F8` `F11` | `asignar` (T7.21b): pausa y abre el menú en la pestaña Mandos (el asistente en pantalla); otra vez, lo cierra y sigue. `pantalla`: pantalla completa de la ventana del juego (T7.21a) |

La combinación de reinicio del juego (B+X+START 30 frames) no está en ningún atajo. Un atajo se quita dejándolo vacío
(`visor =`), se le quitan entradas escribiendo solo las que se quieren (`pausa = tecla:F1`) y se cambia a otra
combinación (`pausa = b8+b9` en un arcade stick).

### 4.5 Perfiles de serie (sin `mandos.ini`)

- **Gamepad** (el `GCPadNew.ini` de Dolphin del usuario): A = `sur`, B = `oeste`, X = `este`, Y = `norte`, Z = `rb`,
  L = `lt | lb`, R = `rt`, START = `start`; stick = `izq` y también la cruceta; C = `der`; gatillos analógicos `lt`/`rt`.
- **Teclado** (con ventana): WASD el stick, J U K I = A B X Y, L = Z, O/P = L/R, Intro = START, flechas = stick C.
- **Joystick en crudo:** ninguno (hay que asignarlo).

### 4.6 Ejemplo

```ini
# mandos.ini del port de SCON4 (docs/f7/mando-uso.md)
[general]
socd = neutro
puerta = octogono
vibracion = si
pausa_al_desconectar = si

[atajos]
pausa = tecla:F1 | toque:back
avance = tecla:F2 | back+rb

[perfil "8BitDo Ultimate 2 (XInput)"]   # Home+X: 2dc8:310b
dispositivo = 2dc8:310b
tipo = gamepad
A = sur
B = oeste
X = este
Y = norte
Z = rb
L = lt | lb
R = rt
START = start
stick = izq
stick.arriba = cruceta.arriba
stick.abajo = cruceta.abajo
stick.izquierda = cruceta.izquierda
stick.derecha = cruceta.derecha
c = der
L.analogico = lt
R.analogico = rt
zona_muerta = 5%

[perfil "Arcade stick"]   # codificador en crudo (lo rellena `scon4-mando asignar --crudo`)
dispositivo = 0079:0006
tipo = joystick
stick.arriba = h0.arriba | a1-
stick.abajo = h0.abajo | a1+
stick.izquierda = h0.izquierda | a0-
stick.derecha = h0.derecha | a0+
A = b2
B = b0
X = b3
Y = b1
Z = b5
L = b4
R = b7
START = b9

[jugador.1]
dispositivo = 2dc8:310b
[jugador.2]
dispositivo = 0079:0006
```

## 5. Jugar con el mando

```
SCON4_UNIMPL=tolerant build/port-linux-gcc/scon4-core boot orig/G4NJDA/G4NJDA.iso --mando
SCON4_UNIMPL=tolerant build/port-linux-gcc/scon4-core boot orig/G4NJDA/G4NJDA.iso --mando --grabar partida.tsv --mandos mi.ini
```
(Sin `SCON4_UNIMPL=tolerant` el port se para en la primera función del SDK sin portar, `OSRegisterVersion` desde
`GXInit`: el modo estricto es para la frontera. T7.4 lo encontró en estos mismos ejemplos.)

- **Fuentes del port:** «guion» (`SCON4_PAD_REPLAY=tabla.tsv`, como siempre), «vivo» (`--mando` o `SCON4_PAD_LIVE=1`) y
  «nada» (sin ninguna: el port de siempre).
- **Guion y después vivo:** con `SCON4_PAD_REPLAY` y `--mando`, la tabla manda hasta su último frame y después el mando.
  Así se llega a ciegas al combate con un guion de `tools/pad/` y se juega desde ahí. El port lo dice al arrancar
  («la tabla manda hasta el frame N y el mando desde el N+1»).
- **Puertos:** el 1 va siempre conectado (con mando o en reposo, como ahora). Los `[jugador.N]` con `dispositivo` fijan su
  mando a ese puerto (y el puerto va conectado desde el principio). Los demás mandos esperan a que se pulse **START**: el
  primero que lo pulsa se queda el primer puerto libre. Ese START no llega al juego (para que unirse no pause nada); el
  siguiente, sí.
- **Ritmo:** con la fuente viva y sin ventana, el port va a 59,94 Hz con el reloj del PC (con `--ventana` el ritmo lo pone
  la ventana). Con el guion, a toda velocidad hasta que empieza el mando. `SCON4_MANDO_RITMO=0` lo quita.
- **Desconexión:** si se va el mando de un puerto, el puerto sigue conectado y en reposo (el juego no ve nada raro) y el
  port se pausa con un aviso. Sigue solo cuando el mando vuelve (se reconoce por VID:PID, GUID y serie), o si otro mando
  pulsa START (se queda ese puerto), o con el atajo de pausa (sigue sin él). `pausa_al_desconectar = no` lo quita. Desde
  T7.4 el mando vuelve de verdad: SDL 3.4 solo ve las altas en caliente con `SDL_PumpEvents` (el §8).
- **Grabar:** `--grabar F` (o `SCON4_PAD_RECORD=F`) escribe cada fila que entra en el juego (de la tabla y del mando) con
  el formato de `padgen.py`. Se reproduce bit a bit con `SCON4_PAD_REPLAY=F`. El atajo «grabar» guarda una copia de todo
  lo jugado hasta ese momento. Se vacía al disco cada 60 frames y al pausar (T7.4): si se sale con Ctrl+C, el manejador
  de SIGINT no vacía los búferes.
- **Vibración:** cuando el juego enciende el motor de un puerto (`PADControlMotor`), vibra el mando de ese puerto.
- **Mensajes** (stderr): mandos que se conectan y su perfil, quién entra en cada puerto, desconexiones, pausas y
  errores de `mandos.ini`. `SCON4_PAD_LOG` marca con `V` las filas vivas y con `R` las de la tabla (columna 3).

Mientras el port está en pausa con `--ventana`, la ventana no se repinta (la pausa es del bucle del juego): en T7.11/T7.14
se coordina con la imagen.

<!-- RKO (24/10/26 21:41) — T7.11 -->
### 5.1 El visor 2D (`--visor`, T7.11)
```
tools/jugar.sh entreno 26            # (T7.12) Temari en GNT4: menús a ciegas hasta el entrenamiento y después tu mando
tools/jugar.sh entreno 28 sg4        # Itachi en SCON4 · tools/jugar.sh vs: el VS COM de T7.4
SCON4_UNIMPL=tolerant build/port-linux-gcc/scon4-core boot orig/G4NJDA/G4NJDA.iso --mando --visor   # a mano
```
<!-- RKO (25/10/26 09:09) — T7.12 -->
`tools/jugar.sh [entreno|vs] [PJ] [g4|sg4] [NOMBRE]` deja todo en `build/partidas/` (lo jugado, la frame data, las funciones sin
portar alcanzadas, y lo que guardan LB/F6 y F7). Números de personaje: GNT4 1 Sasuke, 3 Kakashi, 4 Lee, 7 Sakura, 8 Naruto, 9 Ino,
10 Shikamaru, 11 Neji, 12 Hinata, 13 Gai, 14 Kankurō, 16 Kiba, 18 Gaara, 23 Jiraiya, 24 Chōji, 25 Tenten, 26 Temari, 27 Shino,
32 Jirōbō, 33 Kidōmaru; además en SCON4 2 Haku, 5 Iruka, 6 Zabuza, 19 Orochimaru, 21 Mizuki, 22 Anko, 28 Itachi, 29 Tsunade,
30 Sarutobi, 31 Kimimaro, 34 Sakon, 35 Tayuya, 36 Kisame, 37 Sasuke (sello), 38 Naruto (nueve colas), 39 Kabuto.
Una ventana aparte (SDL3, 1280×720) que dibuja el combate visto de lado (sobre el eje P1→P2, con la altura) y desde arriba, con las
**cajas de golpe** (rojas cuando golpean, naranjas cuando solo están ocupadas) y las **esferas de recepción** del color de cada
jugador; a los lados, el **historial de entrada** de cada jugador en notación numérica con los frames que duró cada entrada; y abajo,
el **panel**: vida, guardia, chakra, acción y su frame, hitstun y blockstun, y la frame data del último movimiento (arranque,
activos, recuperación, ventaja en golpe o en bloqueo), con las mismas reglas que la tabla del manual. Solo lee: el juego no cambia.
- Capas: F3 (cajas y esferas), F4 (panel), F5 (historial); en el mando, `back+norte`, `back+oeste` y `back+este`. F7: PNG de la vista.
  Esc o cerrar la ventana: se cierra el visor y el juego sigue.
- Pausa y avance: con `--mando`, los de siempre (toque de Back, RB en la pausa) o F1/F2 en la ventana del visor; la ventana sigue
  repintando en pausa. Sin `--mando` (reproduciendo un guion), F1 pausa y F2 avanza un frame, y el visor va a 59,94 Hz.
- Con la ventana del visor, el teclado cuenta como mando (perfil de serie): «teclado: pulsa START para jugar».
- Variables: `SCON4_VISOR=1` (como `--visor`); `SCON4_VISOR_CAPTURAS=DIR` + `SCON4_VISOR_FRAMES=A,B,C-D` (PNG de esos frames, también
  sin ventana); `SCON4_VISOR_CAPAS=cajas,panel,historial`; `SCON4_VISOR_RITMO=0|1`.
- (T7.12) La vista lateral sigue el lado real: no se da la vuelta cuando los luchadores se cruzan (un teletransporte o una técnica
  final deja a P1 a la derecha, como la cámara del juego). Las esquivas salen como **L** y **R** en el historial. Los acompañantes
  (clones, marionetas) van en gris.
- Límites: las esferas desactivadas no se pintan en gris todavía; proyectiles y agarres llegan con M8.

## 6. Comprobar un `mandos.ini`: `scon4-mando probar`

```
build/port-linux-gcc/scon4-mando probar 60 --fichero ~/.config/scon4/mandos.ini
```

Hace lo mismo que el port con `--mando`, pero sin el juego, durante 60 s a 59,94 Hz: lee el fichero (y dice sus errores),
coloca los mandos en sus puertos (fijos y START) y escribe por puerto, cada vez que cambia, el mando de GameCube que
entraría en el juego, y los atajos que se pulsan. Aquí no hay pausa: una desconexión solo se avisa.

## 7. Qué probar en T7.4, paso a paso

Con el port compilado (`linux-gcc`) y desde la raíz del proyecto. Conviene apuntar lo que salga de cada `lista` en este
documento.

**A. 8BitDo Ultimate 2 en sus tres modos** (se cambia con el mando apagado: Home+X = XInput, Home+B = DInput; el modo
6013 es en el que estaba el 22/10).
1. Modo **XInput** (Home+X, `2dc8:310b`):
   1. `scon4-mando lista`: tiene que salir como gamepad, con 6 ejes y reposo 0 (los gatillos, −32768 en crudo).
   2. `scon4-mando ver 30`: cada botón, los dos sticks a fondo (→ 101,0 y ↗ 71,71), los gatillos a medias y a fondo
      (L 255 y la letra L), la cruceta (mueve el stick), Back+Start (`[atajo pausa]`).
   3. `scon4-mando asignar --perfil "8BitDo XInput" --jugador 1`: botón a botón. Si se quiere la distribución de Dolphin,
      los destinos son A = sur, B = oeste, X = este, Y = norte.
   4. `scon4-mando probar 60`: comprobar que el puerto 1 es el 8BitDo y que todo sale como en `ver`.
   5. Los botones traseros: en este modo salen como un teclado y un ratón aparte (`lista` no los enseña). Sin ventana no
      sirven.
2. Modo **DInput** (Home+B): repetir 1-4. Será otro PID y otro mapeo (puede que en crudo). Si SDL lo ve como gamepad con
   los botones cambiados de sitio, perfil con `tipo = joystick` y `asignar --crudo`.
3. Modo **6013** (el del 22/10): `scon4-mando lista`. El 22/10 salió 0 dispositivos. Si sigue así, ese modo no sirve
   (queda XInput). Probar también con Steam cerrado.
4. **Steam abierto y cerrado:** con Steam abierto puede salir además un «Steam Virtual Gamepad» (`28de:11ff`). Si sale,
   apuntarlo; un perfil o un `[jugador.1]` con el VID:PID del 8BitDo evita que lo coja el puerto 1.

**B. Arcade stick**
1. `scon4-mando lista`: VID:PID, nombre y si es gamepad o en crudo. Probar los modos de su interruptor (LS/DP/RS o
   PC/XInput) si los tiene.
2. `scon4-mando ver 30`: mover la palanca a las 8 direcciones. Mirar si sale como hat (`h0=…`), como ejes (`a0=±32767`) o
   como cruceta de gamepad; las diagonales tienen que dar 71,71 y izquierda+derecha (si se puede) 0.
3. `scon4-mando asignar --perfil "Arcade stick" --jugador 2` (con `--crudo` si SDL lo ve como gamepad pero los botones no
   cuadran). Comprobar con `probar` que los botones son los que tocan y que Select/Back+Start pausa (si no tiene Back,
   poner `pausa = bN+bM` en `[atajos]`).

**C. Partida a ciegas** (con el 8BitDo en el puerto 1)
```
python3 tools/pad/padgen.py tools/pad/entreno.pad > build/t74/entreno.tsv
SCON4_UNIMPL=tolerant SCON4_PAD_REPLAY=build/t74/entreno.tsv build/port-linux-gcc/scon4-core boot \
    orig/G4NJDA/G4NJDA.iso --mando --grabar build/t74/partida.tsv
```
- Los menús los pasa el guion (sin esperar) y desde el combate manda el mando a 59,94 Hz. Para ver que el personaje
  responde: `SCON4_FRAMEDATA=build/t74/partida.fd.tsv` (volcado de frame data; `tools/framedata/README.md`).
- Probar el toque de Back (pausa y seguir), Back+RB (un frame) y desenchufar y volver a enchufar el mando (pausa y sigue sola).
- Después, reproducir la grabación (`SCON4_PAD_REPLAY=build/t74/partida.tsv`, sin `--mando`) con `SCON4_PAD_LOG` en las
  dos y comparar las columnas 6 y 7: tienen que salir iguales.

**D. Sensación** (con imagen se afina más): zona muerta del 5 % (¿se nota el stick «muerto» al principio? el juego ya
tiene la suya), SOCD neutro en la cruceta y la palanca, y gatillos (`gatillo.click` 85 %).

## 8. Cómo funciona por dentro y qué se ha comprobado

**Ficheros** (`port/src/input/`):

| fichero | qué es |
|---|---|
| `entrada.{h,c}` | el núcleo: elige la fuente de cada frame («guion», «vivo», «nada»), «guion y después vivo», la grabación y el atajo «grabar». No toca la RAM de consola |
| `guion.{h,c}` | las tablas de padgen.py/padlog.py: leer (los mensajes y errores de antes) y escribir |
| `gcpad.{h,c}` | el `PADStatus` de GameCube, la fila de 13 palabras y la conversión (zona muerta, saturación, puerta octogonal, SOCD), sin libm |
| `mandos.{h,c}` | `mandos.ini`: lectura con errores por línea, perfiles y su prioridad, evaluación de un perfil sobre el estado de un dispositivo, atajos y reescritura de una sección |
| `entrada_sdl.{h,c}` | la fuente «vivo» con SDL3: altas y bajas, puertos, START, pausa, avance, ritmo, vibración, mandos virtuales |
| `pila_host.{h,c}` | SDL corre en una pila propia del host (ucontext), no en la de la corrutina del juego |
| `asistente.c`, `scon4_mando.c` | `scon4-mando` / `scon4-core mando` |
| `CMakeLists.txt` | el módulo sin SDL va dentro de `libscon4_os.a` (junto a `pad.c`; así `tools/ppcdiff.py` y `check.sh` enlazan igual que antes) y `scon4_entrada_sdl` + `scon4-mando` con `SCON4_SDL` |

`port/src/os/pad.c` solo escribe la fila en la cola de HSD (en la RAM de consola), lleva la traza `SCON4_PAD_LOG` y los
volcados, y pasa a `entrada_fila` la última orden de vibración de cada canal.

**Reglas** (ADR 006, punto 9):
- **Una fila por frame lógico en el gancho de `HSD_PadRenewMasterStatus`**, en el mismo punto que la tabla. `PADRead` no
  cambia (devuelve siempre el canal 0 en reposo) y nunca lee SDL: la cola de HSD entra en el hash, y así una partida en
  vivo y su reproducción dan el mismo estado.
- **SDL solo cambia en ese gancho.** Los eventos de joystick y gamepad de SDL están apagados y
  `SDL_HINT_AUTO_UPDATE_JOYSTICKS=0`: el estado de los mandos solo se actualiza con el `SDL_UpdateJoysticks` del gancho
  (las altas y bajas se ven comparando `SDL_GetJoysticks`), y aurora no abre los mandos por su cuenta. **T7.4:** antes va
  `SDL_PumpEvents` (`entrada_sdl_bombear`): SDL 3.4.18 lee ahí el monitor de udev, y sin él un mando que se conecta con el
  port en marcha no aparece nunca (el 8BitDo desenchufado dejaba el port en pausa para siempre). Con la AUTO_UPDATE
  apagada, `SDL_PumpEvents` no toca el estado de los mandos; sin ventana, la cola de eventos se vacía al bombear. `SDL_HINT_NO_SIGNAL_HANDLERS=1`: SIGINT y SIGTERM siguen siendo de `scon4-core`.
- **SDL corre en una pila del host** (`pila_host.c`, 2 MiB en el montón del host, como la ventana de T7.2): el gancho está
  en la corrutina de un hilo del juego, con la pila en la RAM de consola, y SDL no debe dejar ahí sus marcos. Solo Linux
  (ucontext); en Windows (F9) harán falta fibras, y T7.14 lo sustituye por `gos_host_call`.
- **Nada del host entra en el juego salvo la fila:** el ritmo y la pausa duermen con el reloj del PC y no tocan el tiempo
  virtual; la conversión (en dobles, sin libm y con `-ffp-contract=off`) da enteros, que son lo que se graba.
- **Nada de x86:** el módulo es C11 con SDL3; lo único de Linux es `pila_host.c` (con alternativa) y la ruta por defecto
  del fichero (`%APPDATA%\scon4` en Windows, `ux0:data/scon4` en la Vita).

**Pruebas sin mandos físicos** (ctest de T7.3: 50 en `linux-gcc` y en `linux-gcc-ventana`, 46 en `linux-gcc-sin-sdl`, 49 en
`linux-gcc-ubsan`, sin `entrada_vivo`: con UBSan el juego entero cae hacia el frame 180 por accesos desalineados de su
propio código, con mando o sin él; los 45 de antes siguen igual):

| test | qué comprueba |
|---|---|
| `entrada` | conversión (101,0; 71,71; 86,36 a 22,5°; zona muerta; ida y vuelta del mando virtual en todo el stick), SOCD, filas como padgen.py, `mandos.ini` (6 errores con su línea, prioridad de perfiles, perfil → texto → perfil), evaluación (gatillos, cruceta sobre el stick, Back+Start), reescritura de secciones y tablas |
| `entrada_sdl` | mandos virtuales de SDL por el backend: START para entrar (y ese START no llega), puerto fijo, perfil de `mandos.ini`, SOCD, Back+Start, desconexión (puerto conectado en reposo) y vuelta, joystick en crudo con hat y ejes |
| `entrada_sdl_pausa` | la pausa: Back+Start y seguir, Back+RB (un frame y otra vez en pausa), desconexión → pausa → el mando vuelve → sigue (un temporizador de SDL hace de usuario) |
| `entrada_sdl_toque` | T7.4: la pausa de serie, un toque de Back: nada al pulsar, pausa al soltar y otro toque sigue; Back+RB y Back+A no pausan al soltar; en la pausa, Back+RB avanza y soltar no sigue; START sin espera |
| `mando_asignar` | el asistente con un mando virtual que pulsa solo: escribe el perfil y `[jugador.1]` sin tocar el resto del fichero, lo comprueba; `lista` y `probar` lo encuentran |
| `entrada_vivo` | con la ISO: un mando virtual reproduce por SDL la tabla de `vscom.pad`, la fuente «vivo» lo lleva al combate y se graba; lo grabado, reproducido, da los mismos hashes (col. 6 y 7) en los 3600 frames; la tabla reproducida y grabada sale igual que la tabla |

Las pruebas largas están en `build/t73/entrada/pruebas/` (`comparar.py`, `resumen.txt`), con el `scon4-core` de HEAD
compilado aparte (`build/t73/entrada/head-build`, de `git archive HEAD`) y los de T7.3 con y sin SDL:

| prueba | resultado |
|---|---|
| «guion»: vscom, 12 000 frames (`SCON4_PAD_HEAP=60`) | `SCON4_PAD_LOG` entero, informe de UNIMPL y stderr idénticos a HEAD (con SDL y sin SDL; en stderr solo cambia el nombre del informe) |
| «guion»: sg4_vscom con la ISO de SCON4, 3000 frames | igual |
| «nada» (sin mando ni guion, solo la traza), 3000 frames | igual |
| «vivo» con el mando virtual (tabla de vscom), 12 000 frames con el hash del montón en **todos**, y su grabación reproducida | 0 frames distintos en las columnas 6 y 7 |
| «guion y después vivo» (tabla de vscom hasta el 1900, desde ahí el mando virtual) y su grabación reproducida | 0 distintos en 11 996 frames (1900 filas `R` y 10 096 `V`); la grabación es la misma que la del vivo puro |
| lo grabado en vivo frente a la tabla que movía el mando virtual | 748 filas distintas de 11 996, todas solo en la palabra de los gatillos del puerto 1: L/R digitales salen con el analógico a 255, como Dolphin (padgen.py lo deja a 0). Por eso el hash del vivo se separa del de la tabla en el frame 2443, el primero con L o R |
| limitador de la fuente viva sin ventana | 600 frames en 10,14-10,16 s (10,01 s a 59,94 Hz más el arranque) |
| coste del vivo | +0,12 ms por frame (12 000 frames: 40,1 s en vivo frente a 38,7 s reproduciendo, los dos con el hash del montón en cada frame) |
| `nm -u scon4-core` | de la libm, solo `fma` y `truncf`, como antes; ninguna función de libc que use el módulo la define el juego |
| build con ventana (`linux-gcc-ventana`, en `build/t73/entrada/ventana`) | compila; sus tests, incluidos los de entrada, pasan; tampoco hay choques de símbolos con las bibliotecas de SDL |

## 9. Límites y lo que queda

- **Teclado y atajos F1-F11:** solo con ventana; sin probar con la de aurora.
- **Pausa con `--ventana`:** la ventana no se repinta mientras dura.
- **Vibración:** sin probar con un mando real (los virtuales no vibran).
- **`asignar` no captura la cruceta de GameCube** (los destinos `cruceta.*`): se escriben a mano si hacen falta.
- **Asistente en pantalla:** <!-- RKO (12/11/26 21:10) -->hecho en T7.21b (pestaña Mandos del menú, F8): la misma máquina de estados que `scon4-mando asignar` (port/src/input/asignacion.c); docs/f7/visor-imagen.md §8. <!-- RKO (12/11/26 08:06) -->Desde T7.21a, con `--ventana`, las capas del visor (F3/F4/F5), la pausa con imagen y las tarjetas con el nombre del mando van sobre la imagen del juego: docs/f7/visor-imagen.md.
- **8BitDo en modo 6013:** SDL 3.4.18 no lo ve, pero en T7.4 resultó ser solo el receptor mientras se empareja (§10).
- **Altas en caliente:** en ctest solo con mandos virtuales (que aparecen sin udev); la prueba con un mando de uinput es a
  mano (`tools/mando/conexion.sh`, necesita permiso en `/dev/uinput`).

## 10. Resultados de T7.4 (23/10/26, con el usuario)
<!-- RKO (23/10/26 16:30) — T7.4: lo probado con el 8BitDo Ultimate 2 y el Qanba Obsidian; registros en build/t74/ -->

**8BitDo Ultimate 2** (receptor USB):
- Siempre acaba en **XInput** (`2dc8:310b`, gamepad «standard», 6 ejes, 11 botones, 1 hat), con Home+X y con Home+B. El
  `2dc8:6013` es el receptor mientras se empareja (2-10 s, solo `hidraw`) y después se reconecta como 310b: no hay modo DInput
  que probar con el receptor.
- `ver`: los 11 botones, gatillos de 0 a 255 (a medias ≈ 143; L/R digitales al 85 %), stick 101,0 y 72,71 en diagonal, C,
  cruceta → stick ±101.
- Back+Start «a la vez» llegó con START 8 y 17 ms antes que Back; adrede un poco antes, 117 y 200 ms. De ahí la espera de
  START (acorde, 50 ms) y, como no basta, la pausa con un **toque de Back**.
- `asignar` (16 pasos) escribió el perfil y se releyó sin errores. El usuario cambió después a **LB = L y RB = R** (las
  esquivas, digitales y de recorrido corto) y **RT = Z**; LT libre.

**Qanba Obsidian** (placa RP2040): sale como «Xbox 360 Controller» (`045e:028e`, serie `04F1B2D`), gamepad «xbox360»; la palanca
llega como cruceta (8 direcciones exactas: 101 y 71,71). Vewlix de Xbox: arriba X Y RB LB, abajo A B RT LT, más Back, Start,
Home, L3 y R3. Reparto elegido, «ataques arriba»: **B A X Z / Y L R -**. No puede mantener Back con otro botón: su RP2040 tiene
atajos con Back → `en_pausa:` (RB y LB solos en la pausa).

**Puertos:** sin `[jugador.N]`; el primer START es el jugador 1 (probado: Qanba P1 y 8BitDo P2, y al revés).

**Partidas a ciegas** (`build/t74/jugar.sh`: `hasta_combate.tsv` pasa los menús y desde el frame 3186 manda el mando):

| partida | qué | resultado |
|---|---|---|
| 1 (8BitDo, binario de T7.3) | Ino contra el muñeco: 5A, 5B, j.A y dos 5X que agarran (5X final); pausa, 5 avances; desenchufar | la reproducción da los mismos hashes en los 6708 frames completos (3523 en vivo). **El mando no volvía**: el port se quedó en pausa |
| 2 (Qanba, binario nuevo) | pausas con toque de Back, avances con RB (3-9 seguidos), 5 partidas guardadas con LB, cable desenchufado y vuelto | 7678 frames iguales (4493 en vivo); ningún frame de avance lleva Z; las 5 partidas guardadas son prefijos de la grabación; el mando volvió solo |

**Arreglado en T7.4:**
- **Mandos que vuelven:** SDL 3.4.18 solo ve las altas en caliente con `SDL_PumpEvents` (`entrada_sdl_bombear`); antes, un
  mando reenchufado no aparecía nunca. Probado con un mando falso de uinput (`tools/mando/conexion.sh`: 2 altas, 2 bajas) y en
  el juego (pausa → vuelve → sigue).
- **Pausa = toque de Back** (`toque:`), **RB/LB en la pausa** (`en_pausa:`), **espera de START** solo con un atajo
  `back+start` (`[general] acorde`).
- **Grabación** con búfer por línea y vaciada al pausar: un Ctrl+C dejaba la última fila a medias y la reproducción la
  rechazaba.
- **La guía:** los ejemplos de `boot` llevan `SCON4_UNIMPL=tolerant` (sin él, el port se para en `OSRegisterVersion`).

**Steam abierto:** con Steam en marcha (sin ningún juego lanzado desde él), `lista` sigue dando los dos mandos una sola vez, sin «Steam Virtual Gamepad» (`28de:11ff`). Sin probar: el port lanzado desde Steam con Steam Input activo.

**Configuración del usuario:** `~/.config/scon4/mandos.ini` (creada con su permiso; copia en `build/t74/mandos.final.ini`).

