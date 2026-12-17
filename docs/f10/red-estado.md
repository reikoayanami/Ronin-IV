<!-- RKO (11/12/26 21:52) — F10, adelanto de Linux para la red local (T10.7-T10.11, ADR 009): qué estado tiene que coincidir entre los dos PC -->
# Red local: qué estado tiene que coincidir entre los dos PC

En la red por retardo cada PC simula la partida entera con las entradas de los dos. Funciona solo si las dos simulaciones son idénticas, así que
hay que saber qué partes del port pueden hacer que diverjan. Esta es la auditoría hecha desde Linux mientras Windows hacía T10.5-6.

## Lo que ya es determinista (no hace nada en la red)
- **El reloj del juego es virtual.** `OSGetTime`/`OSGetTick` (`port/src/os/gos.c:555`) devuelven `now`, que empieza en 0 en `gos_init` y
  solo avanza con la simulación. Todo lo que en el juego parece «tiempo» (alarmas, AI, DVD, tarjeta, VI) sale de ahí.
- **La semilla del azar** sale de ese reloj: `seed_random(OSGetTick())` en `src/game/m_main.c:21`. Es la misma en los dos PC.
- **Los hilos** (auxiliares de MusyX, cola de GX) solo existen en la Vita (`plat_hilo_crear`) y se juntan en cada tic.
- **Las lecturas del reloj del PC** (`clock_gettime`, `SDL_GetTicks`, `time`) del código común son solo del PC: el monitor, el volcado
  diferido de la tarjeta, el asistente y la entrada SDL (atajos, repetición de la navegación). Ninguna escribe en la RAM de consola.
- **Linux y Windows dan lo mismo:** W1 (T10.4), los 75 escenarios byte a byte.

## Opciones del menú F10: medidas
`sg4_vscom` (2 997 frames) con sonido y aurora sobre el backend nulo, un `entreno.ini` distinto en cada pasada, comparado con
`build/ref_t918a/sonido`: hash de `.data`/`.bss` y del montón en todos los frames (`build/t10/estado/`).

| Opción | Resultado | Notas |
|---|---|---|
| 4:3 (base) | IGUAL | |
| 16:9, marcador centrado | IGUAL | aplicado: 2 999 frames a lo ancho |
| 16:9, marcador estirado | IGUAL | aplicado: marcador estirado en 1 216 frames |
| `sin_hueco = si` | IGUAL | además, por diseño: el render de la música va en el PC, a partir de fotos (`port/src/audio/render.c`) |
| `reducido`, `silencio`, `mono`, `volumen = 0` | IGUAL | solo el dispositivo de audio |

El resto del menú (colores y capas del visor, idioma, tema, mandos reasignables) es del PC por construcción. Los mandos reasignables actúan
antes de `PADRead`: por la red viaja el `PADStatus` ya traducido.

## Lo que SÍ tiene que coincidir (comprobación en el arranque sincronizado, T10.8)
1. **El binario:** misma versión del código del juego (cualquier arreglo, como el de Kankurou, cambia la simulación). Se usa una huella del
   commit o del ejecutable.
2. **La ISO:** SCON4 2.1.0, con el hash.
3. **El sonido encendido** (`SCON4_SONIDO`): con y sin sonido el estado es distinto (por eso hay dos referencias). En red, **siempre
   encendido** en los dos. Quien no quiera oírlo usa `silencio`, que es solo del PC.
4. **La tarjeta y su contenido:** encendida o no (`SCON4_TARJETA`) cambia el estado, y su contenido (opciones del juego, desbloqueos) también.
   <!-- RKO (12/12/26 07:46) -->**Decidido por el usuario (12/12/26):** los dos juegan con **la tarjeta de quien crea la partida**, que la manda al
   conectar. Va en memoria en los dos y sin escribir nada en disco: la tarjeta de cada uno no se toca.
5. **Los vídeos** (`SCON4_VIDEOS`): solo G4NJDA. En SCON4 no aplica.

## Lo que hay que desactivar o sincronizar durante una partida en red (T10.7/T10.10)
- **La pausa del port y su avance frame a frame** (Back, RB/F2): congelan un solo PC. En red, desactivadas, o como pausa de los dos con un
  mensaje.
- **El reinicio en caliente** (T8.7, `gos_reiniciar`) y **«Salir del port»**: son fin de partida y se avisa al otro.
- **El asistente de mandos** abre en la pausa: igual que la pausa.
- **La conexión de los mandos** (qué puertos están conectados) forma parte de `PADStatus` (`err`) y viaja con la entrada. No hace falta nada
  más.

## Variables de diagnóstico
Las `SCON4_*` de diagnóstico (`PAD_*`, `GXFIFO_*`, `O1-O7`, `UNIMPL`, `SEED`…) no las toca un jugador. En red se ignoran o se rechazan al
arrancar (`SCON4_SEED` cambia la semilla, así que se rechaza). Las optimizaciones O1-O7 tienen que ser iguales en los dos PC, o probadas
equivalentes, como ya pide su lockstep.

<!-- RKO (12/12/26 06:29) — T10.7: el protocolo, como quedó -->
## T10.7: el protocolo de entradas (`port/src/red/red.c`, contrato en `port/include/red/red.h`)
**Uso.** Un PC crea la partida y el otro se une; los dos con la misma ISO y la misma tarjeta (eso lo comprobará T10.8):

