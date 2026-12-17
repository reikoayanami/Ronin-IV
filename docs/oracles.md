<!-- RKO (26/09/26 16:30) -->
# Oráculos: cómo comparar el port con el juego real

| Herramienta | Qué da | Coste | Limitaciones |
|---|---|---|---|
| `tools/oracle/gdb_dump.py ISO OUT.raw` | Volcado de MEM1 en el entry del DOL (Dolphin headless, stub GDB, usuario aislado `build/dolphin-user`) | ~4 min por versión | Solo el entry: el stub arranca parado ahí |
| `tools/oracle/gdb_trace.py` | (Intento) traza por breakpoints | — | **No funciona en Dolphin 2606 headless**: el stub acepta `Z0` (`gdb: added breakpoint`) pero ningún breakpoint salta, ni con intérprete, JIT, doble núcleo o `Core.EnableDebugging=True` (comprobado). Sí funcionan `?`, `p`, `m`, `s` (un paso) y leer el PC en marcha. Se conserva por si una versión futura lo arregla |
| Mods del recomp (`tools/recomp/mods/*`) | Ganchos `RECOMP_HOOK` (entrada) y `RECOMP_HOOK_RETURN` (retorno) sobre cualquier función del DOL **sin sustituirla**: argumentos y valor devuelto | Compilar el mod (segundos) + ejecutar el juego | Abre la ventana del juego. En el tramo que el recomp ejecuta por su vía de respaldo (`[0x801656C0, 0x801696C0)`, OSAlloc/OSArena/OS) algún gancho salta dos veces y otros se pierden (llamadas a `OSSetArenaLo`) → el consumidor debe tolerarlo |
| `tools/recomp/alloc_trace.sh [N]` | Traza de la API OSAlloc mientras juegas → `dumps/SG4JDA_alloc_trace.tsv` | Lo que dure la partida | En título/attract solo hay ~300 reservas (GNT4 usa OSAlloc al arrancar; luego sus propios pools) |
| **T-DOL** (`tools/hookpatch.py` + `tools/tdol/mkiso.py` + `tools/oracle/tdol_run.sh`/`tdol_replay.sh`) | DOL con ganchos de entrada que llaman a `OSReport(formato, registros o palabras de memoria)`; Dolphin lo vuelca a su log por la UART de EXI (`N[OSREPORT]`), **sin breakpoints** y con JIT (velocidad normal) | Segundos para parchear; lo que dure la ejecución | Solo ganchos de entrada (7 valores como máximo). **Arrancar desde ISO** (mkiso), nunca el DOL suelto (ver T4.6 s3). Mandos sin dispositivo en `tdol_run.sh` |
| `tools/oracle/tdol_compare.py A B` | Compara dos logs de T-DOL por frame lógico y da la primera divergencia | Instantáneo | — |

### Detalles del T-DOL
- Sección nueva en el hueco T2, en la antigua `__ArenaLo` (0x8028E580). `__ArenaLo` sube 0x4000 (lis/addi de `OSInit`,
  0x801651A0/A4); el log de Dolphin lo confirma: `Arena : 0x80292580 - 0x81700000`.
- Cada stub guarda r3-r31 y f1-f8 y llama a OSReport. Después ejecuta la instrucción desplazada (que no puede ser
  relativa al PC) y vuelve a entrada+4. El rango TRK está vetado.
- Preset de pad: `tools/tdol/pad_record.hooks`. Al entrar en `HSD_PadRenewCopyStatus`, `HSD_PadMasterStatus[4]`
  (0x8024C7F4, 4×0x44 B) ya tiene la entrada del frame lógico. Registra el contador de frames de
  `handle_controller_inputs` (0x80223460), botones/sticks/analógicos del puerto 1, botones/sticks del puerto 2 y la
  semilla de `HSD_Rand`.
- Determinismo (T4.6 s1): dos ejecuciones de 200 s de G4NJDA en título/attract sin entrada dan **11 958 frames
  idénticos** (`tdol_compare.py`). Es una prueba débil: sin entrada y con la semilla de HSD_Rand fija en título, hay
  poco estado que pueda divergir. La sesión 2 añade estado del juego al log y la reinyección de pad.

### Grabar y reproducir el pad (T4.6 s2)
- `HSD_PadRenewMasterStatus@pad_record` registra la entrada **cruda** que va a consumir el frame lógico: la entrada de
  la cola de `HSD_PadLibData` (0x8024C7C0: +1 qread, +3 qcount, +8 cola; entradas de 0x34 B = `PADStatus[4]` +
  palabra de estado). Salen tres líneas por frame: `PADA/PADB/PADC`, o `PADE` si la cola está vacía.
- `tools/tdol/padlog.py extract LOG > tabla.tsv` saca la tabla de un log. `padlog.py synth tabla.tsv --port 0 --press
  START:600-606,A:900-906` genera una partida sintética: pone el mando conectado (`err = 0`) y pulsa botones.
- `HSD_PadRenewMasterStatus@pad_replay=tabla.tsv` sustituye, en ese mismo punto, la entrada que se va a consumir por
  la grabada para ese frame (tabla embebida en la sección del T-DOL; `__ArenaLo` sube lo que ocupe). El juego calcula
  él mismo `trigger`/`release`/`repeat`, y el port inyectará en el mismo punto.
