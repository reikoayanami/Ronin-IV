<!-- RKO (22/10/26 19:26) — T7.2: aurora fijada y la primera ventana del port (clave «ventana») -->
<!-- RKO (11/11/26 18:36) — T7.20: §7 espera híbrida, monitor a 59,94 Hz, vsync experimental, p99 y semilla; §4/§8/§9/§10 al día -->
# T7.2 · aurora fijada y la primera ventana

`scon4-core --ventana` abre una ventana de aurora titulada «SCON4». En cada retrace de VI del juego presenta un frame que
solo borra la pantalla a un color, y ese color va dando la vuelta al círculo de tonos con el frame lógico (una vuelta cada
3 s). El framebuffer lógico es de 640×480: aurora lo dibuja a la resolución de la ventana, en 4:3 y con bandas negras a
los lados. El ritmo lo
marca un limitador propio a 59,94 Hz con el reloj del host y sin vsync (ADR 006). La ventana no toca la simulación:
los hashes de `SCON4_PAD_LOG` (col. 6 y 7) salen idénticos frame a frame con y sin ventana, en vscom y en un escenario de
SCON4.

Sin la opción de CMake, el port es el de siempre: el preset `linux-gcc` no baja ni compila nada de aurora, usa las
mismas banderas y pasa sus 45 tests.

## 1. Compilar y lanzar

```
cd port
cmake --preset linux-gcc-ventana                # baja aurora (espejo local) y Dawn precompilado; ~5 s
cmake --build --preset linux-gcc-ventana        # 4 hilos; el port entero + aurora, ~50 s desde cero
cd ..
SCON4_UNIMPL=tolerant build/port-linux-gcc-ventana/scon4-core boot orig/G4NJDA/G4NJDA.iso --ventana
```

<!-- RKO (06/11/26 10:41) — T7.16 (R) -->
- **`SCON4_UNIMPL=tolerant` hace falta**: sin ella el port aborta al arrancar («UNIMPL (estricto): OSRegisterVersion, llamada desde
  GXInit», código 134), con ventana y sin ella. Pendiente: que `--ventana` la ponga por defecto, como hsdview.

- **Preset `linux-gcc-ventana`**: hereda de `linux-gcc` y añade `SCON4_VENTANA=ON` y `g++`. El binario queda en
  `build/port-linux-gcc-ventana/` (unos 70 MB, frente a 25 MB sin ventana, por Dawn enlazado en estático).
- **Abrir la ventana**: con `--ventana` (en cualquier posición) o con `SCON4_VENTANA=1`. Sin ninguno de los dos, este
  binario se comporta como el de `linux-gcc` (comprobado con los hashes, §6). El binario sin ventana rechaza las dos
  formas con «compilado sin ventana».
- **Con los guiones de mando**: `tools/framedata/run_fd.sh` sirve tal cual, por ejemplo
  `BIN=build/port-linux-gcc-ventana/scon4-core EXTRA="SCON4_VENTANA=1" tools/framedata/run_fd.sh tools/pad/vscom.pad SALIDA 3000`.
- **Cerrar** la ventana termina el port limpiamente: aurora se apaga, sale el informe del ritmo y el código de salida
  es 0. Con `SCON4_MAX_FRAMES` sale con 4, como siempre, y la ventana se cierra en el `atexit`.

| Variable / opción | Qué hace |
|---|---|
| `--ventana`, `SCON4_VENTANA=1` | Abre la ventana (`0` o vacía = no) |
| `SCON4_VENTANA_DIR=carpeta` | Carpeta de datos de aurora (`user/` y `cache/`). Por defecto, `<carpeta del ejecutable>/scon4-ventana`, dentro de `build/` |
| `SCON4_VENTANA_TSV=fichero` | Al cerrar, una fila por frame con las marcas de tiempo del limitador (§7) |
| `SCON4_AURORA_BACKEND=nulo\|vulkan\|auto` | <!-- RKO (07/11/26 10:59) — T7.19 --> Backend de aurora: Null de Dawn (sin GPU), Vulkan forzado o, por defecto, el que elija aurora (§10, «Desde T7.19») |
| CMake `SCON4_DAWN_PAQUETE=…tar.gz` | Copia local del paquete de Dawn. Se comprueba con el mismo sha256; vacía = se baja de GitHub |
| CMake `SCON4_AURORA_REPO=…` | Origen de aurora. Por defecto, el espejo `~/Projects/scon4-mirrors/aurora.git` si existe; si no, `https://github.com/encounter/aurora.git` |

## 2. aurora fijada: el SHA y por qué