```
scon4-core boot ISO --ventana --mando --red-crear [PUERTO]           # puerto UDP 7654 por defecto; --red-retardo N (0-15, por defecto 2)
scon4-core boot ISO --ventana --mando --red-unirse HOST[:PUERTO]     # el retardo lo pone el que crea
```

`--red-origen K` elige qué puerto local aporta cada PC (por defecto su puerto 1). También por entorno: `SCON4_RED_CREAR`,
`SCON4_RED_UNIRSE`, `SCON4_RED_RETARDO`, `SCON4_RED_ORIGEN`. Sin nada de eso, `scon4-core` no cambia (lockstep de 75 escenarios × 4 variantes).

**La fila que entra en el juego.** En cada frame lógico f, cada PC guarda su fila local (de la fuente que tenga: «vivo» o «guion») para f + D,
la manda y espera la del otro para f. La combinada es la misma en los dos PC: la fila entera del que crea, con el puerto 1 = el puerto de
origen del que crea y el puerto 2 = el del que se une. Si el que crea no tiene fila en ese frame, no hay fila. Los D primeros frames van sin
fila. En `SCON4_PAD_LOG` la fila de la red sale como `N`.

**Paquetes** (UDP, little-endian): `SCN4`, versión 1, tipo. `HOLA`/`HOLA_OK` (rol, retardo, huella = versión; T10.8 la amplía), `ENT`
(«necesito» = el primer frame que me falta de ti, y hasta 8 entradas) y `ADIOS`. Cada `ENT` lleva todas las entradas propias que el otro aún
no ha confirmado, así que un paquete perdido lo cubre el siguiente. Si hay que esperar, se reenvía cada 16 ms. El primer frame espera hasta el
tope del saludo (120 s), porque cada PC arranca el juego por su cuenta; después, 10 s sin la entrada del otro cortan la partida (código 3).
`ADIOS` sale al terminar (atexit); el otro gasta lo que ya tiene y termina.

**Todo en la pila del host**: `entrada_fila` corre en la corrutina del juego, así que la llamada a la red pasa por `gos_host_call` con un
struct estático (como la fuente «vivo»). La capa de entrada no enlaza los sockets: `scon4-core` registra la red con `entrada_registrar_red`.
La pausa del port se apaga en red (congelaría un solo PC).

**Prueba** `tools/verify/red_dos.sh [-d D] ESCENARIO…`: dos `scon4-core` sin ventana en 127.0.0.1 reproducen la tabla de un escenario, el que
crea con su puerto 1 y el que se une con su puerto 2.

| prueba | resultado |
|---|---|
| D=0, `sg4_vscom` y `chr_vs_kak_nej` | los dos `SCON4_PAD_LOG` IGUALES a la referencia `sin0` (salvo `R`→`N`), 2996 frames en ~9 s, 3000 paquetes |
| D=3, los mismos | los dos registros iguales entre sí (la partida es otra: la tabla llega 3 frames tarde) |
| `SCON4_RED_PERDIDA=20` (se tira el 20 % de los paquetes), D=0 y D=3 | igual que sin pérdida: la redundancia lo cubre |

**Falta (otros tramos).** El arranque sincronizado con la comprobación de ISO, tarjeta y opciones es T10.8; el detector de desincronías, T10.9.
El reinicio en caliente y «Salir» en red aún no avisan al otro de forma limpia: «Salir» termina el proceso y manda `ADIOS`; el reinicio
en caliente no está contemplado y no se ha probado en red (queda para T10.10, junto con la prueba entre Linux y Windows).

<!-- RKO (12/12/26 08:04) — T10.8: el arranque sincronizado -->
## T10.8: el arranque sincronizado (protocolo v2)
Antes de arrancar el juego, los dos PC comprueban que van a simular lo mismo. Si algo no coincide, **los dos se niegan** (código 2) y dicen qué.

**La huella**, que va en el saludo:

| qué | cómo | si no casa |
|---|---|---|
| el código | `git rev-parse HEAD:port HEAD:patches HEAD:tools/gen_guest.py` (12 cifras de cada uno), y « sucio» con cambios sin commit; lo escribe `port/cmake/huella_codigo.cmake` en cada compilación (`huella_codigo.c`). No es el commit: EtrOS y Windows tienen commits distintos (merges, buzón) con el mismo código. Sin git, «desconocido» | se niegan; `--red-forzar` (o `SCON4_RED_FORZAR=1`) juega igual, con un aviso. «sucio» y «desconocido» **nunca** casan sin forzar |
| la ISO | FNV-1a de 64 bits de la ISO entera (2,5 s en frío, 0,3 s en caliente), con caché por ruta, tamaño y fecha en `SCON4_RED_HUELLAS` (por defecto `$XDG_DATA_HOME/scon4/huellas_iso.tsv` o `%APPDATA%\scon4\huellas_iso.tsv`; `0` = sin caché) | se niegan |
| sonido y vídeos | en red el sonido va **siempre encendido** (`SCON4_SONIDO=0` no vale; para no oírlo, `silencio`); los vídeos, con su regla | se niegan |
| opciones | `SCON4_O1`, `O2`, `O4`, `O7`, `MUSYX`, `MUSYX_AUX`, `UNIMPL` iguales; `SCON4_SEED` no vale en red | se niegan |