- `handle_controller_inputs@state_hash` da el hash (rotl5-xor) de .data + .sdata + .bss al empezar cada frame.
  `@state_hash=LO-HI/K` lo trocea, y `tools/oracle/tdol_bisect.sh` hace la búsqueda binaria de la memoria que diverge
  (con K palabras sueltas, el hash es el valor de cada palabra).

### Receta de determinismo en Dolphin (todo en `tdol_run.sh`)
| Fuente de no determinismo | Síntoma | Solución |
|---|---|---|
| Mando enganchado a dispositivos reales | botones y sticks sueltos en el puerto 1 | `GCPadNew.ini` con `Device =` vacío |
| RTC con la hora real | hash de estado distinto desde el frame 0 | `Core.EnableCustomRTC=True`, `CustomRTCValue=0x386D4380` |
| Memory card «carpeta GCI» (serie y hora de formateo nuevos en cada arranque) | diverge en el frame 18: cabecera de la tarjeta en el búfer de `game/memory_card` (0x8022C2C0) | `SlotA=1` (raw) sin archivo, `SlotB=255` |

### Resultados T4.6 s2
- Dos reproducciones de 185 s con la partida sintética dan **11 058 frames idénticos** en el hash de estado y en
  `HSD_PadMasterStatus`. Con esto se cumple el objetivo del plan (≥ 10 000) con un detector fuerte.
- La entrada inyectada llega (START en `HSD_PadMasterStatus` en el frame 600) y el juego reacciona. Frente a una
  reproducción con el mando conectado sin pulsar nada, el hash coincide en los frames 0-599 y se separa justo en el 600.

### T4.6 s3: arrancar desde ISO y partidas reales (películas de Dolphin)
**Corrección importante:** hasta la sesión 2, el T-DOL arrancaba como DOL suelto (`-e main.dol` + `DefaultISO`). Así
el apploader no corre, **el FST no se carga** (`FstStart = 0`) y el juego no encuentra ningún fichero. En headless,
Dolphin ignora el aviso (`Invalid read from 0x00000008, PC = 0x8016F5E4`, `DVDConvertPathToEntrynum`) y sigue: los
resultados deterministas de las sesiones 1 y 2 se midieron sobre un juego que no cargaba. Ahora:
- `tools/tdol/mkiso.py` mete el T-DOL en una copia **reflink** de la ISO (instantánea en btrfs), en el relleno entre el
  FST y el primer fichero (~197 MB libres en G4NJDA), y cambia el puntero del DOL en 0x420;
- `tdol_run.sh`, `tdol_play.sh` y `tdol_replay.sh` arrancan esa ISO y **fallan si Dolphin informa de accesos
  inválidos**;
- la sección del T-DOL va en **0x80001900-0x80003000** (memoria baja libre). El apploader real rechaza secciones
  ≥ 0x80700000, y **mover `__ArenaLo` rompe el juego** (carga código en el arena y lo espera en su sitio: ejecutaba
  basura en 0x802945A0). Arrancando desde ISO, el arena llega hasta el FST (0x817FCC00): no hay memoria libre grande;
- `@pad_replay` retirado (su tabla no cabe en ningún sitio seguro). Las partidas se reproducen con **películas .dtm**.
  <!-- RKO (06/11/26 07:09) -->**Revivido en T7.15** como `@pad_replay` **anclado y comprimido** (abajo, «Mando anclado (T7.15)»).

| Hallazgo | Consecuencia |
|---|---|
| `dolphin-emu-nogui -m` acepta la película pero **no la reproduce** (2606) | reproducir con `dolphin-emu -b` (Qt) |
| Qt con `QT_QPA_PLATFORM=offscreen`: el juego no arranca | la reproducción necesita **ventana visible** |
| `-v Null` da un estado distinto al de Vulkan (hash del frame 0: `f50697a1` frente a `8970c100`) | referencia con **Vulkan**; `tdol_run.sh` (Null) solo sirve para pruebas sin partida |
| El perfil aislado sin `SIDevice0 = 6` no pasa la entrada del mando al juego | `SIDevice0=6`, `SIDevice1-3=0` |
| Con Hyprland/Wayland, Dolphin puede ignorar el mando por el foco | `Input.BackgroundInput=True` al jugar |
| **Vivo ≠ reproducción** desde el frame 27 (misma entrada cruda byte a byte; la causa está abierta) | la referencia es la **reproducción**, no la partida en vivo |

- Flujo: `tools/oracle/tdol_play.sh` (grabas con ventana: Película → Start Recording Input → Export Recording) →
  `tools/oracle/tdol_replay.sh VERSION play.dtm SEGUNDOS salida.log` → `padlog.py extract` da la entrada cruda por frame
  para el port.
- Resultado: una partida real de ~4 min (G4NJDA) reproducida dos veces da **14 442 frames idénticos** en el hash de
  estado y en el pad, con 4 826 frames con botones. Esta vez sobre el juego cargando sus ficheros de verdad.
- La semilla de `HSD_Rand` no cambia en toda la partida: GNT4 usa otro generador. Cambiar ese campo del preset por
  otro indicador (escena o generador propio del juego) cuando se identifique.