**`8e356df6ea1882bbcd551d0b913ff4993cfab309`**: el `main` del espejo refrescado, del 20/10/26 («Add stubs for
unimplemented GX SDK functions», #276). Lleva 36 commits más que el `08122911` que probó T5.74.

- **Es el más reciente y sus `gx_fifo_tests` pasan: 232/232.** En `08122911` eran 204; entre las nuevas están las 23
  de `AuroraReadbackTest`. Pasan también con nuestro parche aplicado (§4). No ha hecho falta buscar hacia atrás.
- **Pide el mismo Dawn** (`v20260807.225922`) que el commit anterior, así que el paquete y el hash de T5.74 valen tal
  cual.
- **Qué traen los 36 commits:** sobre todo arreglos de GX (TEV, texgen, LOD, scissor offset, matrices de normales
  indexadas), la API `aurora::gfx::readback` (útil para capturar el frame en la verificación, T7.18), un `LruCache` de
  texturas, los módulos `aurora::input` y `aurora::binding`, y stubs de funciones GX que faltaban.
- Medido aquí, con 4 hilos y `nice 10`: configurar aurora, 5 s; compilar `gx_fifo_tests`, 21 s. La build del preset
  con ventana tarda 47 s desde cero, frente a 23 s la de `linux-gcc`: aurora y sus dependencias añaden unos 25 s.

**Cómo se integra** (`port/src/gfx/CMakeLists.txt`), solo con `SCON4_VENTANA=ON`:
- `FetchContent_Declare(aurora GIT_REPOSITORY <espejo> GIT_TAG <SHA> UPDATE_DISCONNECTED TRUE PATCH_COMMAND … EXCLUDE_FROM_ALL SYSTEM)`.
  El espejo es de solo lectura: FetchContent lo clona en `build/port-linux-gcc-ventana/_deps/aurora-src`. Como
  alternativa, `-DSCON4_AURORA_REPO=https://github.com/encounter/aurora.git` con el mismo SHA.
- Opciones de aurora: `AURORA_SDL3_PROVIDER=system` y `AURORA_SDL3_LINKAGE=shared` (el SDL3 3.4.18 del sistema),
  `AURORA_DAWN_PROVIDER=package`, y fuera DVD, CARD, THP, RmlUi, pruebas y ejemplos.
- **Las banderas de directorio del port** (`-Wall -Wextra -ffp-contract=off -fwrapv -fno-strict-aliasing -fPIC` y
  `-no-pie`) no llegan a aurora: el subdirectorio vacía `COMPILE_OPTIONS` y `LINK_OPTIONS` antes de
  `FetchContent_MakeAvailable`. El código del juego y del SO se compila con las mismas banderas que en `linux-gcc`
  (comprobado en `build.ninja`).
- `enable_language(CXX)` solo con la opción: sin ventana, el proyecto sigue siendo `C ASM`.
- Bajadas al configurar (con hash): Dawn (9,9 MB), xxhash, imgui y Tracy. Del sistema: SDL3, abseil, fmt, libpng,
  FreeType, sqlite3, zstd y zlib.
<!-- RKO (22/10/26 19:50) — T7.2 (rev-ventana): qué pasa sin red -->
- **Sin red** (probado con `unshare -rn`, build/t72/rev-ventana):
  - Una build ya configurada compila entera sin red. aurora sale del espejo local, y lo bajado se queda en `_deps/`.
  - **Configurar desde cero sin red falla**, aunque se pase `-DSCON4_DAWN_PAQUETE`: xxhash, imgui y Tracy se bajan
    de GitHub.
  - Para configurar sin red, se reutilizan las fuentes de otra build con
    `-DFETCHCONTENT_SOURCE_DIR_<NOMBRE>=…/_deps/<nombre>-src` (`AURORA`, `DAWN_PREBUILT`, `XXHASH`, `IMGUI`, `TRACY`).
    Así FetchContent no comprueba ni el SHA ni el hash: usa lo que haya en esas carpetas, y la de aurora tiene que
    estar ya parcheada.

## 3. Dawn precompilado

- Paquete `dawn-linux-x86_64.tar.gz` de `encounter/dawn` `v20260807.225922`, sha256
  `2a4523426ab9b3a8970b4e151c3b005304ad37c2c01bcff80c78fffe486fc768` (9 891 520 B).
- Se declara `FetchContent_Declare(dawn_prebuilt URL … URL_HASH SHA256=…)` **antes** que aurora. En FetchContent gana
  la primera declaración, así que aurora usa la nuestra, con hash; la suya no lo lleva.
- Con `-DSCON4_DAWN_PAQUETE=ruta` se usa una copia local (`file://`) con el mismo hash. Hay una en
  `build/t72/ventana/deps/dawn-linux-x86_64-v20260807.225922.tar.gz`, copiada de la descarga de T5.74. Probado: con esa
  copia configura, y con otro `.tar.gz` falla con «SHA256 hash of … does not match expected value».
- Si aurora pide otra versión de Dawn, la configuración se para con un error que dice qué actualizar.
- Solo está fijado el paquete de linux-x86_64. Para Windows (F9) o aarch64 hay que añadir el nombre y el sha256 en
  `port/src/gfx/CMakeLists.txt`.

## 4. Parches (`patches/aurora/`)

Hay uno: **`0001-separar-api-c-de-gx-y-vi.patch`**, el «parche 1» que preveía `imagen.md` §3.2.

**Por qué hace falta.** aurora mete en la misma biblioteca `aurora_gx` dos cosas:
- la API C de GX (`lib/dolphin/gx/*.cpp`: `GXSetCopyClear`, `GXCopyDisp`, …);
- el decodificador de la FIFO y el render.

El decodificador llama a dos funciones que viven en ficheros de la API:
- `aurora::gx::copy_tex`, que llama `regs.cpp` y vive en `GXFrameBuffer.cpp`;
- `GXGetTexBufferSize`, que usa `texture_replacement.cpp`.

Además, `lib/gx/gx.cpp` necesita `aurora::vi::configured_fb_size`, que vive en el mismo fichero que `VIInit` y
`VIConfigure`.

Con eso, al enlazar el render se arrastran objetos que definen `GX*` y `VI*`, y esos símbolos ya los define el port
(`port/src/os/gx.c` y `vi.c`). El resultado es un error de símbolo duplicado o, peor, aurora llamando a las funciones del
port.

**Qué cambia el parche:**
- **`aurora_gx_core`** (biblioteca nueva): `lib/gx` y `lib/gfx`, sin nada de `lib/dolphin/gx`. `aurora_gx` pasa a ser
  la API C encima de `aurora_gx_core`, como antes, para quien la use (pruebas de aurora, `aurora_gd`).
- **`lib/gx/gx_shared.cpp`** (nuevo): recibe `copy_tex` y `tex_buffer_size`, que es el cuerpo de `GXGetTexBufferSize`;
  `GXGetTexBufferSize` ahora llama a `tex_buffer_size`.
- **`lib/dolphin/vi/vi_state.cpp`** (nuevo, dentro de `aurora_core`): recibe el estado de VI que usa el render.
  `aurora_vi` queda solo con la API C.
- **Pruebas de aurora:** `gx_fifo_tests` compila `gx_shared.cpp`, y el grupo de enlace de `pad_adapter_tests` incluye
  `aurora_gx_core`.

**Sin cambios de comportamiento:** `gx_fifo_tests` da 232/232 con y sin el parche
(`build/t72/ventana/run_fifo_tests-8e356df*.log`). Tras enlazar, ningún símbolo que importen `aurora_core` o
`aurora_gx_core` lo define el port, y ningún símbolo se define en los dos lados (comprobado con `nm`, incluido Dawn).

**Cómo se aplica.** `patches/aurora/aplicar.cmake` es el `PATCH_COMMAND`. Aplica `*.patch` en orden con `git apply` y
se salta los que ya están aplicados (lo comprueba con `git apply --reverse --check`). La huella sha256 de los parches va
en la orden, así que si cambian, CMake vuelve a lanzar el paso. Si un parche cambia después de haberse aplicado, el
script no puede deshacerlo y lo dice: hay que volver a bajar aurora (§5).

<!-- RKO (22/10/26 19:50) — T7.2 (rev-ventana): licencia del parche -->
**Licencia.** El parche lleva código de aurora (MIT): el contexto y las funciones que mueve. Por eso tiene su fila en
`docs/PROVENANCE.md` y el aviso MIT original en `patches/aurora/LICENSE-aurora.txt`. Cada parche nuevo de
`patches/aurora/` necesita también su fila.

<!-- RKO (11/11/26 18:36) — T7.20 -->
**Desde T7.20 son nueve** (0001-0009; cada uno explica su porqué en la cabecera y tiene su fila en
`docs/PROVENANCE.md`). El **0009** (`0009-liberar-globales-de-gx-al-cerrar.patch`) hace que `gx::shutdown` libere todos los
globales de WebGPU de `lib/gx/gx.cpp`. Sin él, con MangoHUD, la salida caía (§10).

## 5. Actualizar aurora

1. `tools/mirrors.sh` para refrescar el espejo, y `git -C ~/Projects/scon4-mirrors/aurora.git log --oneline <SHA>..main`
   para ver qué ha entrado.
2. Clonar el candidato en `build/…`, aplicarle los parches (`git apply patches/aurora/*.patch`) y pasar sus
   `gx_fifo_tests`. Esta es la configuración usada (la del parche más estas opciones):
   ```
   cmake -S aurora -B aurora-build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DAURORA_SDL3_PROVIDER=system \
         -DAURORA_DAWN_PROVIDER=package -DAURORA_DAWN_PACKAGE_URL=file://<copia de Dawn> \
         -DAURORA_ENABLE_DVD=OFF -DAURORA_ENABLE_CARD=OFF -DAURORA_ENABLE_THP=OFF -DAURORA_ENABLE_TESTS=ON
   nice -n 10 ninja -C aurora-build -j4 gx_fifo_tests && aurora-build/tests/gx_fifo_tests
   ```
   Si no pasan, retroceder commit a commit hasta el más reciente que pase. Si un parche no se aplica, rehacerlo sobre el
   nuevo commit: hoy toca `cmake/aurora_gx.cmake`, `GXFrameBuffer.cpp`, `GXTexture.cpp`, `vi.cpp`,
   `texture_replacement.cpp`, `gx.hpp` y `tests/CMakeLists.txt`.
3. Cambiar `SCON4_AURORA_SHA` en `port/src/gfx/CMakeLists.txt`. Si `cmake/AuroraDependencyVersions.cmake` pide otro
   Dawn, cambiar también `SCON4_DAWN_VERSION` y el sha256 (sale en la página de la release o con `sha256sum`).
4. Volver a bajar: borrar `build/port-linux-gcc-ventana/_deps/aurora-*`, o la build entera, y configurar.
   `UPDATE_DISCONNECTED` hace que FetchContent no vuelva al espejo por su cuenta.
5. Repetir la prueba de determinismo del §6 (vscom y un escenario de SCON4, con y sin ventana) y anotar el SHA aquí.

## 6. Nada de la ventana entra en la simulación

<!-- RKO (05/11/26 21:15) — T7.14: el enganche y la pila de T7.2 ya no existen -->
**Desde T7.14 (bucle real), el enganche es otro.** Ya no hay `--wrap=VISetPostRetraceCallback`, ni trampolín, ni pila
`ucontext`, ni borrado a color:
- **Dónde se engancha:** la ventana es un diagnóstico más de la FIFO del port (`gxfifo_diag_anadir`), que se llama en el
  límite de frame, la copia al XFB (`GXCopyDisp`). `scon4_core.c` llama a `ventana_preparar_fifo` antes de
  `gxfifo_entorno` y a `ventana_abrir(NULL, visor)` después. `--ventana` pone `SCON4_GXFIFO=bufer` si no está, y
  rechaza `descartar` y `SCON4_GXFIFO_LIMITE=pad`.
- **En qué pila:** `gos_host_call` (`port/include/os/gos_host.h`, `port/src/os/gos_host.c`): una sola corrutina del
  host con 8 MiB de pila en el montón (mmap con página de guarda), con el cambio de contexto de `coro.h`; el host corre
  sin FTZ y el juego recupera su entorno de coma flotante intacto. Unos 24 ns por llamada. La usan también la entrada
  (`entrada.c`), el visor 2D y hsdview; `input/pila_host.c` y `hsdview/hsdv_pila.c` con `ucontext` desaparecieron.
- **Qué hace el host en cada copia:** eventos; empezar el frame de aurora (sin superficie si está oculta o minimizada);
  `gxtrad_frame` sobre la FIFO entera con la RAM viva; la captura, si toca; el limitador; `aurora_end_frame`, cuyo
  drain deja la RAM leída antes de volver al juego. Lo que el host necesita escribir (`VaFrame`) es estático, nunca un
  local en la pila del juego.
- **La prueba (T7.14):** los 75 escenarios con `--ventana` oculta y sin ella dan las columnas 6 y 7 de SCON4_PAD_LOG
  iguales a T5.80 (1 106 315 frames) y la misma FIFO por frame (1 106 505 copias, 0 errores de gxdec). Detalle en
  `docs/f7/imagen.md` §17.

Lo que sigue es el diseño de T7.2, que se conserva como historia (el mapa de versiones, `srand` y `--exclude-libs`
siguen vigentes).

**Cómo se enganchaba sin tocar `vi.c` (T7.2-T7.13).** El juego registra su callback de post-retrace en `HSD_VIInit`.
`scon4-core` se enlaza con `-Wl,--wrap=VISetPostRetraceCallback` (solo con `SCON4_VENTANA=ON`):
- **Con la ventana abierta**, el envoltorio (`port/src/gfx/ventana.c`) registra en `vi.c` un trampolín, que llama al
  callback del juego y después a la ventana.
- **Mismo orden de efectos.** Llama a la función real, con su `OSDisableInterrupts`/`OSRestoreInterrupts`, así que el
  `busy_tick` y el tiempo virtual son los mismos.
- **Mismo valor de retorno** que sin ventana.
- **Sin ventana**, pasa la llamada tal cual.

**Pila y reloj del host:**
- **Pila propia.** El retrace llega dentro de `fire_due_alarms`, en la corrutina de un hilo del juego (256 KiB en la RAM
  de consola). Todo lo de aurora, SDL, Dawn y Mesa corre en un contexto `ucontext` con 8 MiB de pila del host.
  `swapcontext` guarda y repone el entorno de coma flotante: el MXCSR con el FTZ del modo NI vuelve intacto al juego, y
  aurora corre con el del host. Así, aurora no escribe nada en la zona de pilas de corrutina de la RAM de consola.
- **El reloj del host no llega al juego:** solo lo leen el limitador y las medidas. Los eventos de la ventana solo
  pueden pedir el cierre.
- **`srand` no se exporta.** `-rdynamic` exportaba el `srand` del juego (`port/src/os/msl.c`, que escribe la semilla en
  0x80276B78), y `libLLVM`, que se carga con RADV, importa `srand`. Una llamada suya habría escrito en la RAM de consola.
  En la build con ventana, `port/src/gfx/scon4-core-ventana.map` lo deja local.
- **Tampoco se exporta lo de Dawn y aurora** (`--exclude-libs`). Dawn trae su propio SPIRV-Tools, que habría
  interceptado las 687 funciones del `libSPIRV-Tools.so` que carga RADV.

  Con los dos cambios, la tabla dinámica es la de `linux-gcc` menos `srand` y más `stderr`, y no comparte ningún
  nombre con las bibliotecas que se cargan (RADV, LLVM, SPIRV-Tools, Wayland, libdecor, capas de Vulkan; comprobado con
  `nm -D`).
  <!-- RKO (22/10/26 19:50) — T7.2 (rev-ventana): stderr, DVDClose y el enlace estático -->
  - **`stderr`** es la copia de la variable de libc que crea una relocalización COPY: el código de la ventana se compila
    sin `-fPIC`. Es la misma variable de libc, no una del juego, así que no hay que esconderla.
  - **Contra todo `/usr/lib`** (4963 bibliotecas, no solo las cargadas) solo chocan además `main` y `DVDClose`:
    - `main` la importa `libpulse`, y que se exporte es lo normal con `-rdynamic`;
    - `DVDClose` la importan `libdvdnav` y `libavformat` (ffmpeg). Ninguna de las dos se carga hoy, pero si un día
      entra ffmpeg (vídeo, captura), el `DVDClose` del port interceptaría el suyo: habría que añadirlo al mapa de
      versiones.
  - **En el enlace estático tampoco hay cruces.** Ningún símbolo global se define a la vez en `libscon4_{game,os,gen,guest}.a`
    y en aurora, Dawn, imgui, Tracy o xxhash. Ninguna de esas bibliotecas importa algo que defina el port. El mapa de
    versiones solo actúa sobre la tabla dinámica, así que esto había que comprobarlo aparte.

**La prueba.** 3000 frames de cada escenario, con `SCON4_PAD_HEAP=60` (50 frames con hash del montón) y
`tools/framedata/run_fd.sh`:

| Escenario | Comparación | Filas | Distintas (col. 6 / col. 7) |
|---|---|---:|---:|
| `vscom.pad` (G4NJDA) | `linux-gcc` frente a `linux-gcc-ventana` sin ventana | 2997 | 0 / 0 |
| `vscom.pad` (G4NJDA) | sin ventana frente a con ventana | 2997 | 0 / 0 |
| `sg4_vscom.pad` (SG4JDA) | `linux-gcc` frente a `linux-gcc-ventana` sin ventana | 2997 | 0 / 0 |
| `sg4_vscom.pad` (SG4JDA) | sin ventana frente a con ventana | 2997 | 0 / 0 |

En vscom, además, el volcado de frame data (`.fd.tsv`) y el informe de UNIMPL salen idénticos byte a byte. Los
ficheros están en `build/t72/ventana/det/`, y `build/t72/ventana/pruebas/cmp_frames.py` hace la comparación.

Después de esas ejecuciones solo cambiaron el informe del ritmo y el ajuste 4:3 de aurora. Con el binario final, otros
600 frames de vscom con ventana dan 0 filas distintas de 597 (`vscom_final`).

## 7. El ritmo medido

<!-- RKO (11/11/26 18:36) — T7.20 -->
**Desde T7.20: espera híbrida, monitor a 59,94 Hz y p99 del frame.**

**La espera híbrida** (`aurora_comun.cpp`, sección «reloj»). El limitador duerme con `clock_nanosleep` hasta el límite menos
`SCON4_VENTANA_ESPERA` (µs, 0-16000; **500 por defecto**; 0 = solo dormir, lo de T7.2-T7.19) y espera activa el resto
(`_mm_pause` en x86, `yield` en ARM). Vale también para dffview y hsdview (`ac::Limitador`). Barrido de A (oculta,
limitador, `nice 10`, escritorio en uso; vscom, sg4_vscom y sg4_4p, 3000 frames):

| Margen | \|intervalo − periodo\| p99 | Retraso p99 | Espera activa (de un núcleo) |
|---:|---|---|---:|
| 0 | 238-272 µs | 232-234 µs | 0 % |
| 200 | 93-114 | 33-45 | 1,1 % |
| 300 | 30-40 | 1,8-8 | 1,7 % |
| **500** | **3,1-6,4** | **0,2-4** | **2,9 %** |
| 1000 | 0,1 | 0,2 | 5,9 % |

Con la CPU disputada (el port en 4 hilos y otros 4 al 50 %), 500 deja el p99 en 290-350 µs (0: 830-900) y hace falta 1000:
ahí, subir la variable. Lo que queda por encima del margen es el hilo expulsado mientras gira.

**Sesión con el usuario** (11/11/26; ventana visible a pantalla del usuario, MangoHUD, `combate_sg4_efectos`, caché caliente;
`build/t720/b/sesion.sh`, salidas en `build/t720/sesion/`):

| Modo | Retraso p99 del despertar (máx.) | > 100 µs | CPU del hilo principal | Copias > 16,68 ms | MangoHUD a > 2 ms del periodo |
|---|---|---|---:|---:|---:|
| `espera0`: 99,65 Hz, solo dormir | 27,3 µs (221) | 1 de 7195 | 10,9 % | 4 | 8 |
| `limitador`: 99,65 Hz, 500 µs | **4,0 µs (14)** | **0 de 14 995** | 15,6 % | 4 | 8 |
| `monitor`: 59,94 Hz con vsync | 0,1 µs (16) | 0 | 16,0 % | **148** (146 de aurora) | 147 |
| `monitor-sinvsync`: 59,94 Hz | 0,1 µs (170) | 1 de 14 996 | 15,6 % | 3 | 6 |

- **A la vista, los cuatro iguales.** El usuario no vio diferencia entre 99,65 y 59,94 Hz ni los atascos del vsync (cayeron
  en tramos de imagen quieta).
- **El despertar tardío depende del día:** en T7.2 y en las sesiones de T7.16-T7.17 era de 230-340 µs; ese día, con solo
  dormir, 27 µs. La espera lo deja en pocos µs en cualquier caso.
- Las 4 copias lentas de los modos sin vsync son el arranque (417 ms), la primera copia, la carga del frame 94 (`LZS_Encode`,
  22,7 ms, del juego) y una de aurora de 17 ms.

**p99 del frame con imagen (punto 20 de la ADR 006): se cumple.** A, con los 74 escenarios de T5.80 que se pueden medir
(sg4_modo_3mc_score cae con rc 139, del juego, como en T5.80 y T7.19), Vulkan, ventana oculta y caché caliente:
- en conjunto, **p99 6,58 ms** y p99,9 7,29 ms; por escenario, p99 de 1,84 a 7,12 ms;
- 219 copias de 1 098 926 (0,02 %) pasan de 16,6 ms y **ninguna es de aurora**: 209 son `LZS_Encode` al entrar al menú
  (descomprime un FPACK en un frame, 22-23 ms, código del juego) y 10 la primera copia de algunos escenarios (20-33 ms);
- con el EFB a 2,25× (la escala de la ventana visible) el coste del hilo principal no cambia y no aparecen pipelines nuevos.

Tabla por escenario en `build/t720/a/tablas75.md`.

**La caché fría y la semilla.** Con una carpeta de datos nueva hay de 2 a 35 tirones de aurora por escenario (17-470 ms; 963
en total, 26,5 s de exceso sobre el periodo). aurora ya precompila al arrancar, en segundo plano, todo lo que tiene en su base
de configuraciones; lo único que hace fría una carpeta nueva es que esa base está vacía. Una **semilla**
`initial_pipeline_cache.db` junto al ejecutable (aurora la funde en su base: «609 rows merged») da **0 tirones** con una
carpeta nueva (R: chr_vs_sik_cho de 7 tirones a 0, fd_bloqueo_sg4 de 6 a 0, sg4_modo20 de 3 a 0; p99,9 de 22,8-61,7 ms a
5,6-7,3 ms). La genera `tools/pipelines_semilla.sh`:
- `desde DATOS…` funde las bases de carpetas de datos existentes;
- `[--datos DIR] [--frames N] ejecutar ESC…|--todos` ejecuta escenarios ocultos;
- por defecto escribe `<carpeta del binario>/initial_pipeline_cache.db` y se niega a escribir en una ruta que git no
  ignore: sale de ejecutar el juego y **no se versiona**.

Empaquetarla con el port queda propuesto.

**`SCON4_VENTANA_MONITOR=59.94`** (`monitor.c`). Con Hyprland y la ventana visible, antes de crear la ventana:
- **El monitor:** el de la ventana si `hyprctl clients -j` ya la lista; si no, el enfocado; si no hay ninguno enfocado y solo
  hay uno, ese.
- **El cambio:** lo pasa a su modo de ≈59,94 Hz a la misma resolución con `hyprctl keyword monitor`, sin tocar ningún fichero,
  y lo comprueba con `monitors -j`.
- **La vuelta, por cualquier salida:**
  - salida normal: `atexit`;
  - si el juego muere sin pasar por `exit` (Ctrl+C, SIGTERM, kill -9, caída): un **guardián**. Es un hijo creado antes de
    cualquier hilo, en su propia sesión, que espera en un socket y solo usa llamadas seguras en señales. Con el padre
    muerto, espera 300 ms antes de restaurar, por si el `keyword` del cambio sigue en vuelo;
  - si muere el guardián, el propio proceso al salir.
- **Sin cubrir:** que maten los dos a la vez con kill -9 (o que systemd-oomd mate el cgroup entero). Ahí, `hyprctl reload`.
- **El cerrojo:** un socket abstracto por sesión de Hyprland, sin fichero, impide que un segundo proceso tome 59,94 como
  «lo de antes».
- **Cuándo no hace nada:** sin Hyprland, sin el modo, o si hyprctl falla o tarda más de 3 s: avisa y sigue sin cambiar nada.
  Con la ventana oculta tampoco hace nada.
- **Validación previa:** `SCON4_VENTANA_VSYNC` y `SCON4_VENTANA_ESPERA` se validan antes del cambio, así que una errata no
  cambia el monitor.
- **En la sesión:**
  - **4/4 salidas devuelven DP-3 exacto**: tope de frames, Ctrl+C, kill -9 del juego y kill -9 del guardián;
  - se compararon resolución, refresco, posición, escala, transformación y vrr;
  - el modo medido es 59,939407 Hz (−10,9 ppm frente a 60000/1001).
- **Las pruebas:** `SCON4_HYPRCTL=RUTA` usa otro hyprctl. El ctest `monitor_hyprctl` (21 casos con `port/tests/hyprctl_falso.py`)
  prueba cada camino de salida y los fallos.

**`SCON4_VENTANA_VSYNC` (experimental; 0 por defecto, también a 59,94 Hz).** Con `1`/`drm`:
- **Cómo funciona:**
  - aurora usa FIFO;
  - el limitador va atado al vblank real del monitor, leído por DRM (`DRM_IOCTL_CRTC_GET_SEQUENCE` sobre `/dev/dri/cardN`
    en `O_RDONLY`, sin ser maestro, ~1 µs; `vblank.c`);
  - la copia del retrace r se presenta en vblank(n0 + r − r0) − `SCON4_VENTANA_VSYNC_MARGEN` (µs, 500-15000; 5000).
- **Por qué no basta con FIFO:**
  - con fifo-v1 en Hyprland, Mesa no bloquea al presentar, solo con la cola llena (50-65 ms de latencia);
  - el cristal de la tarjeta va a −9/−12 ppm del `CLOCK_MONOTONIC`, así que un limitador libre cruzaría la fase cada 28-40 min.
- **En la sesión salió mal:**
  - 0 copias tarde por el despertar;
  - pero aurora se quedó bloqueado 90-220 ms por copia en dos tramos (copias 314-423 y 1790-1844, imagen quieta);
  - además, ~4 ms fijos por copia esperando imagen libre.
- Sin vsync a 59,94 Hz salió limpio y se veía igual: por eso queda apagado.
- **Para pruebas:** `reloj` (ranuras del reloj, sin DRM) y `drm:CONECTOR` (el ritmo de ese monitor aunque no se haya cambiado).

**El TSV y el resumen.** `SCON4_VENTANA_TSV` lleva ahora 22 columnas; al final van `espera_us`, `activa_us` y `cpu_us` (CPU
del hilo principal, `CLOCK_THREAD_CPUTIME_ID`), y después `vblank_ns`, `ranura` y `salto`. `tools/ventana_ritmo.py TSV…
[--con-carpeta] [--tabla] [--umbral MS] [--desde N]` da:
- el ritmo, con una fila aparte para «solo las copias que esperaron» (el despertar en sí, sin las que llegan tarde por el juego);
- la CPU y la espera activa;
- el coste por copia, con la causa de cada copia lenta;
- la presentación simulada;
- el bloque de vsync;
- con `--con-carpeta`, el CSV de MangoHUD.

Lee también los TSV de T7.2-T7.19 y sustituye a `build/t714/c/ritmo.py`.

<!-- RKO (05/11/26 21:15) — T7.14 -->
**Desde T7.14: un frame de ventana por copia, al ritmo del retrace virtual.** La copia del retrace *r* se presenta en
`ancla + (r − r0) · 1001/60000 s`. Varias copias en el mismo retrace (transiciones) se presentan seguidas; en los
retraces sin copia (cargas) la copia siguiente espera a su instante, así que la carga dura lo mismo que en la consola,
y la espera larga se hace a trozos de 8 ms bombeando SDL. Más de 2 periodos tarde: reancla. Oculta, por defecto sin
limitador (`SCON4_VENTANA_RITMO=1` lo pone). Medido con el juego entero (oculta, limitador, 3000 frames,
`SCON4_PAD_HEAP=0`):

| Escenario | frames/s | p50 / p99 / p99,9 de \|intervalo − periodo\| | Juego (media / p99) | gxtrad | aurora |
|---|---|---|---|---|---|
| vscom | 59,9401 | 0,6 / 12,5 / 14,9 µs | 1,06 / 1,88 ms | 0,73 / 1,35 ms | 0,53 / 0,95 ms |
| sg4_vscom | 59,9401 | 0,7 / 12,9 / 24,2 µs | 1,01 / 2,43 ms | 0,76 / 1,80 ms | 0,60 / 1,42 ms |
| sg4_4p | 59,9401 | 0,8 / 11,3 / 14,3 µs | 1,84 / 3,87 ms | 1,16 / 2,40 ms | 0,83 / 1,62 ms |

El único intervalo a más de 1 ms es la carga del frame 95 (23,7 ms). Con la caché de aurora fría hay tirones de
compilación de pipelines de 28-33 ms. Con `SCON4_PAD_HEAP=1` el juego sube a 3,4 ms (hash del montón): para medir
el ritmo, `PAD_HEAP=0`. El resumen lo da `build/t714/c/ritmo.py` sobre `SCON4_VENTANA_TSV`.

Lo que sigue es la medida de T7.2 (solo la ventana, con borrado a color).

El limitador presenta el frame *n* de la ventana en `ancla + n · 1001/60000 s` (`CLOCK_MONOTONIC`, `clock_nanosleep`
absoluto, holgura del temporizador a 1 µs con `prctl`).
- **Retrasos cortos.** Si el juego llega tarde pero a menos de 2 periodos, presenta en cuanto llega y el siguiente frame
  sigue en su sitio.
- **Retrasos largos.** Si llega más tarde (el primer frame o una carga larga), «reancla» en vez de recuperar a ráfagas.
- **Presentación.** Mailbox, que es el modo que eligió aurora con `vsync=false` en RADV/Wayland.

Todo medido con `nice -n 10`, con el escritorio del usuario en uso y el monitor a 99,65 Hz.

| Medida (3000 frames) | vscom (G4NJDA) | sg4_vscom (SG4JDA) |
|---|---:|---:|
| Frames por segundo (2997 intervalos) | **59,9400** | **59,9401** (objetivo 59,9401) |
| Temblor (desviación típica del intervalo) | 180 µs | 177 µs |
| \|intervalo − 16 683,3 µs\|: p50 / p90 / p99 / p99,9 | 0,7 / 205 / 337 / 924 µs | 0,7 / 203 / 340 / 467 µs |
| Intervalos a más de 1 ms del periodo | 2 | 2 |
| Retraso sobre el instante previsto: p50 / p99 | 10 / 328 µs | 11 / 341 µs |
| **Coste de la ventana por frame** (hilo principal): media / p50 / p99 / máx. | 54 / 45 / 261 / 968 µs | 54 / 45 / 257 / 994 µs |
| Simulación del juego por frame: media / p99 | 0,89 / 3,4 ms | 0,83 / 3,1 ms |

**Lectura:**
- **El ritmo medio es exacto** y la mitad de los intervalos cae a menos de 1 µs del periodo.
- **Un 7 % de los frames se despierta unos 0,2-0,3 ms tarde.** Cada uno pesa en dos intervalos, de ahí el p90 de unos
  200 µs.
  - Pinta a latencia del planificador con `nice 10` y el escritorio cargado, más que a holgura del temporizador.
  - Es la mitad de un frame del monitor (10 ms) y no se nota, pero T7.20 (p99 y ritmo) puede probar un tramo final de
    espera activa o el modo de 59,94 Hz del monitor.
- **Los 2 intervalos a más de 1 ms son del juego, no de la ventana.** En el frame lógico 97 del arranque, la simulación
  tarda 22,6 ms (una carga). El intervalo sale de 22,7 ms y el siguiente de 10,7 ms, que recupera el sitio. Pasa igual en
  los dos escenarios.
- **Coste de la ventana.** El hilo principal gasta unos 50 µs por frame (eventos, `begin_frame`, dos registros BP,
  `end_frame`); la presentación la hace el hilo de render de aurora. Con `ps`, durante la ejecución: hilo principal
  ~5,7 % de un núcleo y render ~1,2 %.
- **El primer frame** con la caché de Mesa vacía cuesta ~0,3 s, porque compila los sombreadores. Con caché, menos de
  1 ms.
- **Cierre por el gestor de ventanas**, probado con `hyprctl dispatch closewindow pid:…`: «ventana cerrada por el usuario
  en el frame 398», salida 0.
- **Lo que se ve.** Dos capturas de solo el rectángulo de la ventana (`grim -g`, a 1/4,
  `build/t72/ventana/det/captura{1,2}.png`, tomadas con 1,5 s de diferencia): el área 4:3 de un color (verde lima y luego
  violeta, 90 frames = 180° de tono) con bandas negras a los lados.

`SCON4_VENTANA_TSV` da por frame la llegada del retrace, el instante previsto, el despertar, el fin y si se reancló.
`build/t72/ventana/pruebas/ritmo.py` resume esa tabla (percentiles y frames a más de 1 ms).

## 8. Dónde escribe

- **aurora** solo escribe en `SCON4_VENTANA_DIR`, que por defecto es `build/port-linux-gcc-ventana/scon4-ventana/`:
  - `user/imgui.ini`;
  - `cache/pipeline_cache.db` y `cache/dawn_cache.db`;
  - `cache/mesa_shader_cache/`.
- **La caché de sombreadores de Mesa (RADV)** iría a `~/.cache/mesa_shader_cache*` y `~/.cache/radv_builtin_shaders`.
  `ventana_abrir` fija en el proceso `MESA_SHADER_CACHE_DIR=<cache>/mesa_shader_cache` y `XDG_CACHE_HOME=<cache>/xdg`
  antes de iniciar Vulkan.
- **Comprobado:**
  - `/proc/PID/maps` del port solo muestra los `index` de Mesa de la carpeta del proyecto.
  - Con `find -newer` en todo el home y `inotifywait` sobre `~/.cache`, `~/.config`, `~/.local/share`, `~/.local/state`,
    `/tmp`, `/dev/shm` y `/run/user/1000` durante una ejecución, no aparece nada del port. Solo hay actividad de Firefox,
    Vesktop y Steam: Firefox, Vesktop y steamwebhelper tienen abierto el `index` de la caché de Mesa del home, que no ha
    cambiado desde las 15:35.
- **Lecturas, no escrituras:** aurora busca `initial_pipeline_cache.db` junto al ejecutable (no existe salvo que se genere con
  `tools/pipelines_semilla.sh`, T7.20 §7; si no está, avisa) y SDL lee
  la carpeta del ejecutable para la ruta por defecto.
- **Otros efectos en el escritorio:**
  - SDL inhibe el salvapantallas mientras la ventana está abierta.
  - aurora renombra el hilo principal a «Main thread». `ps` y `top` lo muestran así: matar por PID, nunca por nombre.

## 9. Ficheros

| Fichero | Qué es |
|---|---|
| `port/CMakeLists.txt` | Opción `SCON4_VENTANA` (OFF); con ON: `enable_language(CXX)`, `add_subdirectory(src/gfx)`, y en `scon4-core` `--exclude-libs` y el mapa de versiones (el `--wrap` desapareció en T7.14) |
| `port/CMakePresets.json` | Preset `linux-gcc-ventana` (configurar, compilar con 4 hilos, tests) |
| `port/src/gfx/CMakeLists.txt` | aurora fijada (FetchContent), Dawn con hash, opciones, parches y la biblioteca `scon4_ventana` |
| `port/src/gfx/ventana.{h,c}` | Lado del juego (T7.14): diagnóstico de gxfifo en la copia, `gos_host_call`, variables `SCON4_VENTANA_*`, cierre |
| `port/src/gfx/ventana_aurora.{h,cpp}` | El host (T7.14): eventos, frame de aurora, gxtrad, capturas, limitador por retrace virtual, TSV del ritmo |
| `port/include/os/gos_host.h`, `port/src/os/gos_host.c` | La llamada en la pila del host (T7.14) |
| `port/src/gfx/scon4-core-ventana.map` | Símbolos que no exporta la build con ventana (`srand`) |
| `port/src/core/scon4_core.c` | `--ventana` / `SCON4_VENTANA`; `ventana_abrir` tras `gmem_init` y la ISO, `ventana_cerrar` al final |
| `patches/aurora/0001-separar-api-c-de-gx-y-vi.patch`, `aplicar.cmake` | El parche 1 y su aplicador idempotente (desde T7.14 aplica los parches como serie) |
| `patches/aurora/0002-copias-efb-redondeo-del-rasterizador.patch` | T7.14: las copias del EFB a escala no entera toman los píxeles que pinta el rasterizador (sombras negras) |
| `port/src/gfx/monitor.{h,c}` | <!-- RKO (11/11/26 18:36) -->T7.20: el modo de 59,94 Hz del monitor por hyprctl, el guardián y el cerrojo |
| `port/src/gfx/vblank.{h,c}` | T7.20: el vblank del monitor por DRM y las ranuras del vsync (experimental) |
| `port/tests/test_monitor.c`, `port/tests/hyprctl_falso.py` | T7.20: el ctest `monitor_hyprctl` (21 casos con un hyprctl falso) |
| `patches/aurora/0009-liberar-globales-de-gx-al-cerrar.patch` | T7.20: `gx::shutdown` libera sus globales (la salida con MangoHUD) |
| `tools/ventana_ritmo.py`, `tools/pipelines_semilla.sh` | T7.20: el resumen del ritmo (TSV y MangoHUD) y la semilla de pipelines |
| `patches/aurora/LICENSE-aurora.txt` | Aviso MIT de aurora, por el código suyo que lleva el parche (fila en `docs/PROVENANCE.md`) |

## 10. Límites y lo que queda

- **El color de borrado** se escribe como registros BP en la FIFO interna de aurora (`lib/gx/fifo.hpp`), el mismo camino
  que usará el traductor de T7.5. aurora lo aplica al empezar el frame siguiente, con un frame de retraso. No hay ImGui
  en pantalla. El ajuste 4:3 usa `aurora::window::set_frame_buffer_aspect_fit`, también interna (`lib/window.hpp`).
- **Ventanas abiertas en este tramo:** 7, todas cerradas solas o por `hyprctl` y ninguna a pantalla completa. Dos de
  50 s (determinismo y ritmo), una de 6,6 s (cierre), dos de 5-8 s (carpeta por defecto y una captura que falló por una
  ruta), una de 8 s (capturas) y una de 10 s (comprobación final).
- **Solo Linux, a propósito y aislado en `port/src/gfx`:**
  - `ucontext`, `clock_nanosleep`, `prctl` y `setenv`;
  - `--wrap`, `--exclude-libs` y el mapa de versiones, que son del enlazador GNU (MinGW también los tiene).

  En Windows (F9) harán falta fibras u otra forma de cambiar de pila, y otro temporizador. Nada de esto está en el
  código del juego (ADR 005).
- <!-- RKO (05/11/26 21:15) -->**Hecho en T7.14:** el `--wrap` y la `ucontext` ya no existen (§6). Lo que decía T7.2: **el enganche por `--wrap` y la pila `ucontext` son provisionales.** El plan de `imagen.md` §3.5 (T7.14, bucle real) es
  un `gos_host_call` en el SO del port y una llamada explícita al fin de frame (`GXCopyDisp`). Cuando exista, sobran
  los dos.
- **El tamaño de la ventana lo decide Hyprland.** aurora pide 1280×960, redimensionable, sin pantalla completa ni
  captura de ratón o teclado. Hyprland, en mosaico, la ha dejado a 1896×1030 (con huecos) o a 1280×960 según el espacio
  de trabajo, y la imagen 4:3 se ajusta dentro.
  Una regla de ventana del usuario (`float` para el título «SCON4») la dejaría flotante; es configuración suya, no la he
  tocado.
- **Capas de Vulkan implícitas.** Se cargan las del sistema: lsfg-vk (sin variable que la active) y la de selección de
  dispositivo de Mesa. No han cambiado nada medible, pero lsfg-vk podría meterse en el ritmo si el usuario la configura
  para `scon4-core`. `DISABLE_LSFGVK=1` la apaga.
- **Avisos al cerrar.** aurora da dos al apagarse («Buffer mapping Aborted…», «Device lost: Device was destroyed»). Son
  del apagado de Dawn y no afectan a nada.
  <!-- RKO (11/11/26 18:36) — T7.20 -->**El cierre con MangoHUD caía (rc 139, hasta T7.20).** El fallo era un SIGSEGV en el `vkDestroyInstance` de la capa.
  - `g_emptyTextureBindGroup` sobrevivía a `aurora_shutdown` con la última referencia al Device.
  - La soltaba un destructor estático después de `exit()`, y para entonces la capa, cargada después, ya había destruido su
    estado.
  - Se reproduce con la ventana oculta y `MANGOHUD=1`.
  - Lo arregla el parche 0009.
- **La regla de T5.73** («`nm -u scon4-core` solo muestra fma y truncf») vale para el binario de `linux-gcc`. El de la
  ventana importa la libm por aurora. Para la build con ventana, la regla hay que aplicarla a `libscon4_game.a` y
  `libscon4_os.a`, no al ejecutable.

<!-- RKO (05/11/26 21:15) — T7.14 -->
**Desde T7.14:**
- **Variables:** `SCON4_VENTANA_OCULTA=1` (sin ventana visible; sin limitador y a escala 1), `SCON4_VENTANA_RITMO=0|1`,
  `SCON4_VENTANA_ESCALA=K` (resolución interna del EFB), `SCON4_VENTANA_CAPTURAS=DIR` + `SCON4_VENTANA_LOTE=L` (PNG en
  `DIR/<base>_fNNN.png`, N = frame de SCON4_GXFIFO_LOG; con escala ≠ 1 la captura es la imagen entera reducida a 640×480),
  `SCON4_VENTANA_BASE`, `SCON4_VENTANA_TSV=F`, `SCON4_VENTANA_ASINCRONO=1` y `SCON4_VENTANA_DIR`.
- <!-- RKO (06/11/26 20:54) — T7.17 --> **Desde T7.17:** `SCON4_VENTANA_COPIAS=interna|consola` (las copias del EFB que reducen, a la resolución
  interna como Dolphin, por defecto, o a su tamaño lógico como la consola a 1×; parches 0006/0007), `SCON4_VENTANA_ANTIPARPADEO=1` (el
  filtro vertical de las copias como el hardware; apagado por defecto; parche 0008; dffview `--antiparpadeo`) y, para los .dff,
  `SCON4_GXFIFO_DFF_PREVIO=N` (N frames anteriores en el frame 0: las copias del EFB hechas antes del rango; scon4-core avisa al cerrar).
  MangoHUD funciona (aurora va por Vulkan): `mangohud scon4-core …`, con una configuración compacta para la franja negra en
  `build/t717/orq/mangohud_sesion.conf`.
- <!-- RKO (06/11/26 23:02) — T7.18 --> **Desde T7.18 (capturas):** la captura canónica es de 640×480 (el EFB lógico = la copia al XFB del juego ya en
  480 líneas). A escala ≠ 1, `SCON4_VENTANA_CAPTURA_REDUCCION=caja` (por defecto: la copia del EFB con reducción de aurora, la media de la
  huella K×K truncada a 8 bits como Dolphin; exacta a K entera) o `punto` (la de antes). `SCON4_VENTANA_CAPTURA_NATIVA=1` escribe además
  `<base>_fNNN_nativa.png` a K·640×K·480; `solo`, solo esa. En dffview y hsdview: `--reduccion caja|punto`, `--nativa`, `--solo-nativa`.
  A escala 1 nada cambia (md5 iguales); determinista con la ventana oculta (la visible, sin probar). Con K ≥ 6 la nativa pierde una
  columna (el 1/12 del 0004). dffview sin `--entero` sobre un .dff con prólogo avisa y sale con 2.
- <!-- RKO (07/11/26 10:59) — T7.19 --> **Desde T7.19:** `SCON4_AURORA_BACKEND=nulo|vulkan|auto` (aurora_comun.cpp: scon4-core `--ventana`,
  dffview y hsdview): `nulo` es el backend Null de Dawn (sin GPU: aurora traduce y valida, no dibuja; capturas vacías y «Device lost:
  Device was destroyed» al salir, el cierre normal); `vulkan` lo fuerza; sin la variable o `auto`, lo de siempre (otro valor: sale
  con error). Es la variante «aurora con backend Null» del L1 (verificacion.md §4.1, `tools/verify/lockstep.sh`). Y la prueba en
  directo del estado de GX serializable, `SCON4_VENTANA_ESTADO_PRUEBA=N:K[:P]` (sin la variable nada cambia; dffview: `--estado-guardar`,
  `--estado-cargar`, `--resimular`…): docs/f7/estado_gx.md. El estado de GX restaurado se reemite en un frame de aurora ANTERIOR al
  presentado, porque aurora toma el color y la Z de borrado al empezar el frame.
- **La caché de pipelines de aurora guarda estados que pueden abortar:** tras arreglar el traductor, carpeta de datos
  nueva (`SCON4_VENTANA_DIR`). Un FATAL que «se mueve» de frame con la misma FIFO es la caché.
- **El «storage» de aurora es fijo (8 MiB por frame)** y aborta sin mensaje si se desborda. gxtrad redondea el tamaño de
  los arrays a potencias de 2 para que aurora no los vuelva a subir enteros en cada tira; falta un aviso propio.
- **La ventana del visor 2D no se oculta** con `SCON4_VENTANA_OCULTA` (usa `SDL_CreateWindow` sin HIDDEN).
- **Con `--visor`**, el visor saca de la cola de SDL también las teclas de la ventana del juego (Esc la cerraría).
- <!-- RKO (11/11/26 18:36) — T7.20 --> **Desde T7.20:** `SCON4_VENTANA_ESPERA`, `SCON4_VENTANA_MONITOR`, `SCON4_VENTANA_VSYNC`,
  `SCON4_VENTANA_VSYNC_MARGEN` y `SCON4_HYPRCTL` (§7). Queda:
  - **los atascos de FIFO con vsync:** medir con `wp_presentation` qué refresco toma cada imagen y ver si Hyprland deja de
    tomar imágenes con la imagen quieta;
  - **la regla de `hyprctl keyword monitor`** no lleva vrr, `sdr_*` ni icc. La del usuario no los usa y la sesión lo
    comprueba;
  - **Hyprland 0.57 (configuración en Lua):** `hyprctl keyword` puede cambiar; hoy fallaría con aviso, sin tocar nada;
  - **la comprobación a los 120 frames** lanza `hyprctl clients -j` dentro de ese frame (~4 ms);
  - **`monitor.c` es solo Linux:** un preset de ventana para Windows tendrá que dejarlo fuera;
  - **las muestras por frame sin TSV** ya suman ~24 MB por hora;
  - **la semilla de pipelines** dentro del port, en vez de generarla aparte.
- <!-- RKO (12/11/26 08:06) — T7.21a --> **Desde T7.21a:** la interfaz sobre la imagen (`SCON4_VENTANA_VISOR`, `SCON4_VENTANA_TARJETAS`, `SCON4_VENTANA_FUENTE`,
  pausa con imagen, F3/F4/F5/F11; columna `sobre_us` al final del TSV): docs/f7/visor-imagen.md.
- **Pendiente:** reemitir las TLUT tras un frame saltado; que el visor filtre por windowID; que
  `ventana_aurora` no guarde una muestra por frame sin TSV (≈ 17 MB por hora).