**La tarjeta del que crea** (decisión del usuario del 12/12/26). El que crea carga la suya como siempre y la deja **sin persistencia**
(`gos_tarjeta_sin_persistencia`); la manda en trozos de 1 KB con confirmación, saltando los trozos uniformes (16 MiB en ~0,2 s por la red local de
EtrOS). El que se une no carga la suya: pone la recibida con `gos_tarjeta_fijar_imagen` (en memoria, sin persistencia). **Nadie escribe en
disco**: lo que guarde el juego en la partida se pierde al salir.

**El mismo estado al empezar.** En el primer frame lógico, cada PC calcula `gos_estado_hash()` (`os/pad.c`: el hash de `.data..bss` con los
huecos de `SCON4_PAD_LOG`, que dependen de los marcos del host, y el del montón) y lo manda en sus paquetes de entradas. Si no coinciden:
«DESINCRONÍA», los dos se paran (código 5). Desde T10.9, cada N frames y con volcado (abajo).

**Códigos de `scon4-core` en red:** 2 = las huellas no casan, o falla la tarjeta; 3 = la red (nadie responde, el otro se fue); 5 = desincronía.

**Prueba** `tools/verify/red_dos.sh -c CASO` (casos para copiar en `red_dos_win.py`):

| caso | qué hace | resultado en EtrOS (binario de árbol limpio) |
|---|---|---|
| `normal` | D=0: los dos iguales a la referencia **con sonido** (`build/ref_t918a/sonido`, `SDL_AUDIO_DRIVER=dummy`); D>0: iguales entre sí | `sg4_vscom` y `chr_vs_kak_nej` IGUALES; D=3 iguales; «mismo estado en el frame 1» |
| `iso` | el que crea con G4NJDA, el que se une con SG4JDA | los dos se niegan (2) con «NO CASA la ISO» |
| `codigo` | el que se une con `SCON4_RED_PRUEBA_CODIGO`; con `FORZAR=1`, los dos con `--red-forzar` | se niegan (2); forzado, juegan iguales y con el aviso |
| `tarjeta` | el que crea con `SCON4_TARJETA=ref` o con una copia de `TARJETA_GCI=CARPETA`; el que se une sin nada | la misma clave `fnv=` en los dos; la carpeta GCI sin cambios; también con `SCON4_RED_PERDIDA=20` y D=3 |
| `desinc` | el que se une altera su hash (`SCON4_RED_PRUEBA_DESINCRONIA=1`) | los dos paran con código 5 y «DESINCRONÍA en el frame 1» |

`FORZAR=1` en el entorno del script hace falta si el árbol tiene cambios sin commit.

<!-- RKO (12/12/26 10:01) — T10.9 -->
## T10.9: el detector de desincronías (protocolo v3)

Plan del buzón `20261212-0929-linux.md`, con las 7 notas de Windows (`0941`) aceptadas en `0939`; OK del usuario.

**Cada N frames.** El hash del estado (`gos_estado_hash`) va en el primer frame lógico y en los múltiplos de N desde él: `--red-comprobar N`
o `SCON4_RED_COMPROBAR=N`, 60 por defecto (un segundo), 0 = solo el primero (como T10.8). Cada paquete de entradas lleva el último hash propio;
cada PC guarda los 64 últimos suyos y los del otro y compara en cuanto tiene los dos del mismo frame. Se calcula **al principio del frame**,
antes de inyectar la fila (en `red_fila`, dentro de `entrada_fila`).

**Coste medido (EtrOS):** 2,4-2,8 ms por hash (el montón son 22 MB). Con N=60, uno por segundo: no se nota. Con N=1 (todos los frames) la
partida sale igual y sin esperas nuevas. Windows lo mide también; el N por defecto se queda en 60 salvo que el portátil diga otra cosa.

**Parar en el mismo frame.** El PC que ve dos hashes distintos anuncia «parar en F» en sus paquetes, con F = su frame + D + 2. Sus entradas
de F − 1 en adelante solo salen con el aviso, y el otro no puede jugar un frame sin ellas: siempre lo lee antes de llegar a F. Si los dos lo
ven, gana el F menor. En F, al principio del frame (el mismo punto que el hash), cada PC:
1. vuelca su carpeta (abajo);
2. sigue mandando entradas hasta que el otro tenga todo lo de antes de F (para que llegue también), con el tope de 10 s;
3. se despide y sale con **5**.

**La carpeta** `SCON4_RED_DESINC` (por defecto `$XDG_DATA_HOME/scon4/desinc`, o `~/.local/share/scon4/desinc`; en Windows
`%APPDATA%\scon4\desinc`) `/AAAAMMDD-HHMMSS-crea` (o `-une`; `-2`, `-3`… si ya existe):

| fichero | qué |
|---|---|
| `F.ram` | la RAM de consola en F, como `SCON4_PAD_DUMP` (de `.data` al fin de MEM1, big-endian), en binario |
| `partida.tsv` | la partida entera: `SCON4_PAD_RECORD` automática (filas `N`); si el usuario ya graba (`--grabar`), la suya, y `info.txt` lo dice |
| `tarjeta.raw` | la tarjeta con la que **empezó** la partida (copia en memoria al enviarla o recibirla; sin tarjeta, no está) |
| `info.txt` | `clave: valor`: rol, retardo, N, primer frame, frame de la desincronía y los dos hashes, F y su hash, las dos huellas del código, la ISO (ruta y hash), sonido, vídeos, opciones, modo de la tarjeta |