### T4.7: lanzador único y medidas rehechas desde ISO
- `tools/oracle/dolphin_run.sh {headless|replay|play}` concentra la receta de determinismo. `tdol_run.sh`,
  `tdol_replay.sh` y `tdol_play.sh` quedan como envoltorios.
- Rehecho arrancando desde ISO (el juego ya carga sus ficheros): dos ejecuciones headless de 200 s sin entrada dan
  **11 852 frames idénticos** en el hash de estado. La partida real reproducida dos veces da 14 442 (T4.6 s3).
- **Semillas corregidas.** `HSD_Rand` usa `*(0x80276F00)` = **0x80276EF8**; el `last_rnd` (0x80276FB8) del mapa de GNT4
  no es su semilla, por eso nunca cambiaba. El generador propio del juego `get_random` usa **0x80277030** (LCG
  ×1103515245 + 12345, sembrado por `seed_random`). En la partida real la primera cambia 9 787 veces y la segunda 17.
- **Los ganchos cuestan ciclos de CPU emulada** (OSReport pasa por la UART), así que cambian la temporización del
  juego. Solo son comparables las ejecuciones hechas con el **mismo** T-DOL (mismo fichero de ganchos). Una película
  grabada con un T-DOL se reproduce con cualquiera, pero el estado solo cuadra frame a frame con el mismo.
- `tdol_bisect.sh` usa el modo headless (Null): sirve para divergencias sin partida. Para bisecar dentro de una
  partida hay que usar `replay` (ventana y Vulkan).

## Resultados (T4.2–T4.4)
- Carga del DOL + arranque desde la ISO: toda la MEM1 idéntica al volcado (salvo apploader/stubs/base de tiempos).
- OSAlloc del port frente a la traza del juego (SG4JDA, arranque + 4 min de attract):
  - 354 llamadas (299 `OSAllocFromHeap`, 46 `OSFreeToHeap`) y **0 valores distintos**;
  - 2 resincronizaciones de ArenaLo, justo donde el gancho pierde un `OSSetArenaLo`.
- El objetivo del plan (2000 reservas) necesita jugar: `tools/recomp/alloc_trace.sh 2000`, llegar a un combate,
  cerrar y pasar `build/port/test_alloc orig/SG4JDA/SG4JDA.iso dumps/SG4JDA_alloc_trace.tsv`.

<!-- RKO (22/10/26 16:19) — T7.1: oráculo de imagen con Dolphin sin ventana -->
## Oráculo de imagen (T7.1)

Desde el 17/10/26 el paquete `dolphin-emu` 2609 (cachyos-extra-v3 y Arch extra) **ya no trae `dolphin-emu-nogui`**, así que
`dolphin_run.sh headless`, `tdol_run.sh` y `tdol_bisect.sh` fallan. El oráculo de imagen usa el **nogui 2606** sacado de la
copia del paquete de la caché de pacman, sin instalar nada: `tools/oracle/dolphin_nogui.sh`.

### Puesta en marcha y versión
```
tools/oracle/dolphin_nogui.sh setup      # copia el .pkg 2606 a build/oracle/pkg/ y extrae el nogui y su Sys a build/oracle/dolphin-2606/
tools/oracle/dolphin_nogui.sh version    # versión, sha256 y dependencias
```
| Qué | Valor |
|---|---|
| Paquete | `dolphin-emu-1:2606-3.1-x86_64_v3.pkg.tar.zst`, sha256 `5a8a48d4…4b85`, copiado a `build/oracle/pkg/` (con su `.sig`) |
| Binario | `build/oracle/dolphin-2606/usr/bin/dolphin-emu-nogui`, `--version` = `Dolphin 2606`, sha256 `0281303d…2116` |
| Sys | `build/oracle/dolphin-2606/usr/share/dolphin-emu/sys/` (el del 2606; ver más abajo por qué hace falta montarlo) |
| `ldd` (22/10/26) | 0 bibliotecas sin encontrar y 0 símbolos sin definir (`ldd -r`) con el sistema de hoy |
| Bibliotecas frágiles | `libavcodec.so.63`, `libavformat.so.63`, `libavutil.so.61`, `libswscale.so.10` (ffmpeg 9.0.2), `libglslang.so.16` y `libSPIRV-Tools-opt.so` (1.4.363), `libQt6Core.so.6` (qt6-base 6.12.0), `libsfml-*.so.3.1`, `libmbedtls.so.21`, `libSDL3.so.0` |

Cada línea de salida y `run.txt` dicen la versión y el sha256 del binario que se usó (y avisan si no es el 2606-3.1).

### Uso
```
tools/oracle/dolphin_nogui.sh run [opciones] ISO SALIDA
  ISO: G4NJDA | SG4JDA (orig/V/V.iso) o una .iso (un T-DOL de tools/tdol/mkiso.py)    SALIDA: carpeta nueva
  --frames N   para al volcar la imagen N            --secs S    tope de tiempo real (300 s)
  --shots L    guarda solo esas imágenes: 500,700,2000-3000/100    --every N   una de cada N (con --frames)
  --mode xfb|vi  --speed X (0 = sin límite)  --video Vulkan|Null  --log CATS  --no-sys  --raw-png  --movie F  -C K=V
tools/oracle/frames_cmp.py A B [--ventana K] [--comunes]   # imagen a imagen por sha256 de los píxeles; detalle de las distintas
```
Ejemplo: `tools/oracle/dolphin_nogui.sh run --shots 500,5600,7000 G4NJDA build/oracle/ref/prueba`.