La carpeta se crea al empezar la partida en red; si acaba **sin** desincronía (también con código 3), la grabación se borra y la carpeta
también (primero se cierra el fichero: en Windows no se borra uno abierto). Si el proceso muere a medias, queda: la siguiente partida en red
avisa de cuántas carpetas hay y **no las borra**.

**El diagnóstico** `tools/verify/red_desinc.sh CARPETA_A CARPETA_B` (en EtrOS; vale para las carpetas de Windows, con CRLF incluido):
1. comprueba que las dos son del mismo F y que las dos grabaciones son la misma partida (si no, el fallo es de la red, no del juego);
2. `juego_ram.py --red A/F.ram B/F.ram`: las palabras distintas por símbolo, en lo mismo que mide el hash (solo salta `padr_skip`; el audio
   entra; en el montón, los punteros a las pilas del port cuentan como uno);
3. **repite la partida sin red** con la grabación, la tarjeta del principio y el entorno de `info.txt`, hasta el principio de F
   (`SCON4_ESTADO_VOLCAR=F:RUTA`, nuevo en `os/pad.c`), y la compara con cada una: **el que no casa con la repetición es el que se separó**.

**Prueba de una desincronía de verdad:** `SCON4_RED_PRUEBA_DESINC_FRAME=X` en un PC cambia el bit 0 del estado del generador aleatorio del
juego (`lbl_80277030`, `get_random`) en el frame X (`gos_estado_alterar`). `SCON4_RED_PRUEBA_DESINCRONIA=1` sigue siendo la de T10.8 (altera
solo el hash del primer frame; la RAM es la misma).

**Resultados en EtrOS** (`tools/verify/red_dos.sh`, árbol con cambios: `FORZAR=1`; `build/t10/red/t109`):

| caso | resultado |
|---|---|
| `normal`, D=0, `sg4_vscom` y `chr_vs_kak_nej` | IGUALES a la referencia con sonido; estado comparado 50 veces, 0 distintas; la carpeta borrada al salir |
| `normal`, D=3, los dos | iguales entre sí; 50 comparaciones, 0 distintas |
| `normal`, `COMPROBAR=1` | IGUAL a la referencia; 2996 comparaciones, 0 distintas (2,5 ms por hash) |
| `desinc-n`, X=600 | vista en el frame 601, los dos paran y vuelcan el 603 (5 y 5); `red_desinc.sh`: `lbl_80277030` + 11 palabras del montón (ya tocadas por el generador), **la repetición casa al byte con el que crea** y señala al que se une |
| `desinc-n`, D=3 y 20 % de pérdida | vista en el 601, los dos vuelcan el 606; el mismo veredicto |
| `desinc-n` con la tarjeta GCI del usuario (copia) | `tarjeta.raw` de 16 MiB en las dos carpetas; la repetición con `raw:` casa con el que crea |
| `desinc-n` con `partida.tsv` e `info.txt` pasados a CRLF | el lector de tablas ya se salta el `\r`: el mismo veredicto |
| `desinc` (T10.8) | ahora 5 y 5, los dos vuelcan el frame 3 |
| `tarjeta` (ref; GCI con D=3 y 20 % de pérdida), `iso`, `codigo` (y con `FORZAR=1`) | como en T10.8 |

Una nota para T10.11: `entreno.ini` (las opciones del modo entrenamiento) **no** está en la huella. Si alguna de sus opciones cambia la partida
y los dos PC la tienen distinta, este detector lo verá como desincronía. La repetición usa un `entreno.ini` vacío (o `SCON4_ENTRENO_INI`).


<!-- RKO (12/12/26 13:09) — T10.10 -->
## T10.10: la partida en red desde el menú F10

**Para qué:** jugar en red sin la línea de órdenes. La pestaña **Red** del menú F10 (en la pausa del port) tiene:
- la **IP de este PC** (la de la ruta por defecto: `red_udp_ip_local`), para dictársela al otro;
- el **puerto** (7654) y el **retardo** (2);
- **Crear partida**;
- la **IP del otro PC**: con el mando, A, y luego izquierda/derecha eligen el número y arriba/abajo lo cambian; con el ratón y el teclado, se
  escribe;
- **Unirse**.

Todo se recuerda en `entreno.ini`, sección `[red]` (`puerto`, `retardo`, `ultima_ip`). Crear y Unirse piden confirmación, como «Salir del port».

**Cómo se arranca: relanzando el port.** La red empieza antes que el juego (el saludo, la huella, la tarjeta y el primer frame, iguales en los
dos PC), así que no se enciende en caliente:
1. Confirmado Crear o Unirse, el port sale por el camino de «Salir del port» (`exit(0)`: la tarjeta, el sonido, la ventana y la grabación se
   cierran en sus `atexit`).
2. El **último** `atexit` (`port/src/core/red_menu.c`, registrado el primero en `main`) llama a `plat_relanzar`
   (`port/include/plat/relanzar.h`):
   - en POSIX, `execv` de `/proc/self/exe`;
   - en Windows, `CreateProcessW` + *job*, y el padre espera (lo escribe la sesión de Windows).
3. El hijo lleva los argumentos del arranque, sin los `--red-*` viejos, con `--red-menu --red-crear P` (o `--red-unirse IP:P`) y
   `--red-retardo D`. Del entorno se quitan `SCON4_RED_MENU_PRUEBA`, `SCON4_RED_CREAR` y `SCON4_RED_UNIRSE`, y `SCON4_PAD_RECORD` vuelve a
   lo que era al arrancar.

El reinicio interno (`OSResetSystem`) se descartó: conserva la tarjeta, la ARAM y el reloj.

**Con `--red-menu`, la red lleva dos ganchos de `RedOpciones`:**
- `esperando(fase)`: como mucho cada 100 ms durante el saludo (fase 0 crea, 1 se une), la tarjeta (2) y, en el juego, tras 1 s sin la
  entrada del otro (3). Pinta la **pantalla de espera** (`port/src/gfx/red_pantalla.cpp`, un frame de la ventana por llamada con
  `va_espera`; así Windows no marca la ventana como «No responde»). Tiene **Cancelar** (ratón, B, Esc): `RED_CANCELADA`; en la tarjeta y en
  el juego, con la despedida al otro. El port se relanza **sin** red.
- `al_terminar(codigo)`: la partida acaba sin que este PC salga (el otro se ha ido o no responde: 3; desincronía: 5). Igual que si no se
  llega a jugar (huellas: 2; red: 3), sale el **aviso** con los mensajes de la red (`red_mensajes()`: lo mismo que la consola, en español)
  y **Aceptar** (A, Intro, ratón). Relanza el port sin red.
- Cerrar la ventana en esas pantallas sale del port sin relanzar.

**En red** no hay pausa ni menú (T10.7). Back+Start mantenidos salen ya, sin pregunta (`entrada_sdl.c`, `cfg.red`), y el otro ve «el otro
jugador ha cerrado la partida».

**Cortafuegos:** solo lo necesita el que crea.
- **Windows:** `tools/windows/cortafuegos.bat` (sesión de Windows), en el perfil «Pública» por decisión del usuario. La espera del que crea
  dice que se permita el acceso, y que se salga de pantalla completa (F11) si no se ve el aviso.
- **EtrOS:** ufw solo abre el 22. Para crear desde EtrOS hace falta, una vez, `sudo ufw allow from <IP de la LAN>/24 to any port 7654 proto udp`
  (lo ejecuta el usuario). Para unirse, nada.

**Pruebas** (`tools/verify/red_menu.sh -c CASO ESCENARIO`):
- Dos `scon4-core` con la ventana oculta en 127.0.0.1.
- `SCON4_RED_MENU_PRUEBA=F:crear` / `F:unirse:IP` hace en el frame lógico F lo mismo que la fila del menú (`em_red_prueba`, con `[red]` de
  un `entreno.ini` de la salida).
- `SCON4_RED_PRUEBA_CANCELAR=S` y `SCON4_RED_PRUEBA_ACEPTAR=S` pulsan el botón de la espera o del aviso a los S segundos.

Resultados en EtrOS (`FORZAR=1`; `build/t10/red/t1010`):

| caso | resultado |
|---|---|
| `juegan` (D=2) | los dos se relanzan una vez, conectan, rc 4 y 4, los dos registros iguales, 15 comparaciones, 0 distintas, sin restos (4,4 s) |
| `cancelar` | nadie se une: cancelado a los 2 s, otra vez sin red, rc 4 |
| `huella` (otro código) | «NO CASA el código» en los dos, aviso aceptado, los dos otra vez sin red, rc 4 y 4 |
| `se_va` (el que crea sale en el frame 400) | el otro ve «ha cerrado la partida», aviso aceptado, otra vez sin red, rc 4 y 4; el que crea no se relanza |

<!-- RKO (12/12/26 14:37) -->
**Windows** (`tools/verify/red_menu_win.py`, buzón 20261212-1407): los mismos cuatro casos bien, con la huella limpia. Más dos suyos: `matar`
(se mata al padre que espera y el hijo muere con él: el *job*) y `espera` (ventana visible, 20 s esperando: nunca «No responde», y la del hijo
sale delante). El cortafuegos de Windows pidió permiso por el `bind` a `0.0.0.0` aunque se jugara por 127.0.0.1, y quedó cancelado: ese `.exe`
tiene ahora reglas de bloqueo. Para crear desde Windows en T10.11, `tools\windows\cortafuegos.bat` como administrador.

**Prueba a mano del usuario en EtrOS:** dos ventanas en el mismo PC, una crea y la otra se une por el menú: funciona. Para que cada ventana
tenga su mando (si no, los dos procesos leen los dos), `--mando-solo N` / `SCON4_MANDO_SOLO=N`: ese proceso solo usa el N-ésimo mando
conectado, en el orden de SDL (en `entrada_sdl.c` y en las pantallas de la red). Así cada ventana es como un PC aparte.

Integrado en `main` `7cc7b0a`. Repetidos los cuatro casos sobre `main`, sin `FORZAR`: bien.