**Salida** (`SALIDA/`): `run.txt` (versión, sha256, receta completa, motivo de parada, tiempos), `frames/NNNNNN.png`
(640×480 RGB; n.º de imagen desde 1), `frames.tsv` (sha256 de los **píxeles** RGB de cada PNG), `osreport.log` (líneas
OSREPORT sin la hora, para `tdol_compare.py` y `padlog.py`), `frames_map.tsv` (si el T-DOL lleva el gancho XFB),
`dolphin.out` y `user/` (el perfil, con `Logs/dolphin.log`). Falla con código 2 si Dolphin informa de accesos inválidos a
memoria, como `dolphin_run.sh`.

### Receta y aislamiento
- **Receta de determinismo de T4** (la de `dolphin_run.sh`) más lo de la imagen: un núcleo (`CPUThread=False`, JIT64), HLE,
  sin audio, RTC fijo `0x386D4380` (2000-01-01), sin trucos, puerto 1 = mando estándar sin dispositivo (entrada neutra),
  2-4 vacíos, tarjeta raw nueva en el slot A y B vacío; Vulkan (adaptador 0, la RX 6750 XT con RADV) a 1×, sin MSAA, SSAA ni
  anisotropía, sombreadores síncronos, `ForceTrueColor`, `ImmediateXFBEnable=True` y `SkipDuplicateXFBs=False` (una imagen
  por copia XFB), `DumpFramesAsImages`, `FrameDumpsResolutionType=2` (640×480). Todo va explícito con `-C`: no depende de los
  valores por defecto.
- **Perfil nuevo en cada ejecución** (`SALIDA/user`): sin tarjeta, SRAM ni GameSettings de una ejecución anterior. El guion
  no borra nada: si `SALIDA` existe, se niega.
- **Nunca `~/.config/dolphin-emu` ni el home.** `-u SALIDA/user`, y además `HOME`, `XDG_CACHE_HOME`, `XDG_CONFIG_HOME`,
  `XDG_DATA_HOME` y `XDG_STATE_HOME` apuntan a `build/oracle/` (la caché de sombreadores de Mesa queda en
  `build/oracle/xdg/cache/mesa`). Motivo medido: con la presencia de Discord encendida (por defecto), Dolphin escribe
  `~/.local/share/applications/discord-455712169795780630.desktop` (usa `$HOME` aunque se le pase `-u`) y llama a
  `xdg-mime`, que toca `mimeapps.list`. El guion apaga además `UseDiscordPresence` y las analíticas.
- **Capas implícitas de Vulkan apagadas** (`VK_LOADER_LAYERS_DISABLE=~implicit~`): el sistema tiene MangoHud, lsfg-vk,
  gamescope WSI, anti-lag y las de Steam (fossilize y overlay), y ninguna debe tocar las imágenes del oráculo.
- **Sys de 2606 montado con `bwrap`.** El 2606 busca `/usr/share/dolphin-emu/sys/` (minúsculas; lo dice su log,
  `CreateSysDirectoryPath`), y el 2609 instala `/usr/share/dolphin-emu/Sys/`, así que sin más se queda **sin Sys** (sin las
  fuentes del IPL ni GameSettings; el nombre del juego tampoco sale). El guion monta el Sys de 2606 en esa ruta dentro de un
  espacio de nombres propio (`bwrap --dev-bind / / --tmpfs /usr/share/dolphin-emu --ro-bind … --die-with-parent`, sin root;
  solo lo ve ese proceso). En las 8000 primeras imágenes de G4NJDA el resultado es idéntico con y sin Sys, pero con Sys es lo
  fiel (las fuentes del IPL podrían salir en mensajes de la tarjeta).
- **Solo señala su propio proceso** (el hijo de bwrap): nunca a otros `dolphin-emu` del usuario. Para con SIGINT (parada
  limpia) y, si en 20 s no ha parado, KILL. No deja procesos vivos.
- `taskset -c 8-15` (`ORACLE_CPUS`) y `nice -n 10`.

### Numeración de las imágenes y volcado selectivo
- **Modo `xfb`** (el bueno): imagen k = k-ésima copia `GXCopyDisp` desde el arranque. En G4NJDA es casi un frame lógico
  por imagen: con el T-DOL del gancho XFB de T5.74 (`build/t574/verificacion/tdol/tdol.iso`), la imagen 500 es el frame
  lógico 496 (retrace 511), la 5000 el 4972, la 8000 el 8009. `frames_map.tsv` lo da para todas cuando la ISO lleva el
  gancho `GXCopyDisp=XFB %08x %08x %08x\n;m:0x80223460,m:0x802775EC,r3`.