<!-- RKO (12/12/26 14:50) -->
## T10.11: la partida de verdad entre EtrOS y Windows (✅ 12/12/26)

**1.ª partida, 12/12/26 ≈ 14:43, la crea Windows** (portátil, Wi-Fi, <IP de la LAN>) **y se une EtrOS** (<IP de la LAN>). Todo desde el menú F10,
`main` `bb12cba` en los dos (huella `port=dfe6c84b3692`). Unos 3 min jugados por el usuario; la cerró él cerrando la ventana de Windows.
El registro de Windows está entero en `docs/f10/buzon/20261212-1449-windows.md`.

| qué | resultado |
|---|---|
| conexión | «conectados con <IP de la LAN>:49702 (se ha unido)», huellas de código e ISO comprobadas; la regla de `cortafuegos.bat` ya estaba |
| tarjeta | la del que crea, 16 MiB en 1693 paquetes, 0,5 s |
| primer frame | mismo estado (`97aad8975d8e1010`) |
| la partida | 10 662 frames (≈ 178 s); **esperó en 1 frame** (1,7 ms); 12 359 paquetes enviados, 12 368 recibidos, **0 reenvíos** |
| desincronías | estado comparado 178 veces, **0 distintas** (hash 2,77 ms de media) |
| ritmo (Windows) | 59,93 retraces/s (objetivo 59,94), 0 frames saltados |
| restos | ninguno: la grabación de la carpeta de desincronías se borra sola al acabar bien |

Notas: los acentos salen rotos en la consola de PowerShell 5.1 (página 850; `SetConsoleOutputCP(CP_UTF8)`, para T10.13 con plan). Los avisos de
aurora al cerrar («Buffer mapping Aborted», «Device lost: Device was destroyed») salen igual en EtrOS: es el cierre del dispositivo de aurora,
no cosa de Windows ni de la red. F11 (pantalla completa) con el aviso del cortafuegos, sin comprobar.

<!-- RKO (12/12/26 14:56) -->
**2.ª partida, 12/12/26 ≈ 14:53, al revés: crea EtrOS** (cable, <IP de la LAN>; regla de ufw puesta por el usuario) **y se une Windows**
(Wi-Fi, .19). Unos 105 s; la cerró Windows. Registro de EtrOS pegado por el usuario en la sesión.

| qué | resultado |
|---|---|
| conexión | «conectados con <IP de la LAN>:54957 (se ha unido)», huellas comprobadas; tarjeta 16 MiB en 1887 paquetes, 0,1 s |
| primer frame | mismo estado (`97aad8975d8e1010`) |
| la partida | 6334 frames; **esperó en 4678** (7,2 s en total, media 1,5 ms, máx. 246 ms); 8332 enviados, 7376 recibidos; **106 reenvíos** |
| desincronías | estado comparado 106 veces, **0 distintas** |
| ritmo (EtrOS) | 59,93 retraces/s; temblor 1,7 ms (sin red: 0,7); p99 del desvío 10 ms; 0 frames saltados |
| el fin | «el otro jugador ha cerrado la partida (frame 6335)» → EtrOS vuelve solo al port sin red; sin restos en `desinc/` |

Para el usuario, «va bien». Diferencia con la 1.ª: aquí el que crea espera casi cada frame un poco (1,5 ms de media), y hay pérdidas
(106 reenvíos) y alguna espera larga (hasta 246 ms) que se nota como tirón. Lo más probable: el que va **delante** espera al otro cada
frame (lo normal en lockstep; en la 1.ª partida le tocaría a EtrOS, que se unía, y no tenemos su resumen) y las pérdidas y picos son la
Wi-Fi del portátil (ahorro de energía) en el sentido Windows → EtrOS. <!-- RKO (12/12/26 15:09) -->
**El lado de Windows de la 2.ª partida** (buzón 20261212-1502): esperó en 1 frame (2,4 ms), 8542 enviados y 8184 recibidos, 0 reenvíos,
temblor 0,95 ms, un tirón de `aurora` de 246 ms. Cruzando los dos lados:

| sentido | enviados | recibidos | perdidos |
|---|---|---|---|
| Windows → EtrOS | 8542 | 7376 | **1166 (13,7 %)** |
| EtrOS → Windows | 8332 | 8184 | 148 (1,8 %) |

Casi toda la pérdida va de Windows a EtrOS; en la 1.ª partida (crea Windows) fue ≈ 0. El portátil iba con cargador y el plan de Windows en
rendimiento máximo; el controlador Wi-Fi (MediaTek MT7921) tenía su propio «Power Saving = Auto». El usuario lo puso en «Desactivado» a las
15:04, pero el adaptador volvió a conectar en 2,4 GHz (antes 5 GHz, canal 52 DFS): la repetición, que debe cambiar una sola cosa, **queda
aplazada por decisión del usuario (15:06)**. Sin explicar todavía; otras causas posibles: el sentido (aquí Windows envía a un puerto fijo
de EtrOS, en la 1.ª a uno efímero) o el búfer de recepción en EtrOS.

<!-- RKO (12/12/26 18:34) -->**3.ª partida, 12/12/26 ≈ 18:09-18:12: crea EtrOS** (cable, .11; con el lanzador de Walker, build portable `83fbb53`)
**y se une la Deck** (Wi-Fi, .24; la misma build). Desde el menú en los dos; mismas huellas (`port=dfe6c84b3692 patches=59f04c0035ad
gen=bf843ac07d3e`); la tarjeta de EtrOS en 0,6 s (2561 paquetes). Unos 140 s; la cerró EtrOS.

| | EtrOS (crea) |
|---|---|
| frames | 8447; **estado comparado 141 veces, 0 distintas** |
| espera | en 8312 frames, 67 s en total (≈ 8 ms por frame), máx. 129 ms |
| paquetes | 11701 enviados, 9083 recibidos, 688 reenvíos |
| ritmo | 59,93 retraces/s; temblor 0,92 ms; 0 frames saltados |

Para el usuario, bien. El que crea espera casi cada frame a la entrada de la Deck (≈ 8 ms de media, sin saltarse ninguno): la Deck va
por detrás medio frame, lo normal en lockstep con el otro por Wi-Fi. El registro de la Deck se corta antes de su resumen, así que no hay
pérdidas por sentido.

T10.11 (ADR 009): la pérdida de la 2.ª partida queda sin explicar; la repetición en 5 GHz se deja (usuario, 12/12/26 19:16; ver T10.11b).

<!-- RKO (12/12/26 18:34) — T10.11b: buscar partidas en la LAN -->
## T10.11b: buscar las partidas de la LAN (sin escribir la IP)
Petición del usuario tras la partida con la Deck; plan en el buzón 20261212-1814 y OK del usuario; contrato para Windows en el 1828.
Anticipo de la lista de partidas del online: el anuncio lleva lo que llevará la de un servidor (nombre, dirección, huella, retardo).

**Cómo va** (`port/include/red/red.h`, «BUSCAR PARTIDAS EN LA LAN»):
- **El que busca** (la pestaña Red abierta) manda cada segundo `SC4B` por difusión (`red_udp_difusion`: 255.255.255.255 y la difusión
  de cada interfaz) y a 127.0.0.1, **al puerto de la partida**.
- **El que crea**, mientras espera, contesta `SC4A` al remitente: nombre, puerto, retardo, un id de partida y su huella. En el juego no
  contesta (los paquetes ajenos se ignoran sin decir nada).
- **El cortafuegos:** el que busca abre su socket en el puerto de la partida si está libre, así que la respuesta vuelve a un puerto ya
  abierto (ufw en EtrOS, `cortafuegos.bat` en Windows): para ufw, la respuesta a una difusión no cuenta como «establecida».
- **Dos ventanas en el mismo PC:** si la búsqueda tiene el puerto y la otra ventana crea, el que crea manda `SC4S` a 127.0.0.1 y la
  búsqueda lo suelta (se va a uno cualquiera; la partida local la sigue viendo por 127.0.0.1). Lo encontró la primera pasada de las pruebas
  («bind: Address already in use» en el que crea).
- **Qué casa:** el que busca compara la huella del anuncio con la suya (`red_huella_casa`): otro código, otra ISO, otras opciones u otra
  versión del protocolo salen en la lista **sin poder elegirse**, con el motivo. La suya es la del proceso que se relanzará: el sonido,
  encendido, como en toda partida en red (con la ventana oculta, el menú lo tiene apagado: salía «otras opciones» entre dos iguales).
- **Las cabeceras de la búsqueda son estables** (versión 1, aparte de la del protocolo), para que una versión futura se vea en la lista
  como «otra versión de la red» en vez de no verse.
- **El nombre:** el del sistema, o `[red] nombre` del `entreno.ini` (el menú lo pasa al relanzar con `--red-nombre`; también
  `SCON4_RED_NOMBRE`). Va en el anuncio y en el saludo (**protocolo v4**): «conectados con «steamdeck» en <IP de la LAN>:51699».

**La pestaña Red:** Este PC (nombre · IP), Puerto, Retardo, Crear partida, **Partidas en tu red** («buscando…» y una fila por partida, con
el nombre de su PC, `[Unirse]` e «IP:puerto · retardo N», o el motivo si no casa), IP del otro PC, **Unirse por IP**. Elegir una partida
la confirma como siempre, guarda su IP como `ultima_ip` y se une a **su** puerto. La fila elegida no salta aunque la lista cambie; si la
partida armada se va, se desarma.

**Pruebas en EtrOS** (`FORZAR=1`; `build/t10/red/t1011b`):

| prueba | resultado |
|---|---|
| ctest `red_buscar` (`port/tests/test_red_buscar.c`, la partida en un hilo) | casa; no casa por código, ISO u opciones; con forzar, sí; sin repetidas; fuera de la lista a los 3,5 s; `SC4S` cede el puerto (12 s) |
| `red_menu.sh -c buscar` | el que se une ve «Prueba Ñ» (`[red] nombre`, UTF-8) en la lista, se une a ella con el nombre; el que crea dice «conectados con «Prueba Ñ»»; rc 4 y 4, registros iguales, 0 distintas (4,3 s) |
| `red_menu.sh -c buscar_otra` | el que crea con otro código: el que busca la ve «casa 1», no se une, lo dice a los 3 s (`SCON4_RED_PRUEBA_BUSCAR_S`) y sigue sin red; rc 4 y 4 |
| `juegan`, `huella`, `cancelar`, `se_va` | como en T10.10 |
| ctest | 164/164 sin ventana, 187/187 con ventana (dos ayudas acortadas: no cabían en inglés) |