- **Modo `vi`** (`ImmediateXFBEnable=False`): una imagen por presentación de VI. GNT4 sale entrelazado, así que es una por
  cuadro (2 campos): en el vídeo de G4NJDA la imagen 990 de `xfb` es la 620 de `vi`. También es determinista (800 de 800),
  pero más grueso; solo sirve si hace falta seguir el reloj de VI.
- **Volcado selectivo sin borrar nada:** antes de arrancar se crean enlaces `framedump_N.png → /dev/null` para las imágenes
  que no se guardan (Dolphin abre el nombre con `fopen("wb")` y, con `DumpFramesSilent`, no mira si existe). Con
  `--frames N` también van a `/dev/null` las 600 siguientes, que Dolphin vuelca mientras para. Las guardadas son
  idénticas a las mismas de un volcado completo (comprobado).
- **Compresión:** Dolphin escribe las PNG a nivel 0 (también las que van a `/dev/null`: las comprime todas) y el guion
  recomprime las guardadas con Pillow a nivel 3 (~260 KB). Los píxeles no cambian; por eso `frames.tsv` lleva el sha256 de
  los píxeles y no del fichero.

### Pruebas (22/10/26, HEAD ae66807)
**Arranque hasta el título, sin mando:**
- G4NJDA: logotipo de TOMY (imagen ~500), de Eighting (~700), vídeo de introducción (~900-4800), logotipo del juego
  (4900-5200), destello blanco, **título con PRESS START (5500-6100)**, pantalla 対戦 de la demo (6200-6600) y combate de la
  demo (desde ~6700).
- SG4JDA: «読み込み中…» (~150), destello blanco (200-300), **título entrando (~400) y quieto (desde ~450)**.
- Ninguna lleva OSD de Dolphin.

**Determinismo:**
| Prueba | Resultado |
|---|---|
| G4NJDA, 8000 imágenes (una de cada 10), dos ejecuciones | **800 de 800 idénticas** en píxeles; `osreport.log` idéntico |
| la misma a velocidad 100 % (`--speed 1`) frente a sin límite | 800 de 800 idénticas |
| caché de sombreadores fría (`MESA_SHADER_CACHE_DISABLE=true`) | 800 de 800 idénticas |
| sin Sys (`--no-sys`) | 800 de 800 idénticas |
| SG4JDA, 1500 imágenes (todas), dos ejecuciones | **1500 de 1500 idénticas** (sha256 de fichero, nivel 6) |
| modo `vi`, dos ejecuciones | 800 de 800 idénticas |
| `--shots` frente al volcado completo y frente a niveles de PNG 0/1/6 | mismas imágenes |
| **T-DOL con ganchos frente a la ISO limpia** (mismas 8 imágenes) | **5 de 8 iguales**: «PRESS START» de la 5600 cambia en 2826 píxeles (máx. 9) y el combate de la demo (7000, 8000) se separa del todo (misma escena, cámara y luchadores en otro sitio) |

Conclusión: el oráculo es determinista con la receta, y la velocidad, la caché o el Sys no cambian nada. Lo que sí cambia la
imagen son los **ganchos del T-DOL** (cuestan ciclos emulados, T4.7): las referencias y su `frames_map.tsv` tienen que salir de
la **misma** ISO con ganchos, y solo se comparan con ejecuciones de esa ISO.

**Tiempo** (RX 6750 XT, `taskset 8-15`):
| Ejecución | Tiempo | Imágenes/s |
|---|---:|---:|
| arranque hasta la 1.ª imagen | 0,7 s | — |
| G4NJDA, 8000 imágenes guardando 8 (sola) | 28,5 s | 281 (×4,7 el tiempo real) |
| G4NJDA, 8000 guardando 800 (con otras dos a la vez) | 29,7 s | 269 |
| SG4JDA, 1500 guardando 5 | 6,8 s | 221 |
| G4NJDA a velocidad 100 % (`--speed 1`) | 135,6 s | 59 (8000 copias = 133,5 s a 59,94 Hz) |
| modo `vi`, 8000 imágenes | 43 s | 186 (cada una son 2 campos) |
| `--video Null` (sin imágenes), T-DOL de G4NJDA | 20 s | 327 frames lógicos/s |
| nivel de PNG de Dolphin 6 (por defecto) / 1 / 0, 3000 imágenes | 58,9 / 31,2 / 9,3 s | 51 / 96 / 323 |

El cuello es comprimir la PNG de **cada** imagen (también las que van a `/dev/null`): con el nivel 6 de Dolphin va más lento
que el tiempo real; con el 0, casi 5 veces más rápido. Cada ejecución ocupa además 16 MB de tarjeta raw nueva en `user/`.

### Mando
- `-m PELI.dtm` (`--movie`): **el nogui 2606 la acepta pero no la reproduce**, también con Vulkan. Medido con el T-DOL de
  `build/tdol/G4NJDA/` y su `play.dtm`: 0 frames lógicos con botones en los ~4000 primeros, frente a 1253 en los 4000
  primeros de la reproducción con Qt (`replay_seeds.log`). Confirma T4.6 s3.
- No hay otra vía sin ventana hoy (`@pad_replay` retirado por falta de memoria; la entrada por *pipes* es asíncrona). Las
  referencias de T7.1 son **solo sin mando**. <!-- RKO (06/11/26 07:09) -->Desde **T7.15**, `@pad_replay` anclado en el T-DOL con la semilla forzada
  (abajo) y las referencias de los 10 estados en `docs/verify/estados.md`.