`SCON4_RED_MENU_PRUEBA=F:buscar`: desde el frame F, una vuelta de la búsqueda por frame y se une a la primera que case, como elegirla en la
lista.

<!-- RKO (12/12/26 18:50) -->**Con el usuario, 12/12/26 ≈ 18:45-18:50: EtrOS ↔ Deck eligiendo la partida de la lista, en los dos sentidos** (build
`c79aaf8` en los dos: EtrOS con el lanzador de Walker, la Deck con el suyo; huella `port=f702f56e3cbd patches=59f04c0035ad gen=bf843ac07d3e`).
Ninguno escribió una IP: los dos registros dicen «buscando partidas en la LAN (puerto 7654)» y se unen a la IP vista. La Deck se llama
«steamdeck» (su nombre de sistema).

| partida | crea | se une a | frames | comparado | espera del lado de EtrOS | paquetes (EtrOS) |
|---|---|---|---|---|---|---|
| 1.ª | EtrOS | <IP de la LAN>:7654 (desde la Deck) | 8177 | 137 veces, **0 distintas** | en 6523 frames, 42,7 s, máx. 577 ms | 11148 env., 8734 rec., 325 reenvíos |
| 2.ª | la Deck | <IP de la LAN>:7654 (desde EtrOS) | 5226 | 88 veces, **0 distintas** | en 5093 frames, 24,0 s, máx. 176 ms | 6603 env., 6346 rec., 248 reenvíos |

EtrOS, 0 frames saltados en las dos (temblor 0,56 y 0,73 ms). La búsqueda por difusión pasa entre el cable de EtrOS y la Wi-Fi de la Deck
con este router, y la respuesta pasa el ufw de EtrOS (la búsqueda en el 7654).

**Las dos veces la partida se acabó cerrando la ventana de la Deck** (su registro se corta sin el resumen; EtrOS, en «esperando al otro
jugador», «Cancelar» → el port sin red). En red no hay pausa ni menú: **no hay forma de salir de una partida en red sin cerrar la
ventana**. El usuario lo pide, **para el diseño del rollback (F11)**. Consecuencia menor de cerrar así: la carpeta de esa partida en
`desinc/` queda vacía (no corre el `atexit` que la borra; tres en la Deck). Al arrancar ya avisa de ellas; vacías se podrían borrar solas.

<!-- RKO (12/12/26 19:17) -->**Windows** (buzón 1854-1900): `red_udp_difusion` con `GetAdaptersAddresses` (en Windows `255.255.255.255` sale solo por la interfaz de
la mejor ruta: hacen falta las dirigidas) y `red_udp_nombre` con `GetComputerNameExW`; `iphlpapi` desde `src/win32/CMakeLists.txt`;
`buscar` y `buscar_otra` en `red_menu_win.py` (pasan; ctest 142/142 y 174/174). Integrado en `main` con el merge `5a24f8c`: huella
`port=aafc75059b5a` en EtrOS, la Deck y Windows.

**Con el usuario, 12/12/26 ≈ 19:11-19:15: EtrOS ↔ Windows desde la lista, en los dos sentidos** (EtrOS con la portable de `5a24f8c`;
Windows, el binario de `554fc6d`, la misma huella; el portátil por Wi-Fi 5 GHz con el ahorro de energía del adaptador desactivado).

| partida | crea | se une a (desde la lista) | frames | comparado | espera de EtrOS | paquetes (EtrOS) |
|---|---|---|---|---|---|---|
| 1.ª | Windows | <IP de la LAN>:7654 (EtrOS ve «DESKTOP-XXXXXXX») | 3475 | 58 veces, **0 distintas** | en 3445 frames, 17,4 s, máx. 117 ms | 5046 env., 5024 rec., 14 reenvíos |
| 2.ª | EtrOS | <IP de la LAN>:7654 (desde Windows) | 3625 | 61 veces, **0 distintas** | en 2396 frames, 6,9 s, máx. 82 ms | 6160 env., 4916 rec., 34 reenvíos |

- **El cortafuegos de Windows deja entrar la búsqueda** (difusión al 7654, perfil «Pública», regla de `cortafuegos.bat`): sin tocar el `.bat`.
- `desinc/` de Windows vacía. EtrOS, sin frames saltados; las esperas, mucho menores que con la Deck.
- **La Deck decía «otra versión» de Windows:** no es un fallo. Su SCON4 estaba abierto desde las 19:03 y la build nueva se copió a las
  19:09:56 encima. El proceso siguió con el binario viejo (`c79aaf8`) hasta cerrarse a las 19:15. Igual la ventana de EtrOS de las 19:03.
  Al actualizar, cerrar antes SCON4 en las máquinas.
- **La prueba de la Wi-Fi se deja (decisión del usuario, buzón 1916):** sin el registro de Windows no se cruzan los números. La pérdida de
  Windows → EtrOS de la 2.ª partida de T10.11 (13,7 %) queda sin explicar, como dato; no impidió jugar (0 distintas).

**T10.11b, hecho** en Linux, la Deck y Windows. Pendiente para F11: salir de una partida en red sin cerrar la ventana.