### Capturas de referencia (en `build/`, no versionadas)
| Ruta | Imágenes (n.º de imagen, modo xfb, ISO limpia sin mando) |
|---|---|
| `build/oracle/ref/G4NJDA-sin-mando/` | 500 TOMY · 700 Eighting · 2000 vídeo · 5000 logotipo · 5600 título con PRESS START · 6300 対戦 de la demo · 7000 y 8000 combate de la demo |
| `build/oracle/ref/SG4JDA-sin-mando/` | 150 cargando · 400 título entrando · 600, 1000 y 1500 título quieto |
| `build/oracle/ref/hoja.png` | hoja de contactos de las 13 |
| `build/oracle/runs/xfbmap-g4/` | las 8 de G4NJDA con el T-DOL del gancho XFB, con `frames_map.tsv` (8025 copias → frame lógico) |
| `build/oracle/runs/det-g4-a/`, `sg4-full-a/` | G4NJDA una de cada 10 hasta la 8000; SG4JDA todas hasta la 1500 |

Se regeneran con `dolphin_nogui.sh run --shots 500,700,2000,5000,5600,6300,7000,8000 G4NJDA …` y
`--shots 150,400,600,1000,1500 SG4JDA …`, y `frames_cmp.py` contra los `frames.tsv` de arriba tiene que dar 0 distintas.

### Límites y plan B
- **Se romperá** con la próxima subida de soname de ffmpeg (`libavcodec.so.63`), Qt6, glslang/SPIRV-Tools (el
  `libSPIRV-Tools-opt.so` ni siquiera lleva versión), SFML o mbedtls: `dolphin_nogui.sh version` lo dice (`ldd`). También si
  falta la copia de `build/oracle/pkg/` y `paccache` limpia la caché (el `setup` la busca allí).
- **Plan B:** compilar el nogui de upstream fijado a la etiqueta `2606` en `~/Projects/scon4-oracle` (30-60 min, lo lanza el
  usuario), con las dependencias propias de `Externals/` y sin lo que no hace falta (opciones a comprobar al compilar:
  `-DENABLE_QT=OFF -DENABLE_NOGUI=ON -DLINUX_LOCAL_DEV=ON -DENCODE_FRAMEDUMPS=OFF -DUSE_DISCORD_PRESENCE=OFF
  -DENABLE_ANALYTICS=OFF`; sin `ENCODE_FRAMEDUMPS` desaparece ffmpeg y las PNG siguen saliendo por libspng). Se usa con
  `DOLPHIN_NOGUI=…/dolphin-emu-nogui` y, con `LINUX_LOCAL_DEV`, `DOLPHIN_SYS_TARGET` = el `Sys/` junto al binario (o
  `--no-sys` si ya lo encuentra solo). Al cambiar de binario hay que rehacer las referencias y comprobar el determinismo.
- Las imágenes son de Dolphin, no de la consola: Vulkan a 1× con `ForceTrueColor` (sin el *dithering* de 6 bits del EFB) y la
  copia del XFB a 640×480. Valen como referencia del port (puerta de imagen de T7.18), no como verdad de hardware.
- El estado del juego con Vulkan **no es el mismo** que con `--video Null` (T4.6 s3): las trazas que se comparen con
  imágenes, siempre con Vulkan.

### Pendiente fuera de este guion
- `dolphin_run.sh` sigue llamando a `dolphin-emu-nogui` del sistema (que ya no existe) y acaba con un `kill -9` a **todos**
  los `dolphin-emu` del usuario; sus modos con Qt (`replay`, `play`) no aíslan `HOME` ni apagan Discord, así que escriben en
  `~/.local/share/applications` y en `mimeapps.list`. Conviene que use este guion (o su receta) para `headless`.

## Oráculo de imagen de un .dff: el FIFO Player de Dolphin (T7.10)
<!-- RKO (24/10/26 20:15) — T7.10: dolphin_nogui.sh con .dff, dffview por lotes sin ventana e img_cmp.py (informe de B) -->
- **`tools/oracle/dolphin_nogui.sh run [--dff-frames L] [--dff-bucle] F.dff SALIDA`**: si la «ISO» es un .dff, Dolphin 2606 lo arranca
  con su FIFO Player («Booting DFF» en el log). Una sola pasada por defecto (`Dolphin.FifoPlayer.LoopReplay=False`,
  `EarlyMemoryUpdates=False` explícito); la imagen k es el frame k−1 del .dff (`frames_map.tsv`: imagen, frame_dff, pasada).
  `--dff-frames 0,15,30,45` o `0-59/5` guarda solo esos frames; `--dff-bucle` repite la grabación (imagen k = frame (k−1) mod n). Lee
  la cabecera: se niega si la versión mínima del lector es > 6 (el FIFO Player del 2606 es de la versión 6: abre 5, 6 o 7 con mínima ≤ 6,
  y las imágenes no cambian) y cuenta las copias al XFB con `dff_info` (`DFF_INFO`). Sale con 1 si Dolphin no arranca o no vuelca
  ninguna imagen. 0,7-1,5 s por 60 frames; determinista (60/60 imágenes idénticas entre pasadas).
- **`dffview F.dff --oculta --lote L --capturas DIR [--escala K] [--datos DIR]`** (build con ventana): una pasada sin limitador que
  captura los frames de L (`DIR/<base>_fNNN.png`, el EFB) y sale; con `--oculta` la ventana de SDL no llega a mostrarse (se tapa
  `SDL_ShowWindow`, se suelta la superficie y el frame se empieza a mano: `aurora_update` se bloquea en `SDL_WaitEvent` con la ventana
  oculta). `--escala K` = resolución interna K×640×480 (1 por defecto en lote/oculta). **Comparar siempre a escala fija**: con la de la
  ventana, la captura cambia con el tamaño que dé Hyprland (las capturas de T7.6 no valen como referencia: escala de ventana y 2 px de
  desfase). Diagnóstico: `--quitar-dibujos A-B` (dibujos a NOP, para bisecar qué dibujo pinta una zona) y `--xf-inicio DIR:W,…`.
- **`tools/oracle/img_cmp.py A B [--frames L] [--salida DIR] [--zonas 4x4] [--desp K] [--alinear DX,DY] [--umbral 8] [--min-ssim S]`**:
  PSNR (3 canales) y SSIM de Wang sobre la luma BT.601 (gaussiana σ 1,5, 11×11), globales y por zonas, con la peor zona; `--desp K`
  busca el desfase entero de mejor PSNR (así salió el +2,+2 del viewport de aurora); avisa si una imagen es de un solo color (dos negras
  dan PSNR ∞). A/B: un PNG, una salida de dolphin_nogui (por `frames_map.tsv`) o una carpeta de capturas de dffview. En GNT4/SCON4 el
  EFB de dffview y el XFB de Dolphin miden 640×480 y se comparan píxel a píxel. Salida: `informe.tsv` y `cmp_*_fNNN.png` (A | B |
  diferencias ×4). Python puro (lector de PNG con zlib): lanzarlo con `tools/aislar.sh -m 4G`.
- **Referencias** (en build/, no versionadas): los 60 frames de Dolphin de las dos grabaciones del usuario de T7.6
  (`build/t710/b/ref/{titulo,combate}`) y la primera imagen del port (`build/t710/b/primera/final-v3/`).
- **Cifras** (dffview frente a Dolphin, mismo .dff): grabaciones del usuario tras el arreglo del viewport, título SSIM 0,996 y
  combate 0,962-0,972 (antes 0,44 y 0,38-0,40); .dff del port, menú 0,988-0,990 y combate 0,985-0,989. Lo que queda: bordes de
  sprites 2D y del HUD (filtrado o reglas de rasterizado) y la banda del agua del combate del usuario (SSIM por zona 0,87-0,93).

<!-- RKO (06/11/26 07:09) — T7.15 -->
## Mando anclado y semilla forzada en Dolphin (T7.15)

Contrato: `tools/pad/ANCLAS.md` (v2). Lo comparten `padgen.py`, el port (`SCON4_PAD_REPLAY`, `SCON4_SEED`) y el T-DOL.

- **Ganchos nuevos de `tools/hookpatch.py`:**
  - `seed_random@seed[=0xHEX]`: fija r3 (en el marco guardado: lo repone el `lmw`) y escribe `SEED 0x%08X`.
  - `HSD_PadRenewMasterStatus@pad_replay=T.bin`: lee la tabla binaria **ANC2** (`padgen.py G.pad --anclada-bin T.bin`), evalúa las
    anclas (escena, modo, menú, `mem=`) y escribe `ANCLA k f=F escena=E modo=M`, `ANCLA-SALTADA k` y `ANCLA-FALLO k` con el mismo texto
    que el port. Fuera de los segmentos, reposo; tras un FALLO, nada.
- **Dónde va la tabla (`--tabla auto|hueco|alta`):** por defecto en el hueco de la sección (≈ 4,1 KB libres con los ganchos de
  `alinear.hooks`: ≈ 250 segmentos de un mando). Si no cabe, en 0x81700000 escrita con un parche [OnFrame]. **0x81700000 no es una
  reserva:** es la cola del montón de HSD («Arena: 0x8028c580 - 0x817fcc00»); sigue a cero en fd_golpe y sg4_4p, pero un modo que llene
  el montón podría pisarla. Además, el parche [OnFrame] cuesta tiempo: una tabla de 27 KB alarga la ejecución un 19 %.
- **Lanzador:** `tools/aislar.sh -m 4G tools/oracle/tdol_anclado.sh [--seed 0xHEX] [--tabla …] [--hooks F] VERSION T.bin SALIDA
  [--video OGL] [--frames N --shots L …]` (hookpatch + `mkiso.py --fuente` + `dolphin_nogui.sh`). Deja `anclas.txt` (mismo texto que el
  stderr del port) y `anclas.tsv` (ancla, frame, escena, modo, n.º de imagen, HSD_Rand, get_random). Códigos: 3 = ANCLA-FALLO; 4 =
  Dolphin muerto por una señal (antes `dolphin_nogui.sh` salía con 0).
- **Ganchos de alineación** (`tools/tdol/alinear.hooks`): XFB (para `frames_map.tsv`) y LOCK por frame (frame, escena, modo, menú
  [0..3], HSD_Rand 0x80276EF8, get_random 0x80277030). Las referencias salen siempre con estos ganchos.
- **Prueba sin Dolphin:** `tools/tdol/test_pad_anclado.py` (ctest `tdol_pad_anclado`): el stub, ejecutado en un intérprete PowerPC
  mínimo, frente a un modelo de la semántica, con guiones al azar compilados con padgen; caza las mutaciones del stub.
- **Vulkan/RADV cae:** Dolphin 2606 con Vulkan da SIGSEGV en `libvulkan_radeon.so` de forma determinista (imagen ≈ 9011 de 4 Player
  Battle de SCON4, imagen 17026 de un entrenamiento largo, un combate de 3MC); ni ubershaders ni `RADV_DEBUG=nodcc/nohiz` lo evitan.
  **Con `--video OGL`** (radeonsi, sin ventana) no cae, es determinista, el estado del juego es idéntico al de Vulkan y va más rápido.
  **Todas las referencias desde T7.15 van con OGL** (no mezclar referencias de los dos).
- **Lo que no alinea la semilla:** el azar (HSD_Rand) se consume por frame durante las cargas, que duran más en Dolphin: contra la CPU
  el combate sale distinto aunque la semilla y las anclas coincidan. Propuesta para T7.16/T7.22: resembrar HSD_Rand y get_random al
  dispararse un ancla, en los dos lados.
- **Las anclas de escena no absorben las cargas:** la escena cambia antes de que acabe la carga (título de SG4JDA: escena 3 en f=198,
  pero START solo vale hacia f=430). Los guiones llevan esperas largas tras cada ancla (≈ 400-700 frames tras confirmar personaje) y
  `mem=0x80243A20,1` para «luchadores libres» (solo en el primer combate desde el arranque: esa palabra no vuelve a 0).
  <!-- RKO (06/11/26 10:41) — T7.16 --> Precisión de T7.16 (C): esa palabra marca «carga de los personajes acabada». En el entrenamiento
  coincide con «libres»; en 1v1 Fight de SG4JDA se pone a 1 **antes** del vuelo de cámara (port escena6+250, Dolphin +368…+431). En
  los dos casos absorbe la carga: desfase 0 (o +1) estable desde ahí.

### Copias del EFB en Dolphin y en los .dff del port (T7.17)
<!-- RKO (06/11/26 20:54) — T7.17 -->
- **Filtro de copia:** la clave es `Graphics.Enhancements.DisableCopyFilter` (por defecto True: sin filtro); la de `Hacks` no hace nada. En
  Dolphin solo afecta a la copia a VRAM: la copia a RAM siempre lo lleva. Para comparar con `SCON4_VENTANA_ANTIPARPADEO=1`, `-C
  Graphics.Enhancements.DisableCopyFilter=False`.
- **Volcar las copias:** `DumpEFBTarget`/`DumpXFBTarget`. Para medir una copia, compararla con la caja de su propio frame en el mismo lado,
  no con la copia del otro (si no, se mide el dibujo).
- **.dff del port y copias anteriores al rango:** el juego copia la pantalla casi cada frame y la reutiliza (fundidos, estela, aura); la RAM
  del port no tiene esas copias. `SCON4_GXFIFO_DFF_PREVIO=N` las mete en un prólogo (frame 0) y scon4-core avisa del N que hace falta. El
  **FIFO Player dibuja como mucho 10 001 objetos por frame** (FifoPlayer.h, `m_ObjectRangeEnd`): prólogos cortos para Dolphin (9 frames de
  combate van bien; con 40 su frame 0 sale negro).
- Las opciones de `dolphin_nogui.sh` van **antes** del .dff (si no, sale con su «uso»).

### Referencias de imagen manuales y la partida del usuario en Dolphin (T7.16)

- **Muestreo manual:** las referencias de imagen van con `-C Graphics.Hacks.FastTextureSampling=False` (dolphin_nogui.sh,
  tdol_anclado.sh y el FIFO Player): es lo que hace el hardware (el filtro mag/min se elige con el LOD sin recortar). El camino rápido,
  el de por defecto, amplía a bloques los cerezos de Konoha Gates - Night como aurora antes del parche 0003. Los 10 estados de T7.15
  cambian ≤ 0,0006. El Dolphin del usuario (anisotropía 16×, que fuerza LINEAR) no es referencia.
- **La partida del usuario:** se juega con `scon4-core … --ventana --mando --grabar partida.tsv` tras un guion de sesión
  (`tools/pad/ssim/sesion_*.pad`: lleva el juego hasta el ancla y luego manda el mando), `tools/verify/grabacion.py GUION.pad
  partida.tsv --port-err sesion.err --salida BASE` la convierte en tabla anclada (`BASE.anc` para el port, `BASE.bin` para
  `tdol_anclado.sh`) y Dolphin la repite con la misma semilla. Órdenes y la sesión del 06/11/26 en docs/verify/combate.md. En SCON4 hacen
  falta los mandos de los puertos que conecta el guion; desde T7.16 esos puertos siguen conectados en el vivo hasta que un mando los tome.
