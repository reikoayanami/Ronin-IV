<!-- RKO (22/10/26 15:13) — T5.74: plan de F7, la imagen (agente «imagen»): aurora, el shim de GX, la capa con backends y el orden de trabajo -->
# T5.74 · F7, la imagen

Investigación y diseño, sin código del port. Lo que he probado está en `build/t574/imagen/` (clones, una compilación de
aurora y dos scripts de inventario). Los otros dos agentes se ocupan del mando y de la verificación. Aquí solo trato lo que
toca a la imagen.

## 0. Resumen

1. **aurora ya funciona por FIFO.** La API GX que emula (`lib/dolphin/gx/*.cpp`) escribe un **flujo FIFO de GX big-endian**
   casi idéntico al del hardware: registros BP, CP y XF y dibujos 0x80-0xBF. Ese flujo lo consume un **procesador de
   comandos** (`lib/gx/command_processor.cpp`) en un hilo propio, que dibuja con WebGPU (Dawn: Vulkan en Linux, D3D12 en
   Windows). Las diferencias con el hardware se concentran en unas pocas órdenes `GX_AURORA` (subcódigo de 16 bits), que
   llevan **punteros del host** en lugar de direcciones físicas: arrays de vértices con su tamaño, texturas, TLUT y destinos
   de copia.
2. **La frontera que recomiendo es la FIFO de hardware.** El port ya produce la FIFO del juego, validada contra el asm con
   `ppcdiff --fifo`. Propongo completarla, guardarla por frame en un búfer del host y pasarla a un backend junto con una
   vista de solo lectura de la RAM de consola:
   - el backend de aurora traduce las direcciones a su dialecto `GX_AURORA` y le entrega los bytes;
   - el de la Vita (vitaGL) decodifica el mismo flujo con un decodificador propio en C.

   Con esta frontera, el código del juego y `gx.c` no saben nada de aurora (ADR 005). La FIFO de cada frame es
   **determinista y portable**: lleva direcciones físicas, no punteros, así que sirve de oráculo (hash por frame) y se puede
   comparar con los *FIFO logs* de Dolphin.
3. **aurora compila aquí en segundos, sin compilar Dawn.** Usa el paquete precompilado de Dawn de encounter/dawn (9,9 MB).
   Medido con 4 hilos y `nice 10`:

   | Paso | Tiempo |
   |---|---|
   | configurar | 5,3 s |
   | `gx_fifo_tests` | 19 s (204/204 pruebas en verde) |
   | ejemplo `simple` (enlaza Dawn) | 30 s |

   Lo único que no funciona es arrancar **sin ventana**: aurora necesita una superficie (con `SDL_VIDEO_DRIVER=offscreen`
   aborta con «Failed to create surface»).
4. **Al shim de hoy le faltan piezas para producir una FIFO correcta**, aunque cada dibujo del juego ya escriba la suya:
   - **11 shims nulos** de `gx.c` no actualizan registros sombra de `__GXData` que el SDK sí actualiza (cmode0, zmode,
     peCtrl, lpSize, cpDisp…). Hoy la RAM ya difiere del DOL en esos campos y, en F7, `GXSetBlendMode` o `GXCopyTex`
     reemitirían valores falsos; por ejemplo, la escritura de color quedaría desactivada.
   - **`__GXInitGX` sigue en stub**: falta todo el estado por defecto, incluidas las tablas de swap del TEV.
   - **`HSD_ShadowStartRender`** (shadow2.c) llama a `GXBegin(QUADS, 4)` sin escribir los 4 vértices, así que la FIFO
     saldría corrupta. De las 62 funciones portadas que en el asm escriben en la FIFO, es la única que no llega a ningún
     shim.
   - **Toda la FIFO del SDK**: hoy los shims de `gx.c` no escriben nada en ella. La referencia exacta ya está en el repo:
     `libs/dolphin/src/gx/*.c` (de tp, CC0) **casa byte a byte en G4NJDA**.
5. **Rollback.** El juego (HSD) cachea el estado de GX y no lo reenvía cada frame, así que el **registro decodificado de
   GX** (BP, CP, XF y el mapa de TLUT de TMEM, unos 20 KB) tiene que entrar en el estado guardado del port. Tras restaurar,
   se resimula analizando la FIFO sin dibujar y se reemite el registro completo antes del primer frame que se presenta.
   Nada del backend escribe en la RAM de consola. `GXPeekZ` (oclusión de destellos) se queda con el modelo determinista de
   hoy.
6. **Orden propuesto:**
   1. aurora fijada, con una ventana vacía;
   2. decodificador y traductor;
   3. **spike `dffview`**: un *FIFO log* de GNT4 grabado en Dolphin, reproducido en aurora sin el port. Da imagen de GNT4
      antes de terminar el productor y separa los fallos de aurora de los nuestros;
   4. productor completo (escritor común, `gx.c` con FIFO, `__GXInitGX`);
   5. `hsdview`;
   6. título;
   7. combate;
   8. copias del EFB y efectos;
   9. rendimiento.

   Son 13 tramos de ≤ 3 h (unas 30-37 h), más la depuración de TEV que salga.

## 1. aurora por dentro

Espejo: `~/Projects/scon4-mirrors/aurora.git`, clonado en `build/t574/imagen/aurora`, HEAD `08122911` (24/09/26).
Upstream va más adelante: `8e356df6ea`, del 20/10/26 (API de GitHub).

### 1.1 Qué es, licencia y estado
- Es una «source-level GameCube & Wii compatibility layer» para ports de decomps, nacida en Metaforce. Es la base de
  Dusklight (TP) y de otros ports terminados (`README.md`).
- **Licencia MIT** (Luke Street, 2022). Dependencias:

  | Dependencia | Licencia |
  |---|---|
  | Dawn | BSD-3 |
  | SDL3 | zlib |
  | Dear ImGui | MIT |
  | Tracy | BSD-3 |
  | xxHash | BSD-2 |
  | fmt | MIT |
  | abseil | Apache-2.0 |
  | sqlite | dominio público |
  | zstd | BSD |
  | libpng | libpng |
  | FreeType | FTL, compatible con GPLv3 |

  Todas se pueden combinar con nuestra GPL-3.0-or-later.
- **Sin tags ni releases.** Hay 148 commits desde junio de 2026 (32 en septiembre) y 121 de ellos son de un solo autor
  (encounter). Cambia deprisa, así que **hay que fijarla a un commit**. Una rama `fifo-player` (WIP del 09/08/26) trae
  captura y reproductor de FIFO en un formato propio (`ACAP`). No está en main.

### 1.2 Arquitectura
| Capa | Ficheros | Qué hace |
|---|---|---|
| API GX («codificador») | `lib/dolphin/gx/GX*.cpp`, `include/dolphin/gx/*.h` | Reimplementa el SDK en C++ con un `__GXData` **del host**. Cada función escribe en la FIFO con `GX_WRITE_*`. `fifo::write_u32`/`write_f32` hacen `bswap`, así que el flujo es **big-endian, como el del hardware** (`lib/gx/fifo.hpp`) |
| FIFO | `lib/gx/fifo.cpp` | Búfer que crece. `publish()` lo pasa a un **hilo «Aurora FIFO processor»** (`kProcessingMode = Thread`, constante). `drain()` espera a que acabe. `GXDrawDone` hace `drain` |
| Procesador de comandos | `lib/gx/command_processor.cpp`, `regs.cpp` | Decodifica NOP, BP (0x61), CP (0x08), XF (0x10), LOAD_INDX (0x20-0x38), INVAL_VTX (0x48), los dibujos 0x80-0xBF y `GX_AURORA`. Ignora un `CALL_DL` anidado («Ignoring nested GX_CMD_CALL_DL»). Un opcode desconocido es **FATAL**. Cachea los registros (bpRegCache/cpRegCache) |
| Render | `lib/gfx/*`, `lib/gx/shader.cpp` (WGSL generado por configuración de TEV), `pipeline_cache.cpp` (sqlite + zstd), `render_worker.cpp` | WebGPU sobre Dawn |
| Ventana, eventos y bucle | `lib/aurora.cpp`, `window.cpp`, `input.cpp`; `aurora_initialize/update/begin_frame/end_frame` | SDL3. ImGui integrado. RmlUi opcional |

### 1.3 El dialecto `GX_AURORA` (donde se separa del hardware)
`include/dolphin/gx/GXAurora.h`. Las órdenes llevan el opcode `GX_AURORA` y un subcódigo u16, con los campos en BE.

| Hardware | aurora | Nota para nosotros |
|---|---|---|
| CP 0xA0+i (base física del array) + CP 0xB0+i (paso) | `LOAD_ARRAYBASE\|i`: puntero u64, **tamaño** u32, flag `le`; el paso va por CP 0xB0 | aurora sube el array entero a un *storage buffer* una vez por frame (`push_storage`), así que **necesita el tamaño**. El SDK no lo tiene. Dusklight usa `GXSETARRAY(attr, data, size, stride, le)` con `#ifdef TARGET_PC` |
| BP 0x94.. image3 (dirección física >> 5) | `LOAD_TEXOBJ`: mapa, puntero, ancho, alto, formato, tlut, mipmap, **texObjId y versión** | La caché de texturas va por id y versión, no por contenido |
| BP 0x64/0x65 (carga de TLUT a TMEM) | `LOAD_TLUT`: ranura, puntero, formato, entradas, id y versión. Además, el campo de TMEM de 0x65 es la **ranura (0-19)**, no la dirección de TMEM | Hay que traducir el desplazamiento de TMEM a una ranura |
| BP 0x49/0x4A/0x4D y 0x4B (copia del EFB) | `LOAD_COPY_SRC`, `LOAD_COPY_DST` y `LOAD_COPY_DEST` (puntero) antes de BP 0x52 | Las copias son texturas de la GPU, con el puntero de destino como clave |
| BP 0x52 con el bit 14 (copia de pantalla) | «STUB: display copy is not implemented» | En aurora, el frame se presenta en `aurora_end_frame`. `GXCopyDisp` está vacía |
| — | `DRAW_SIZED` (GX_AUTO), `DRAW_INDEXED`, `DEBUG_GROUP_*`, `LOAD_VIEWPORT/SCISSOR_RENDER`, `LOAD_PROJECTION_FULL`, `BEGIN/END_OFFSCREEN`, `DESTROY_TEXOBJ/TLUT/COPY_TEX`, `REQUEST_DEPTH_SNAPSHOT` | Son extensiones. Nos sirven los grupos de depuración (RenderDoc) y `DESTROY_*` para desalojar la caché |

### 1.4 Display lists, texturas, TLUT, XFB, EFB y VI
- **Display lists.** `GXCallDisplayList` **copia los bytes de la lista en la FIFO** (`lib/dolphin/gx/GXDispList.cpp`). La
  lista de un `.dat` ya está en formato GX y en BE, así que pasa tal cual.

  `aurora::gx::dl::optimize` convierte una DL en dibujos indexados. Es opcional; Dusklight lo usa con J3D.
- **Vértices big-endian.** Los arrays se suben crudos. El sombreador de vértices desempaqueta el formato (u8, s8, u16, s16
  y f32 con *frac*) y el orden de bytes, según el flag `le` («Endianness is baked into the shader»). No hay conversión en la
  CPU.
- **Texturas.** `lib/gfx/texture_convert.cpp` decodifica en la CPU los formatos GC tal como están en memoria (BE y por
  teselas): I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8, C4, C8, C14X2 y CMPR. Las paletas se resuelven en la GPU
  (`tex_palette_conv.cpp`). También admite los packs de texturas de Dolphin.
- **XFB y VI.**
  - No emula el XFB: el EFB se presenta en `aurora_end_frame`.
  - `VIInit` no hace nada y `VIConfigure` solo fija el tamaño del modo de render (`lib/dolphin/vi/vi.cpp`).
  - No hay interrupción de retrace: el ritmo lo da el bucle de la aplicación.
- **`GXPeekZ`.** Devuelve la profundidad de una **instantánea asíncrona** (`gfx/depth_peek.cpp`), así que depende de la
  GPU y del tiempo.

### 1.5 Compilación en Linux (probada aquí)
- **Herramientas:** CMake ≥ 3.25 (hay 4.4.4) y C++20 (GCC 16.2.1).
- **Del sistema:**
  - **SDL3 3.4.18** (aurora pide 3.4.10 por defecto; con `AURORA_SDL3_PROVIDER=system` toma la del sistema);
  - abseil 20260817, fmt 12.2, libpng, FreeType, sqlite 3.54, zstd y zlib-ng;
  - Vulkan: loader 1.4.363 y RADV de Mesa 26.2.4.
- **Descargas de `FetchContent`:**
  - **Dawn precompilado** (`dawn-linux-x86_64.tar.gz`, `AURORA_DAWN_VERSION v20260807.225922`, 9 891 520 B, sha256
    `2a4523426ab9b3a8970b4e151c3b005304ad37c2c01bcff80c78fffe486fc768`). Da `libwebgpu_dawn.a`, de 42 MB, enlazada en
    estático;
  - xxhash, imgui, Tracy y googletest.
- **Orden usada:**
  ```
  cmake -S aurora -B aurora-build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DAURORA_SDL3_PROVIDER=system \
        -DAURORA_DAWN_PROVIDER=package -DAURORA_ENABLE_DVD=OFF -DAURORA_ENABLE_CARD=OFF -DAURORA_ENABLE_THP=OFF \
        -DAURORA_ENABLE_TESTS=ON -DAURORA_ENABLE_EXAMPLES=ON
  ```
- **Resultados:**

  | Paso | Resultado |
  |---|---|
  | configurar | 5,3 s |
  | `gx_fifo_tests` | 19 s; **204/204 en verde** (codificar y decodificar la FIFO sin ventana) |
  | `simple` (core + gx + Dawn) | 30 s; ejecutable de 41 MB |

  Todo cabe en 300 MB (`build/t574/imagen/aurora-build`).
- **Compilar Dawn desde fuente** (`AURORA_DAWN_PROVIDER=vendor`) no lo he hecho. Calculo de 30 a 60 min con 4 hilos y
  varios GB. Solo hace falta si hay que parchear Dawn.
- **Arranque sin ventana: no.** `simple` con `SDL_VIDEO_DRIVER=offscreen` aborta («Failed to create surface»), porque
  `aurora_initialize` exige una ventana. Además, sin `userPath` crea `~/.local/share/<appName>` (`SDL_GetPrefPath`).
  **Me ha pasado:** ha quedado `~/.local/share/Demo`, vacía (ver §8). En el port hay que pasar `userPath` y `cachePath`.
  Para la verificación automática (SSIM) hará falta la ventana del escritorio del usuario o un parche de aurora para
  render fuera de pantalla con lectura del frame (aurora no tiene captura de pantalla). Eso es asunto del agente de
  verificación.

### 1.6 Cómo la usa Dusklight
Espejo `dusklight.git`, clonado en `build/t574/imagen/dusklight`, HEAD `b245c6be`. Licencia CC0.
- **Integración:** aurora es un **submódulo fijado** (`extern/aurora` @ `08122911`, el mismo commit que nuestro espejo),
  con `add_subdirectory(extern/aurora EXCLUDE_FROM_ALL)`.
  - Enlaza aurora::core, gx, gd, si, vi, pad, mtx, os, dvd, thp y card (`CMakeLists.txt:77`, `:280`).
  - Activa `AURORA_GFX_DEBUG_GROUPS`.
  - No parchea aurora: lleva un único parche, para nod (`fix-cmake-paths.patch`).
- **Patrón `TARGET_PC`:** 2331 apariciones en 496 ficheros. Es C++ nativo con estructuras del host.
  - El juego llama a la **API GX de aurora** directamente.
  - `GXSETARRAY` lleva el tamaño y el flag `le`. Los datos de los ficheros son BE y los generados en el PC, LE
    (`src/d/d_drawlist.cpp:1647`).
  - Las DL de J3D se optimizan con `aurora::gx::dl::optimize` (`libs/JSystem/src/J3DGraphBase/J3DShapeDraw.cpp:166`).
- **VI y bucle:** no hay hilos del SO emulados ni retrace.
  - `VIWaitForRetrace` solo llama a los *callbacks* (`src/dusk/stubs.cpp:310`).
  - El bucle (`src/m_Do/m_Do_main.cpp:232-333`) hace `aurora_update` → `aurora_begin_frame` → `VIWaitForRetrace` → *ticks*
    de simulación (`game_clock`, con interpolación opcional) → `aurora_end_frame` → limitador.
- **Diferencia con nosotros:** Dusklight cambió el modelo de memoria y el bucle del juego. Nosotros mantenemos la RAM de
  consola BE en 0x80000000, el SO determinista sobre corrutinas y el tiempo virtual. Por eso **su frontera (la API GX de
  aurora) no nos vale tal cual** (§3.1).

## 2. Nuestro shim hoy

### 2.1 `port/src/os/gx.c` (1679 líneas)
Inventario automático contra el SDK: `build/t574/imagen/pruebas/gx_inventario.py`, con salida en `gx_inventario.tsv`, 114
funciones. Es una heurística: mira las escrituras directas, no las de los ayudantes.

| Clase | Número | Ejemplos |
|---|---:|---|
| **C real** (estado en RAM de consola, validado con ppcdiff); en el SDK también escribe en la FIFO | ~45 | TEV, `GXSetVtxDesc/AttrFmt`, `GXSetBlendMode`, `GXSetProjection`, `GXSetScissor`, `GXLoadTexObj`, `GXBegin`, `GXCallDisplayList`, `GXInit` |
| C real sin FIFO (inicializadores y lectores) | ~42 | `GXInitTexObj*`, `GXInitLight*`, `GXGetProjectionv`, `GXProject`, callbacks de región |
| **Shim nulo cuyo SDK sí toca `__GXData`** | **11** | `GXSetZMode`, `GXSetColorUpdate`, `GXSetAlphaUpdate` y `GXCopyDisp` (cmode0, zmode, peCtrl, cpDisp*), `GXSetPixelFmt` (peCtrl, cmode1, genMode), `GXSetPointSize` y `GXSetFieldMode` (lpSize), `GXSetDispCopySrc/Dst/Gamma`, `GXSetCopyClamp` (cpDisp, cpTex), `GXPixModeSync` |
| Shim nulo solo con FIFO | 8 | `GXLoadPosMtxImm`, `GXLoadNrmMtxImm`, `GXLoadTexMtxImm`, `GXSetArray`, `GXInvalidateVtxCache`, `GXInvalidateTexAll`, `__GXSetViewport`, `__GXSetTmemConfig` |
| Sin implementar (UNIMPL) | | `__GXInitGX` (~75 llamadas GX: el estado por defecto y los *callbacks* de región), `GXSetTevColorS10`, `GXInitFogAdjTable`, `GXSetProjectionv`, `GXSetVtxAttrFmtv`, `GXSetClipMode`, `GXSetCoPlanar`, `GXSetNumIndStages`, `GXSetIndTexCoordScale`, `GXSetZTexture`, `GXSetScissorBoxOffset`, `GXSetFieldMask`, `GXSetDispCopyFrame2Field`, `GXPoke*`, `GXFlush`, `GXSetTex/TlutRegionCallback`… La frontera sin mando (`build/frontier-G4NJDA.tsv`) solo alcanza los de arranque (`__GXInitGX`, FIFO, PE, HID2) |

Lo que importa: **el criterio de T5.48 («lo que solo va a la FIFO no se escribe») tiene que cambiar en F7.** Cada función
debe escribir su FIFO exactamente como el SDK. La referencia está en el repo: `libs/dolphin/src/gx/*.c`, con las macros
`GX_WRITE_*` de `libs/dolphin/src/gx/__gx.h`.
- Casan en G4NJDA (`configure.py`, `SDK_MATCHING`): GXAttr, GXBump, GXDisplayList, GXFrameBuf, GXGeometry, GXLight,
  GXPerf, GXPixel, GXTev, GXTexture y GXTransform.
- GXInit y GXFifo compilan, pero no casan por detalles de `.sbss` y de `PPCMthid2`.

### 2.2 Las escrituras directas del juego y `ppcdiff --fifo`
- **En el DOL**, los dibujos del juego escriben en `GXWGFifo` (0xCC008000) con `stb`, `sth`, `stw`, `stfs` y `psq_st`.
- **En el port** van a shims estáticos por TU, `void X_fifo_T(T v) { (void)v; }`: unos 38 nombres en 16 TU, como
  `ps_fifo_*`, `eft_fifo_*`, `prim2d_fifo_*`, `drw_fifo_*`, `trail_fifo_*` y `shape_fifo_*`. A ellos se suman
  `GXPosition2f32` y `GXColor4u8` (`include/game/sdk.h:66-106`).
- **`ppcdiff --fifo`** (docs/ppcdiff.md, «`--fifo`») compara en orden, tamaño y valor:
  - del lado del asm, el intérprete entrega cada escritura a `ppc_fifo_hook`;
  - del lado del C, engancha esos shims con `pd_fifo_put`.

  **Limitación documentada:** no ve lo que escriben los shims de `os/gx.c`.
- **Inventario:** `build/t574/imagen/pruebas/fifo_sin_shim.py` y `fifo_sin_shim.tsv`. De las funciones del DOL con
  `lis rX, 0xCC01`, **62 tienen C en el port**, y **61 llegan a un shim** directamente o a través de ayudantes de su TU. La
  que no llega es **`HSD_ShadowStartRender`**: `src/sysdolphin/baselib/shadow2.c:1523`, «GXBegin(0x80, 0, 4) … FIFO sin
  efecto en el port», sin los 4 vértices u8.

### 2.3 Qué camino de dibujo usa HSD
- **Modelos (HSD_PObj, `src/game/pobj3.c:3040-3083`):**
  - `GXSetArray` por atributo con el puntero del `.dat`;
  - `GXClearVtxDesc`, `GXSetVtxDesc` y `GXSetVtxAttrFmt`;
  - `GXCallDisplayList(pobj->display, n_display << 5)`. Las DL del `.dat` son **indexadas**: INDEX8 o INDEX16 contra los
    arrays del fichero;
  - matrices con `GXLoadPosMtxImm` y `GXLoadNrmMtxImm`, y envolventes con índices de matriz (PNMTXIDX).
- **Formas animadas (`interpretShapeAnimDisplayList`, pobj3.c:2600):** recorren la DL en la CPU y escriben los vértices
  mezclados **directamente** en la FIFO (`shape_fifo_*`).
- **Partículas, efectos, estelas, 2D, texto y depuración:** escritura directa por `GXBegin` + WGPipe. Son los `*_fifo_*`
  de psdisp.c, code_800f7a88.c, code_8014cb78.c, code_8007a850.c, tex2d.c, dbgline.c y otras.
- **Estado:** HSD lo cachea en `state.c` (`HSD_StateSet*` / `HSD_StateInvalidate`) y **no reenvía lo que cree ya puesto**.
- **Fin de frame (`src/game/video.c`):**
  - `HSD_VICopyEFB2XFBPtr` → `GXCopyDisp(xfb, 1)` (modo 0 normal; los modos 1 y 2 copian en dos tiras);
  - `GXPixModeSync` → `GXDrawDone` → *callback* → `VISetNextFrameBuffer` en el retrace.

  Triple XFB.
- **Copias a textura:** las sombras (shadow2.c) y algunos efectos usan `GXCopyTex`.
- **Lecturas del EFB:** `GXPeekARGB`, que por el asm es `GXPeekZ`, lo usa la oclusión de destellos (`fn_800E494C`) y su
  resultado **entra en el estado del juego**.

## 3. Diseño de la capa GX con backends intercambiables

### 3.1 Dónde va la frontera
| Opción | Pros | Contras |
|---|---|---|
| **A. API GX de aurora (como Dusklight)** | Poco código propio; es lo que aurora espera | El `__GXData` de aurora vive en el host y sus `GXTexObj`/`GXTlutObj` son estructuras del host de otro tamaño, pero el juego los guarda dentro de sus estructuras en RAM de consola. Rompe la memoria de consola, el hash y lo validado con ppcdiff. Ata `gx.c` a aurora (contra ADR 005). En la Vita habría que reimplementar toda la API |
| **B. FIFO de hardware + vista de la RAM (recomendada)** | El juego y `gx.c` producen bytes BE con direcciones físicas, como la consola, y eso **ya se valida contra el asm** (ppcdiff `--fifo`). Es determinista y portable: hash por frame como oráculo, volcados, comparación con los FIFO logs de Dolphin. Rollback sencillo (descartar o analizar sin dibujar). El backend se cambia sin tocar el juego | Hay que completar la FIFO del SDK (§2.1). Un traductor al dialecto de aurora (§3.4). En la Vita, un decodificador de FIFO propio, que con la opción A haría falta igualmente |
| C. Paquetes de dibujo propios (estado decodificado + dibujo) | Cómodo para un backend GL | aurora no acepta paquetes: habría que volver a codificarlos en FIFO. Solo tiene sentido **dentro** del backend de la Vita |

Recomiendo **B**, con un decodificador de la FIFO en C común a todos los backends (C dentro de B). En aurora, el
decodificador lo pone aurora; nuestro C solo traduce direcciones.

### 3.2 Piezas (propuesta de ficheros)
| Pieza | Dónde | Lenguaje | Qué hace |
|---|---|---|---|
| Escritor de la FIFO (el «WGPipe» del port) | `port/src/gfx/gxfifo.{c,h}` | C | `gxfifo_u8/u16/u32/f32/s16` en línea: puntero de escritura global y BE (`bswap` en x86 y ARM). Modos: *descartar* (resimulación y herramientas sin imagen), *búfer de frame* y *gancho* (ppcdiff y pruebas). Los shims `X_fifo_T` del juego y los de `gx.c` pasan a llamarlo |
| SDK GX con FIFO | `port/src/os/gx.c` | C | Cada función, como el SDK: estado sombra en `__GXData` y escrituras de `libs/dolphin/src/gx`. `__GXInitGX` real |
| Decodificador común (`gxdec`) | `port/src/gfx/gxdec.{c,h}` | C | Registro de BP[256], CP[256] y XF (matrices, luces, registros); tamaño de vértice por VCD/VAT; recorrido de dibujos; `CALL_DL` en línea; direcciones físicas → host (`gmem` con base configurable, ADR 005); mapa de TLUT en TMEM; volcado y hash por frame; serialización del registro |
| Backend nulo | `port/src/gfx/backend_null.c` | C | Sin ventana (`scon4-core`, ctest, frontier): solo `gxdec` en modo análisis, hash y volcado |
| Backend aurora | `port/src/gfx/backend_aurora.cpp` | C++20 | Traductor (§3.4) → `aurora::gx::fifo::write_data`/`publish`/`drain`; ventana, eventos, ritmo y presentación; ImGui |
| Backend vitaGL (más adelante) | `port/src/gfx/backend_vitagl.c` | C | `gxdec` → estado → GL ES / sceGxm |
| aurora fijada | `cmake/Aurora.cmake` + `patches/aurora/*.patch` | CMake | `FetchContent` desde el espejo local a un SHA, `PATCH_COMMAND git apply` y Dawn precompilado con hash |
| Herramientas | `tools/gxfifo.py` | Python | Desensamblador de volcados (nombres BP, CP y XF), lector de `.dff` de Dolphin y comparación |

Parches de aurora previstos, pequeños:
1. Separar el codificador (`lib/dolphin/gx/*.cpp`) en su propio objetivo CMake, porque define los mismos símbolos C `GX*`
   que nuestro `gx.c`. El objetivo `aurora_gx` mezcla el decodificador y el render con el codificador.
2. Una entrada C mínima para escribir, publicar y vaciar la FIFO, o incluir la cabecera interna `gx/fifo.hpp` desde el
   adaptador C++.
3. Opcional: captura del frame a PNG para la verificación.

**Banderas:** `port/CMakeLists.txt` aplica a todo el directorio `-Wall -Wextra -ffp-contract=off -fwrapv
-fno-strict-aliasing -fPIC` y `-no-pie`. Hay que aislarlas en un objetivo de interfaz o añadir aurora antes, para que no
se hereden. Ninguna rompe aurora, pero sobran. El proyecto pasa a `C ASM CXX` solo con `SCON4_GFX=aurora`, y `scon4-core`
y los tests siguen sin C++.

### 3.3 Interfaz de backend (C)
```c
typedef struct GxMemView { u8* base; u32 size; } GxMemView;            /* la RAM de consola (gmem; base variable en la Vita) */
typedef struct GxBackend {
    int  (*init)(const GxBackendConfig* cfg);                           /* ventana, rutas userPath/cachePath */
    void (*submit)(const u8* fifo, u32 len, const GxMemView* mem);      /* la FIFO de un frame (bytes de hardware) */
    void (*present)(void);                                              /* GXCopyDisp de pantalla */
    void (*restore_state)(const GxRegFile* regs);                       /* tras un rollback: reemitir todo el registro */
    int  (*events)(GxEvents* out);                                      /* cerrar, foco, tamaño (lo de mando es del otro agente) */
    void (*shutdown)(void);
} GxBackend;
```

### 3.4 El traductor a aurora (`backend_aurora.cpp`)
Recorre la FIFO del frame con `gxdec`: copia lo que es igual al hardware y reescribe solo lo que lleva direcciones.

| Entrada (hardware) | Salida para aurora |
|---|---|
| CP 0xA0+i (base) | Nada en el momento. En cada dibujo que usa el atributo `i` indexado, el traductor calcula el **índice máximo**, recorriendo los vértices, y emite `LOAD_ARRAYBASE\|i`. Lleva puntero = `gmem_host(fís)`, tamaño = (máx + 1) · paso (solo crece dentro del frame) y `le = 0`. aurora vuelve a subir el array si cambia el tamaño |
| `CALL_DL` (0x40, dirección y tamaño) | Se analiza la lista en la RAM de consola y se emite **en línea** (aurora ignora un `CALL_DL` anidado), con el mismo cálculo de arrays |
| BP image3 de un mapa | `LOAD_TEXOBJ` con puntero, tamaño (image0), formato y mipmap (filtro de mode0 / max_lod de mode1). **texObjId** = id estable por (dirección, formato, ancho, alto, tlut). **Versión** = xxh3 del contenido, calculado una vez por frame y textura. Un id que no se usa en N frames se libera con `DESTROY_TEXOBJ` |
| BP 0x64/0x65 | `LOAD_TLUT`: puntero de 0x64 y entradas de 0x65, con el desplazamiento de TMEM convertido a **ranura**. Con las regiones por defecto del SDK, `(tmem − 0x80000) >> 9` = 0x200 + 16·i para i < 16 y 0x300 + 64·(i − 16) para el resto. La TLUT de la textura (BP 0x98..) se traduce igual |
| BP 0x49/0x4A/0x4B/0x4D + 0x52 (copia a textura) | `LOAD_COPY_SRC`, `LOAD_COPY_DST` y `LOAD_COPY_DEST` antes de 0x52 |
| BP 0x52 con el bit 14 (copia de pantalla) | Fin de frame: se quita del flujo y se llama a `present` |
| `__GXSendFlushPrim` y demás | Iguales (aurora los acepta) |

### 3.5 Qué se queda en el hilo del juego y qué no
- **Hilo del juego** (corrutinas, determinista, serializable): todo el código del juego y de HSD, `gx.c` (estado en
  `__GXData` y bytes en el búfer), el *callback* de `GXDrawDone` inmediato (como hoy), el VI virtual de 59,94 Hz y
  `GXPeekZ` modelado.
- **Lado del host** (pila del host, hilo principal): `gxdec` y el traductor, aurora (su hilo de FIFO y su *render worker*),
  SDL, el ritmo real y ImGui.
- **Paso de un lado a otro:** en `GXCopyDisp` de pantalla, el hilo del juego llama a `gfx_frame_end()`. Esta hace una
  **llamada en la pila del host**: un `gos_host_call(fn)` nuevo, que conmuta a `host_coro`. No se puede llamar a Dawn,
  Vulkan, Mesa o SDL desde una corrutina de 256 KiB en la RAM de consola (`port/include/coro.h:22`). En la pila del host:
  1. `submit`;
  2. `drain` de aurora, para que su hilo termine de leer la RAM de consola antes de que el juego siga y la cambie. En la
     consola existe la misma carrera; HSD la ordena con `GXDrawDone`;
  3. espera hasta el instante real del frame N (N · 16,683 ms);
  4. `aurora_end_frame`, `aurora_update` y `aurora_begin_frame`.
- **Ritmo:** el monitor del usuario es de 100 Hz (memoria de lsfg-vk). Con vsync FIFO el juego iría a 100 frames por
  segundo, 1,67 veces más rápido. Hay que marcar el ritmo con el reloj del host a 59,94 Hz y presentar en modo
  *immediate*/*mailbox*, o con VRR (decisión D5).

### 3.6 Determinismo, estado serializable y rollback
- **Regla: nada del backend escribe en la RAM de consola ni en el tiempo virtual.** `GXDrawDone` sigue siendo inmediato.
  `GXPeekZ` sigue con el modelo «EFB recién borrado» de T5.67: los destellos solo se ocultan fuera del *viewport*. Leer la
  profundidad real (con la instantánea de aurora) cambiaría el estado del juego según la GPU (D4).
- **La FIFO de cada frame es una función determinista del estado.** Su hash por frame se puede añadir al lockstep y a
  `SCON4_PAD_LOG`. Saldría igual en Linux, Windows y Vita, porque lleva direcciones físicas.
- **Rollback.** Como HSD no reenvía el estado que cree puesto, el estado de GX de la «GPU» forma parte del estado del
  juego. Igual que los savestates de Dolphin, que guardan las memorias BP, CP y XF.
  1. En cada frame guardado se guarda también el **`GxRegFile` de `gxdec`** (unos 20 KB) y el mapa de TLUT de TMEM.
  2. Al restaurar, se resimulan los frames con la FIFO en modo *análisis sin dibujar*: se actualiza el registro y no se
     envía nada.
  3. Antes del primer frame que se presenta, `restore_state` reemite el registro completo a aurora.

  El escritor no guarda estado entre frames: el búfer está vacío en los límites de frame. Las cachés del traductor (ids,
  hashes, tamaños) solo afectan al render y se rehacen por contenido.

  <!-- RKO (07/11/26 10:59) — T7.19 --> **Hecho en T7.19** (docs/f7/estado_gx.md): formato GXES v1 de 9400 B, `gxtrad_analizar` (análisis
  sin dibujar) y `gxtrad_restaurar_todo` (registro + TLUT). La reemisión va en un frame de aurora ANTERIOR al presentado (aurora toma
  el borrado al empezar el frame); las copias del EFB a textura no están en el estado (pendiente para L3). La columna 8 de
  SCON4_PAD_LOG es el hash de la FIFO por frame (verificacion.md §4.1).

### 3.7 La Vita (vitaGL)
- **Licencia:** vitaGL es LGPL-3.0 / GPL-3.0 y envuelve OpenGL sobre sceGxm (https://github.com/Rinnegatamante/vitaGL).
- **Sombreadores:** se compilan en tiempo de ejecución a partir de GLSL traducido, y para eso el usuario tiene que extraer
  `libshacccg.suprx` de su consola.
- **Lo que no cambia:** con la frontera B, el juego, `gx.c`, `gxfifo` y `gxdec` son iguales. Solo cambia la base de
  memoria, que ya es configurable (ADR 005).
- **Lo que hay que escribir para el backend:**
  - generador de sombreadores del TEV (referencias: `lib/gx/shader.cpp` de aurora, MIT, y `PixelShaderGen` de Dolphin,
    GPL-2.0+, compatible);
  - conversión de vértices en la CPU (BE → float);
  - decodificación de texturas en la CPU: se puede llevar `texture_convert.cpp` a C. CMPR → UBC1/DXT1 de sceGxm está por
    confirmar en vitaGL;
  - caché de programas.

  Es lo más grande de las 60-150 h que estima ADR 005.
- **Rendimiento:** el A9 a 444 MHz es el riesgo principal. El traductor y el decodificador en C no pueden depender de
  nada de x86.

### 3.8 Encaje del visor de entrenamiento
`framedata.c` ya da en coordenadas de mundo las cápsulas de golpe (p0, p1, radio) y las esferas de recepción
(`tools/framedata/README.md`, columnas `cajas` y `esferas`).
- **Fase 1:** dibujo 2D con **ImGui** sobre el frame. Se proyecta en la CPU con la cámara de combate guardada (vista de la
  CObj actual + `GXGetProjectionv`/`GXGetViewportv`, como `fn_8014D41C`). No toca la FIFO ni el estado de GX y solo existe
  en escritorio, como pide ADR 005.
- **Fase 2 (opcional):** alambre 3D inyectado en la FIFO antes de `GXCopyDisp`. Hay que salvar y restaurar el registro
  con `gxdec`, porque HSD cachea el estado.

## 4. Spikes y orden de trabajo

### 4.1 Spike `dffview` (recomendado y nuevo respecto al plan)
- **Qué es:** Dolphin graba *FIFO logs* (`.dff`) con el estado inicial (memorias BP, CP y XF y TMEM), la FIFO de cada
  frame y las actualizaciones de memoria (texturas, arrays, DL). El usuario graba en Dolphin 2609 unos 30-60 frames del
  título y otros tantos de un combate. Un lector de `.dff` carga las actualizaciones en un búfer con la forma de la RAM de
  consola, pasa la FIFO por `gxdec` y el traductor, y la dibuja con aurora.
- **Qué da:**
  - **la primera imagen de GNT4 en aurora sin depender del productor del port**;
  - la referencia exacta de Dolphin para la misma FIFO: su FIFO Player hace la captura y el SSIM separa el backend del
    productor;
  - un banco de pruebas del traductor con datos reales: TEV, formatos, copias.
- **Más adelante:** la FIFO del port en el frame del título se puede comparar byte a byte con la de Dolphin. Es una
  comprobación más fuerte que el SSIM. El agente de verificación sabe cómo alinear frames.
- **Formato:** `Source/Core/Core/FifoPlayer/FifoDataFile.h` de Dolphin (GPL-2.0+, compatible).

### 4.2 Spike `hsdview`
- **Qué es:** un ejecutable pequeño que arranca como `scon4-core` (gmem, DOL, DVD sobre la ISO y gos). En una corrutina con
  pila de consola, como `port/tests/test_hsd_jobj.c`:
  1. carga un `.dat` con el cargador del juego (FPK/PRS de slib);
  2. saca el JObj raíz (`HSD_ArchiveGetPublicAddress`) y crea una CObj en perspectiva y LObj;
  3. en cada frame: `HSD_CObjSetCurrent` → `HSD_JObjDispAll` → `GXCopyDisp`, con el productor y aurora reales.
- **Para qué sirve:** comprueba **la cadena del port** con un solo modelo (DL indexadas, texturas BE, TEV de un material,
  envolventes). Con ImGui se elige el fichero y la animación. Queda como herramienta para depurar materiales.
- **Cuándo:** el antiguo propósito del spike («DL y texturas BE») ya lo cubre aurora, así que pasa a ser el primer render
  en vivo del port, después del productor.

### 4.3 Orden hasta la primera imagen del título y de un combate
El detalle de cada tramo está en el resumen estructurado. En resumen:
1. **T7.1** aurora fijada + ventana vacía con el color de borrado.
2. **T7.2** `gxdec` + traductor, con pruebas de FIFO sintéticas sin ventana.
3. **T7.3** `dffview` (el usuario graba en Dolphin) → **primera imagen de GNT4**.
4. **T7.4** escritor común + shims redirigidos + gancho de ppcdiff + shadow2.
5. **T7.5 y T7.6** `gx.c` con FIFO y estado sombra (incluidos los 11 nulos), `__GXInitGX` y el resto de UNIMPL de render.
6. **T7.7** volcado y hash por frame + determinismo de la FIFO + comparación con el `.dff`.
7. **T7.8** `hsdview`.
8. **T7.9** bucle real (llamada en la pila del host, presentación, ritmo de 59,94 Hz) → **título**.
9. **T7.10** combate.
10. **T7.11** copias del EFB, sombras y efectos.
11. **T7.12** rendimiento (caché de pipelines, p99).
12. **T7.13** registro de GX en el estado guardado (rollback).

La superposición de cajas va después, o en paralelo con el visor.

## 5. Riesgos
1. **aurora cambia mucho y no tiene releases.**
   - Puede cambiar el dialecto `GX_AURORA` (numeración y campos) y el traductor depende de él.
   - Mitigación: fijar el SHA, aislar el traductor en `backend_aurora.cpp` con pruebas sin ventana y actualizar solo a
     propósito.
2. **Fidelidad del TEV y la mezcla en WebGPU.**
   - No hay operaciones lógicas (`GX_BM_LOGIC`).
   - Las líneas y los puntos anchos se emulan.
   - Están por ver la textura Z (`GXSetZTexture`), las texturas indirectas y las copias del EFB con formatos raros.
   - El `dffview` lo detecta pronto.
3. **Tamaño de los arrays:** se calcula por dibujo recorriendo índices. Hay un coste de CPU, pequeño, y un riesgo con
   índices fuera de rango; se acota a la ventana de gmem.
4. **Identidad de las texturas:**
   - el hash por contenido cuesta unos ms por frame si hay muchas texturas grandes;
   - sin desalojo, la memoria de la GPU crece con las cargas de escena.
5. **Concurrencia:** el hilo de FIFO de aurora lee la RAM de consola de forma asíncrona. Hace falta `drain` al final del
   frame (~1-2 ms sin solaparse) o copiar los recursos.
6. **Fugas de no determinismo:** `GXPeekZ`, el tiempo de *draw done* y cualquier lectura de la GPU. La regla de §3.6 lo
   evita.
7. **Rollback sin el registro de GX en el estado guardado** = fallos visuales tras cada rollback (§3.6).
8. **Pilas:** llamar a aurora o Dawn desde una corrutina desbordaría la pila (256 KiB); hay que usar la pila del host.
9. **Choque de símbolos `GX*`** entre el codificador de aurora y nuestro `gx.c` (parche 1). Banderas del port que se
   heredan en aurora.
10. **El shim actual da una FIFO falsa** aunque cada función «case»: 11 nulos con estado, `__GXInitGX` sin portar y
    shadow2. Además, `HSD_ShadowStartRender` produciría un `GXBegin` sin datos, y el procesador de aurora interpreta lo
    siguiente como vértices o muere con un opcode desconocido (FATAL).
11. **Tirones por compilación de pipelines** (WGSL → SPIR-V → RADV) en cada combinación de TEV nueva, lo que va contra el
    p99 < 16,6 ms. Mitigación: caché de pipelines de aurora y precalentamiento con volcados de FIFO de todos los
    personajes y escenarios.
12. **Sin modo sin ventana** en aurora: las pruebas automáticas de imagen necesitan el escritorio o un parche.
13. **Vita:** aurora no sirve allí. El backend propio (shaders del TEV, decodificación en CPU) y el rendimiento del A9 son
    lo caro.
14. **Mapa de memoria:** la RAM de consola se mapea en 0x80000000 antes de iniciar aurora (ya es así en `main`). Dawn y
    Mesa reservan después y el núcleo no pisa el mapeo fijo. Hay que vigilarlo en Windows (F9).
15. **Rutas fuera del repo:** aurora crea `~/.local/share/<app>` y su caché si no se le da `userPath`/`cachePath`.

## 6. Decisiones para el usuario
Están en el resumen estructurado (D1-D8), con opciones, pros, contras y recomendación. En corto:
- **D1** frontera = FIFO de hardware;
- **D2** aurora con `FetchContent` desde el espejo, actualizado, a un SHA + `patches/aurora/`;
- **D3** Dawn precompilado con sha256;
- **D4** `GXPeekZ` determinista;
- **D5** ritmo con el reloj del host + *mailbox* (¿tu monitor tiene FreeSync?);
- **D6** sí al `dffview`, con 20-30 min tuyos en Dolphin;
- **D7** ampliar `gx.c`, no compilar dos veces `libs/dolphin/src/gx`;
- **D8** superposición primero con ImGui.

## 7. Órdenes para el usuario (sin sudo; no hay que instalar nada)
- `rmdir ~/.local/share/Demo`: carpeta vacía que creó el ejemplo de aurora en mi prueba (§8).
- Antes de fijar aurora (T7.1), refrescar los espejos: `~/Projects/scon4-decomp/tools/mirrors.sh`. El de aurora es del
  24/09 y upstream va por el 20/10.
- Para el `dffview` (T7.3), con la carpeta de usuario del proyecto y nunca `~/.config/dolphin-emu`:
  ```
  dolphin-emu -u ~/Projects/scon4-decomp/build/dolphin-user -e ~/Projects/scon4-decomp/orig/G4NJDA/G4NJDA.iso
  ```
  Luego, en Herramientas → Reproductor FIFO: grabar unos 60 frames en el título y otros 60 en un combate, y guardar los
  `.dff` en `~/Projects/scon4-decomp/build/t7x/dff/`.

## 8. Lo hecho en este tramo
- Clones de solo lectura de los espejos (`git clone --shared`): `build/t574/imagen/aurora` (08122911) y
  `build/t574/imagen/dusklight` (b245c6be).
- `build/t574/imagen/aurora-build`: configuración y compilación de `gx_fifo_tests` y `simple`, con sus logs
  `configure.log`, `build_fifo_tests.log`, `build_simple.log` y `run_simple_offscreen.log`.
- `build/t574/imagen/pruebas/gx_inventario.py` → `gx_inventario.tsv`: las funciones de `gx.c` frente al SDK.
- `build/t574/imagen/pruebas/fifo_sin_shim.py` → `fifo_sin_shim.tsv`: funciones con FIFO en el asm, C en el port y si
  llegan a un shim.
- **Escritura fuera del repo, sin querer:** al ejecutar `simple`, SDL creó `~/.local/share/Demo` (vacía, 15:03). No la he
  borrado (regla «NO BORRES NADA»). Ver §7.
- No he tocado nada del repo (src, port, tools, docs, git), ni los espejos, ni he usado sudo.

## 9. Fuentes
- Repo:
  - `docs/progress.md`;
  - `docs/adr/003-guest-memory.md`, `004-gekko-fp.md` y `005-objetivos-y-plataformas.md`;
  - `docs/f5_workflow.md` (T5.48-T5.62) y `docs/ppcdiff.md` («`--fifo`»);
  - `tools/framedata/README.md`;
  - `port/CMakeLists.txt`, `port/src/os/gx.c`, `vi.c` y `gos.c`, `port/include/coro.h`, `port/src/core/scon4_core.c`;
  - `include/game/sdk.h`;
  - `src/game/pobj3.c`, `video.c` y `code_800d9434.c`, `src/sysdolphin/baselib/shadow2.c`;
  - `libs/dolphin/src/gx/*.c` y `__gx.h`, `configure.py` (`SDK_MATCHING`), `build/frontier-G4NJDA.tsv`;
  - el plan, en `(plan interno)` (§F7).
- aurora (`build/t574/imagen/aurora` @ 08122911):
  - `README.md`, `docs/building.md` y `LICENSE`;
  - `CMakeLists.txt`, `extern/CMakeLists.txt`, `cmake/AuroraDawnProvider.cmake`, `AuroraDependencyVersions.cmake`,
    `aurora_gx.cmake` y `aurora_core.cmake`;
  - `include/aurora/aurora.h` e `include/dolphin/gx/GXAurora.h` y `GXGeometry.h`;
  - `lib/gx/fifo.{hpp,cpp}`, `command_processor.cpp`, `regs.cpp` y `dl.cpp`;
  - `lib/dolphin/gx/GXDispList.cpp`, `GXTexture.cpp`, `GXFrameBuffer.cpp`, `GXManage.cpp`, `GXCpu2Efb.cpp` y
    `GXGeometry.cpp`;
  - `lib/dolphin/vi/vi.cpp`, `lib/gfx/texture_convert.cpp`, `lib/aurora.cpp`, `lib/main.cpp`;
  - `tests/CMakeLists.txt`, `tests/gx_fifo_test.cpp` y `examples/simple.c`;
  - la rama `origin/fifo-player` (`lib/gx/fifo_capture.cpp` y `tools/fifo_player.cpp`).
- Dusklight (`build/t574/imagen/dusklight` @ b245c6be): `.gitmodules`, `CMakeLists.txt`, `src/m_Do/m_Do_main.cpp`,
  `src/dusk/stubs.cpp`, `src/d/d_drawlist.cpp`, `libs/JSystem/src/J3DGraphBase/J3DShapeDraw.cpp`, `README.md` y
  `LICENSE.md`.
- Web:
  - https://github.com/encounter/aurora (commits recientes por la API: `8e356df6ea`, 20/10/26);
  - https://github.com/encounter/dawn/releases/tag/v20260807.225922 (tamaños de los paquetes);
  - https://github.com/Rinnegatamante/vitaGL (licencia y compilador de sombreadores en tiempo de ejecución);
  - Dolphin, formato `.dff`: https://github.com/dolphin-emu/dolphin/blob/master/Source/Core/Core/FifoPlayer/FifoDataFile.h.

## 10. Hecho en T7.5 (23/10/26): gxdec y el traductor a aurora
<!-- RKO (23/10/26 17:58) — T7.5: lo hecho (workflow de 5 agentes) y lo que queda abierto -->

| Pieza | Fichero | Pruebas |
|---|---|---|
| Decodificador común | `port/src/gfx/gxdec.{h,c}` (contrato en gxdec.h; decisiones de hardware en la cabecera de gxdec.c) | `gxdec`: FIFO a mano con su texto esperado, los 8 prims × 8 VAT, 4000 configuraciones de vértice contra la codificación del SDK, fuzz de 30 000 búferes; además ASan+UBSan y 750 000 entradas de fuzz de invariantes (R1) |
| Oráculo independiente | `tools/gxfifo.py` (texto, desensamblar, comparar) y `tools/gxfifo/corpus.py` (380 casos: 8 a mano, 61 por tema, 11 dudosos, 300 al azar) | `gxdec_oraculo`: el C y el Python, escritos por separado, dan el mismo texto canónico en los 380 casos (y 0 distintos en 3000 mutaciones) |
| Backend nulo | `port/src/gfx/backend_null.c` (`gx_backend_nulo`) | dentro de `gxdec` |
| Traductor a aurora | `port/src/gfx/gxtrad.{h,c}` (C99; qué sale y qué se reescribe, en la cabecera de gxtrad.h) | `gxtrad`: bytes exactos, fuzz de 1500 FIFO y el corpus; `gxtrad_aurora` (preset con ventana): la salida pasa por el procesador de órdenes **real** de aurora sin ventana, como sus gx_fifo_tests, sin FATAL y con el estado esperado |
| Backend de aurora | `port/src/gfx/backend_aurora.cpp` (`gx_backend_aurora`, solo con ventana) | `backend_aurora_enlace`; aún no se llama desde el juego (T7.14) |

Todo en el objetivo `scon4_gx` (C99), que se compila en los cuatro presets; también con `arm-vita-eabi-gcc` (R2).

**Fallos que encontraron las revisiones (arreglados):** CALL_DL sin alinear a 32 (el C y el Python se equivocaban igual: el CP
mira `& ~31`); `comparar` daba por bueno un caso aunque el binario fallara; el backend nulo perdía el volcado al iniciar dos
veces; la id de textura no incluía el muestreador (mode0/mode1), y aurora no lo habría vuelto a enlazar; y mode1 con más niveles
de mip de los que admite WebGPU (o min_lod > max_lod), que habría hecho caer aurora.

**Abierto** (para los tramos de imagen; ninguno lo produce hoy el juego):
- Rollback: el mapa de paletas de TMEM (ranuras cargadas) no está en `GxRegFile`; `gxtrad_restaurar` no lo repone (§3.6).
  <!-- RKO (07/11/26 10:59) — T7.19 --> **Resuelto en T7.19:** va en `EstadoGx` y lo repone `gxtrad_restaurar_todo` (docs/f7/estado_gx.md).
- `DESTROY_TEXOBJ`/`DESTROY_TLUT` de ids sin uso: sin hacer; la tabla de ids del traductor crece (aurora barre las suyas).
- Un error de gxdec para el frame entero; Dolphin salta la orden y sigue. Si el spike dffview (T7.6) trae frames raros, decidir
  si gxdec debe saltar.
- Alias de CP (0x31-0x3F, 0x51-0x5F…) sin plegar; el índice 0xFF/0xFFFF de POS (Dolphin salta el vértice) cuenta en idx y en
  el tamaño que se sube; la comprobación de NBT3 es algo más amplia que lo que lee el hardware.
- aurora lee texturas, paletas y arrays de la RAM al procesar la FIFO (fin de frame), no en el momento de la carga.
- Una copia a textura con destino fuera de la vista emite `LOAD_COPY_DEST 0`, que casaría con cualquier textura de puntero 0.

## 11. Hecho en T7.6 (23/10/26): la primera imagen de SCON4 fuera de Dolphin
<!-- RKO (23/10/26 19:10) — T7.6: lector de .dff, dffview y lo que falló -->

El usuario grabó con el FIFO Player de su Dolphin 2609 60 frames del título y 60 de un combate (`build/t76/titulo.dff` y
`combate.dff`; son de **SG4JDA**, SCON4 2.1.0). `dffview` los pinta en la ventana de aurora a 59,94 fps: el título completo y un
combate de Naruto contra Temari en la cascada, con el HUD, el agua y el polvo (capturas en `build/t76/visor/capturas/`).

| Pieza | Fichero | Pruebas |
|---|---|---|
| Lector de `.dff` (formato de Dolphin, versiones 1-6, LE y BE) y reproductor (RAM de MEM1 con las actualizaciones en su sitio; el estado inicial como FIFO, como el FifoPlayer) | `port/src/gfx/dff.{h,c}` (C99, en scon4_gx) | ctest `dff` (sintéticos, cortes, corrupciones, fuzz con ASan+UBSan); `dff_info` para las grabaciones reales |
| Oráculo independiente del lector | `tools/gxfifo.py dff info\|texto` | el texto canónico de los 120 frames reales, idéntico al del lector en C (1,33 millones de líneas) |
| Visor | `port/src/gfx/dffview.cpp` (solo con ventana) | a mano: `build/port-linux-gcc-ventana/src/gfx/dffview build/t76/combate.dff` (Esc/Q salir, espacio pausa, → un frame; `--frame N`, `--capturas DIR`) |

Cifras: título, 605 dibujos por frame; combate, unos 2240; **0 errores de gxdec, 0 de gxtrad y 0 avisos de aurora**. Traducir
cuesta 0,5 ms por frame en el título y 1,3 ms en el combate.

**Por qué salía negro al principio** (dos fallos, arreglados):
1. **BP 0x59 (desplazamiento del scissor):** el hardware guarda (desplazamiento + 342) >> 1 y lo resta; aurora lee cada campo
   como un número con signo de 9 bits y lo suma. El 0x02ACAB del juego movía el scissor 684 píxeles. gxtrad lo convierte
   (prueba `prueba_scissor_desp`). Otra lección de «comprobar el dialecto de aurora en su código».
2. **Las texturas del `.dff` llegan DESPUÉS del dibujo que las usa:** Dolphin graba la memoria de una textura al vaciar el lote
   de dibujos, en la orden de estado siguiente. Con las actualizaciones en su posición, el frame 0 se dibujaba con la RAM a cero.
   `DffRepro.texturas_antes` aplica las de textura al empezar el frame (como las «early memory updates» de Dolphin).

**Capturas sin tocar aurora:** al final del frame se inyecta una copia del EFB a una textura RGBA8 de 640×480 y se lee con el
readback de aurora. Sirve para la puerta de imagen (T7.18).

**Abierto:**
- Una **cuña negra abajo a la izquierda** en el combate (frames 30 y 45: el suelo más cercano a la cámara). Puede ser un recorte
  con el plano cercano o el rango de profundidad de WebGPU frente a la GC. Hay que compararlo con el mismo frame en el FIFO Player.
- aurora resta 340, no 342, al origen del viewport (`xf_load_viewport`): 2 píxeles de desplazamiento. Sin medir.
- Sin referencia de Dolphin para el SSIM: el usuario puede capturar los frames 0, 15, 30 y 45 en su FIFO Player.
- `dffview` usa cabeceras internas de aurora (gx/fifo.hpp, readback, window): revisarlo al cambiar el SHA de aurora.
- aurora no vuelve a subir un array con el mismo puntero y tamaño a mitad de frame sin INVAL_VTX (0 casos en las grabaciones).

## 12. Hecho en T7.7 (23/10/26): el escritor común de la FIFO
<!-- RKO (23/10/26 20:52) — T7.7 -->

- **`include/guest/gxfifo.h`** (contrato) y **`port/src/os/gxfifo.c`** (en libscon4_os): el «WGPipe» del port, con tres modos
  (descartar por defecto, búfer por frame y gancho). `SCON4_GXFIFO=bufer` y `SCON4_GXFIFO_LOG=F` (una línea por frame:
  frame, bytes y hash FNV-1a), con el límite de frame en el gancho de `HSD_PadRenewMasterStatus`, el mismo de
  `SCON4_PAD_LOG` (en T7.10 pasará a la copia de pantalla).
- **Los 37 shims de las 17 TU** (más los compuestos `shape_fifo_vec`, `ps_fifo_pos` y `ps_fifo_rgb`), **GXPosition2f32/
  GXColor4u8** (gx.c) y los **8 bytes de HSD_ShadowStartRender** escriben ya por él. El resto de gx.c, en T7.8-T7.9.
- **ppcdiff `--fifo`** usa ahora el gancho de gx_fifo (ya no reescribe la TU): ve las escrituras directas y, desde T7.8, las de
  gx.c. **Las 64 funciones** que escriben en la FIFO (las 61 del inventario, HSD_ShadowStartRender, psDispSub y psDispSubAppSRT)
  dan **0 DISTINTOS** en orden, tamaño y valor, con los mundos de sus validaciones de T5.x (tabla en docs/ppcdiff.md, «T7.7»).
- **Nada cambia en el juego:** los 21 escenarios dan SCON4_PAD_LOG, informe de UNIMPL, stderr y frame data idénticos a HEAD,
  con descartar y con búfer. La FIFO es determinista (mismo hash en cada frame en dos ejecuciones). Bytes por frame en vscom:
  menú ≈ 3 KB, selección ≈ 5 KB, combate ≈ 26 KB de media y hasta 136 KB (solo lo que el juego escribe directo; el estado de
  gx.c y las DL de los modelos llegarán en T7.8-T7.9). Coste del modo búfer: dentro del ruido.
- Abierto: 3 funciones con validación débil (sin mundo dirigido: fn_80115DFC, fn_80103590, fn_8011BFC0) y el mundo «glow» de
  T5.65, muy lento; comentarios antiguos que aún dicen «sin efecto hasta F7» en 7 TU.

## 13. Hecho en T7.8 (23/10/26): gx.c escribe su FIFO (1/2)
<!-- RKO (23/10/26 22:33) — T7.8 -->

- **`port/src/os/gx.c` partido** en `port/src/os/gx/` por fichero del SDK (attr, bump, displaylist, framebuf, geometry, init,
  light, misc, pixel, tev, texture, transform) + `gx_interno.h`; ppcdiff encuentra cada función en su fichero.
- **Escriben su FIFO como el SDK** (y su estado sombra en `__GXData`), validadas con `ppcdiff --fifo` contra el asm (0 DISTINTOS;
  tablas en docs/ppcdiff.md, «T7.8»): píxel y copia (los 11 shims nulos pasan a C real; GXSetFog con la aritmética del asm;
  GXInit con sus BP/CP/XF; nuevas GXSetFieldMask, GXSetDispCopyFrame2Field, GXClearBoundingBox y GXFlush), transformaciones
  (GXLoad*MtxImm, viewport, proyección, scissor), geometría (GXBegin con el volcado del estado sucio, `__GXSetVCD`/`__GXSetVAT`,
  genMode), atributos y `GXCallDisplayList`; y, de la revisión, los BP de bpMask de `__GXFlushTextureState`/`__GXSetIndirectMask`,
  `GXInvalidateTexAll` y `__GXSetTmemConfig`. Las 64 funciones del juego de T7.7, siguiendo sus GX, siguen con 0 DISTINTOS.
- **`SCON4_GXFIFO_GXDEC=1`** (con `SCON4_GXFIFO=bufer`): gxdec sobre la FIFO de cada frame con la RAM de consola. **vscom y
  sg4_vscom: 0 frames con error de 2995** (antes, 2946), 438,7 MB recorridos al 100 %, 3,77 millones de dibujos y 93,5 millones
  de vértices en 3000 frames. La sombra de `__GXData` coincide con el registro de gxdec en todo lo de T7.8; lo que difiere (TEV,
  suTs de texturas, vatA1-7) es de T7.9.
- **El hash de RAM de SCON4_PAD_LOG (columna 6) cambia frente a T7.7** desde el frame 1: `__GXData` (0x80245800-0x80245DB0) se
  actualiza como en la consola y DrawDone (0x80277780) pasa a 1. Fuera de eso, volcados de RAM, escenas, informe de UNIMPL y
  frame data idénticos. Se quitó una dependencia de basura de la pila del host: el relleno de la `HSD_VIStatus` local de
  `HSD_InitComponent` (memset solo en el port, `src/game/initialize.c`).
- Abierto: TEV, texturas, luces, bump y `__GXInitGX` (T7.9); ppcdiff no admite escrituras en MMIO (GXInit, con una copia
  privada); `tools/mut.py` no compila las TU de os/gx (le falta `-iquote`).

## 14. Hecho en T7.9 (24/10/26): gx.c escribe su FIFO (2/2)
<!-- RKO (24/10/26 18:53) — T7.9 -->

- **Todo el SDK de GX que alcanza el juego escribe su FIFO y su estado sombra como el SDK** (tablas en docs/ppcdiff.md, «T7.9»):
  - **TEV y bump** (gx_tev.c, gx_bump.c): las 23 funciones de GXTev/GXBump del DOL; nuevas GXSetZTexture, GXSetIndTexCoordScale,
    GXSetNumIndStages y GXSetTevColorS10. GXSetAlphaCompare era nula.
  - **Texturas y luces** (gx_texture.c, gx_light.c): `__SetSURegs`/`__GXSetSUTexRegs`, GXLoadTexObj(PreLoaded), GXLoadTlut,
    GXLoadLightObjImm (era nula), GXSetChanCtrl/NumChans/AmbColor/MatColor; nuevas GXSetTex/TlutRegionCallback.
  - **`__GXInitGX`** (era UNIMPL): sus 75 llamadas en el orden del asm; los 8 GXPoke* (registros del PE) y GXSet/ClearGPMetric
    (gx_perf.c). Los registros de hardware (0xCC00xxxx) se escriben con `gxi_mmio_w16/w32`, una copia en el host que no es RAM de
    consola y que nada del juego lee (decisión: el port no emula el PE ni el CP).
  - Las funciones del SDK que el DOL no tiene (GXSetIndTexOrder/IndTexMtx, GXSetTevInd*, GXSetTexCoordScaleManually,
    GXPreLoadEntireTexture, GXLoadLightObjIndx…) no se portan.
- **ppcdiff --fifo sin `--stub` de callees de GX** en todas (también GXBegin, GXCallDisplayList y `__GXSetDirtyState`, que en T7.8
  iban con `__GXSetSUTexRegs` en stub); las 64 funciones del juego de T7.7-T7.8 y 41 más que dibujan, texturan o iluminan siguen con
  0 DISTINTOS. Mutaciones: 21/21 (P1), 13/13 (P2) y 9/9 (P3).
- **Herramientas:** `ppcdiff --mmio descartar|registrar` (registros de hardware en el intérprete y comparación en orden),
  `ppcdiff --tu-orig` + `mut.py` para las TU de os/gx y **`SCON4_GXFIFO_GXDEC=2`** (gxdiag.c): al cerrar cada frame compara la sombra de
  `__GXData` con el registro de gxdec, 136 registros más la copia, y lista «comparados K de 136; nunca: …».
- **Meta cumplida en los 21 escenarios:** 0 errores de gxdec y **sombra = gxdec en 2995/2995 frames** en todos, con 115-121 de 136
  registros comparados. Los «nunca» tampoco los escribe la consola: iref (solo GXSetIndTexOrder, que no está en el DOL), suTs1 de
  coordenadas que no se usan y tevc de etapas que no se usan. Lo escrito antes del primer frame pasa de 715 B a 3284 B (441 órdenes); en
  vscom, 471,8 MB de FIFO en 3000 frames (T7.8: 438,7 MB). FIFO determinista (mismo hash por frame en dos ejecuciones).
- **El juego no cambia:** en los 21 escenarios, columnas del PAD_LOG salvo la 6, escenas, stderr y frame data (fd_golpe, fd_golpe_sg4,
  fd_bloqueo, fd_aire) idénticos a HEAD; el informe de UNIMPL solo pierde `__GXInitGX` (frontera: 18 funciones); RAM igual fuera de
  `__GXData` en 20 volcados. Coste: sin variables, como HEAD; con búfer, +23 %; con GXDEC=2, ×1,8.
- **Arreglos de la revisión:** dos NaN de sumas planas en f32 (psdisp.c y tobj3.c: PPC_FADDS en el orden del asm; ningún NaN llega a la
  FIFO en los escenarios) y el punto ciego de `--mmio registrar` (no veía quitar la única escritura).
- **Abierto:** comentarios «sin efecto hasta F7»/«shims de gx.c» en 9 TU del juego (dbgline.c, scene_draw.c, pobj3.c, tex2d.c,
  code_8007a850.c, code_80103550.c, psdisp.c, code_80115dbc.c, code_800f7a88.c); el respaldo del callback de región 0 en
  GXLoadTexObj/GXLoadTlut (código muerto en el juego desde `__GXInitGX`; se queda como protección); `--dump` de las dos FIFO en ppcdiff
  (copia privada en build/t79/rev/tools_dump); los stubs de GXFifo.c/`__GXPEInit` (llaman a interrupciones del SO que el port no tiene).

## 15. Hecho en T7.10 (24/10/26): el volcado de la FIFO del port y su primera imagen
<!-- RKO (24/10/26 20:17) — T7.10 -->

- **Límite de frame en la copia al XFB** (`SCON4_GXFIFO_LIMITE=copia`, por defecto; `pad` = el de T7.7-T7.9): como el grabador de
  Dolphin (su `EndFrame` sale del BP 0x52 con `copy_to_xfb`, y el BP queda en el frame que se cierra). El registro y los diagnósticos
  cierran tras `GXCopyDisp` entera (con el corte en el BP 0x52, `SCON4_GXFIFO_GXDEC=2` vería el zmode/cmode0 provisionales del borrado);
  el volcado sí usa el corte exacto: la cola de `GXCopyDisp` pasa al frame siguiente. Una copia por frame lógico en vscom.
- **El escritor de .dff** (`port/src/gfx/dff_escritor.{h,c}`, contrato del orquestador; `SCON4_GXFIFO_DFF` en scon4-core): la
  semántica del grabador de Dolphin, comprobada en su código (UseMemory: el rango entero si cambia; vértices desde el índice 0 hasta el
  máximo sin 0xFF/0xFFFF; TLUT; copias del EFB que solo actualizan la sombra; estado inicial y TMEM), con dos diferencias a propósito:
  las texturas van en la posición del dibujo que las usa (Dolphin, en la orden de estado siguiente; `texturas_antes` deja de hacer
  falta) y fifoStart/fifoEnd son la FIFO de GX del juego (0x012035A0-0x01283580: el FifoPlayer usa esa zona como anillo). **Ida y vuelta
  en real: 3,7 millones de órdenes sin una diferencia** (texto de gxdec, arrays y texturas), salvo los destinos de copias del EFB.
- **Por qué salía negro: la cámara de HSD.** El C del port de `HSD_CObjSetCurrent` no programaba viewport, scissor ni proyección
  («estado de GX (F7): en el port no se programan»): 0 errores de gxdec y pantalla negra en dffview y en Dolphin. Portado (pasadas 0 y 3;
  ppcdiff --fifo 6000 casos, 0 DISTINTOS) y **auditoría `tools/gx_omitidas.py`** de todas las llamadas a GX que el asm hace y el C no: en
  HEAD solo salía esta; en el árbol, ninguna.
- **El origen del viewport en aurora** (la «cuña negra» de §11): aurora 8e356df resta 340 al origen (lib/gx/regs.cpp,
  `xf_load_viewport`) y el hardware y el SDK, 342; todo salía 2 px a la derecha y abajo, y en la pasada de la sombra el quad no rellenaba
  el borde de la textura, que el suelo leía con CLAMP. gxtrad lo corrige (`xf_aurora`: XF 0x101D/0x101E − 2,0 en todos los caminos).
  Grabaciones del usuario frente a Dolphin: título SSIM 0,443 → 0,996; combate 0,38-0,40 → 0,962-0,972.
- **Oráculo de imagen de un .dff**: el FIFO Player del Dolphin 2606 (`dolphin_nogui.sh` con .dff), dffview por lotes sin ventana visible
  y `tools/oracle/img_cmp.py` (docs/oracles.md).
- **LA PRIMERA IMAGEN SALIDA DEL PROPIO PORT** (`build/t710/b/primera/final-v3/`): el menú de G4NJDA (シングルプレイ, Sakura y las cartas) y
  el «Main Menu» de SCON4, y los combates de las dos versiones (intro «いざ尋常に» / «Get Ready…», HUD, personajes y escenario), pintados por
  dffview desde los .dff del port e iguales a lo que pinta Dolphin con los mismos .dff: menú SSIM 0,988-0,990, combate 0,985-0,989.
- **Abierto:** bordes de sprites 2D y del HUD (filtrado o rasterizado de aurora) y la banda del agua del combate del usuario; las pasadas 1
  y 2 de la cámara (sin escenario); el «límite conocido» del escritor (RAM reescrita a mitad de frame) sin medir; comparar el port con
  el juego real en la misma escena necesita el mando en Dolphin (T7.15).
- **Revisión** (<!-- RKO (24/10/26 20:46) -->): en los 21 escenarios, el juego igual salvo el estado de render (fuera de `__GXData`/DrawDone solo
  cambian 15 palabras de `PsDispMtx` —proyección y recorte de psDispParticles, que solo lee el dibujo de partículas: comprobado en el
  asm—); GXDEC=2 con el límite de copia, 0 errores y sombra = gxdec en 2998/2998 frames de cada escenario; cortes iguales a los de las
  grabaciones del usuario; .dff deterministas; ida y vuelta con escenas nuevas (selección a 4, otro combate): 2,18 M órdenes sin
  diferencias; imagen de 3 volcados nuevos frente a Dolphin, SSIM 0,968-0,991 (lo que difiere es el filtrado y el LOD de texturas de
  aurora: moiré de la valla y agua lejana). Abiertos menores: gxdec no salta los índices 0xFF/0xFFFF ni pliega los alias de CP como
  Dolphin (el juego no los produce), el límite solo corta en GXCopyDisp (Dolphin, en cualquier BP 0x52 con copia), el cierre del .dff
  dentro del manejador de señal, y una textura que solape en parte un destino de copia del EFB (0 casos en 7 .dff).

## 16. Hecho en T7.13 (05/11/26): hsdview, el primer dibujo en directo del port
<!-- RKO (05/11/26 17:20) — T7.13 -->

- **Qué es.** `hsdview ISO` (preset linux-gcc-ventana; `build/port-linux-gcc-ventana/src/gfx/hsdview`) dibuja EN DIRECTO un modelo .dat de la
  ISO con el C del port de punta a punta y en el mismo proceso: cargador del juego (FPACK_OpenHead, LoadObj, fn_8006C0E8) → HSD → gx.c → la
  FIFO del port → gxtrad → aurora (lo de T7.10 era diferido, por .dff). Panel de ImGui (el de aurora: imgui 1.91.9b-docking, dibujado en la
  pasada de la superficie, nunca en el EFB ni en las capturas): modelo, animación (lista, pausa, paso, velocidad), cámara orbital y cifras
  (bytes de la FIFO, errores de gxdec, ms de juego/traducción/aurora). Teclas: Esc/Q, espacio, flechas, Re Pág/Av Pág; ratón para girar.
  `hsdv-volcar ISO --lista | --modelo N …` hace lo mismo sin ventana (una línea por frame «n bytes fnv1a64 errores»; `--dff`, `--ciclo K`).
  Contrato `port/src/hsdview/hsdv.h`; lado del juego en `port/src/hsdview/` (librería `scon4_hsdv`, todos los presets), lado del host en
  `port/src/gfx/hsdview.cpp` y `aurora_comun.{hpp,cpp}` (sacado de dffview: arranque, `--oculta`, capturas, `--lote`, limitador).
- **La escena, como la monta el juego.** hsdv_juego.c corre la inicialización de main y de GAME_Main y, cada frame, el cuerpo del bucle de
  GAME_Main: luces (GObj fn_800A0728 + la ambiental con difusa de combate, la luz 0 de stg/008, que deja XF 0x100A = 0x2B2B2C como en un
  combate), CObj en perspectiva de 25° (como fn_8009F92C, dibujado por fn_80064120), el modelo en su GObj (como seq2A_model_gobj, fn_80064C0C)
  y, en los luchadores, `0x40000|0x800` y m+0x110 = 1 con el toon de fn_800A0434 (como seq46_models). Animaciones: el reproductor .mot del
  juego (fn_8006EBCC, fn_8006EA3C, handle_mot_flags; solo las entradas no vacías: la tabla tiene 504 huecos) o las de HSD del propio .dat.
  Antes del primer frame con modelo llegan siempre 73 frames de la inicialización (m_boot.c: arranque y carga, con su fundido).
- **El patrón de T7.14.** El juego corre en sus corrutinas; al cerrar cada frame (límite de copia de T7.10, un diagnóstico de gxfifo que ve
  los bytes antes de vaciarse) llama al host en una pila propia de 8 MiB (hsdv_pila.c, ucontext, preparada antes de `PPC_SET_NI(1)`: el host
  corre con su MXCSR). aurora se inicia en la primera llamada (después de gmem_init). Por frame basta `gxtrad_frame` sobre la FIFO entera y
  `aurora_end_frame` (su drain asegura que aurora ha leído la RAM antes de volver al juego). La `HsdvOrden` entra en un solo punto (principio
  del frame): con las mismas órdenes, la FIFO por frame y el .dff son idénticos con ventana (con limitador), oculta y sin aurora.
- **Catálogo (8).** Naruto e Itachi (G4NJDA y SG4JDA; el .dat es el mismo en las dos ISO: SCON4 cambia los .mot y el .seq), escenario 001,
  Oiroke no Jutsu (`chr/nar/1102.dat`) y un remolino de chakra (`chr/nar/1004.dat`) —las técnicas están en los …1000.fpk; los …3000.fpk son
  solo sonido de MusyX— y `chr/ita/1900.dat`, una carta de prueba de mezclas del TEV que se quedó en el disco (útil para materiales).
- **Validación (revisión).** 36 casos (catálogo × 2 ISO × reposo, cámara y animación 0): FIFO hsdview = hsdv-volcar, .dff idénticos, 0
  errores de gxdec. Frente al FIFO Player de Dolphin con ese .dff: personajes SSIM 0,989-0,998 (bordes), escenario 0,969 (agua y LOD de
  aurora, como en T7.10). 1500 cargas y liberaciones (`--ciclo 2`) sin fugas: la FIFO queda exactamente periódica. dffview tras el refactor:
  120 capturas con el md5 de HEAD. Coste por frame en lote: juego 0,4-0,55 ms, traducción 0,12-0,19, aurora 0,75-1,1.
- **Las manchas negras (sesión con el usuario).** Los personajes salían con zonas negras opacas que Dolphin pintaba igual: el negro estaba en
  la FIFO. Era la silueta de la sombra (primer DObj del hueco 1 del luchador): en combate solo se dibuja en el render de la sombra
  (ortográfica, gris, copia a textura); con `0x800`, fn_80064568 la oculta en el pase normal. Se encontró con `dffview --quitar-dibujos` por
  tramos frente a la FIFO de un combate real del port. **Lección:** el oráculo de Dolphin con la FIFO del propio port valida gxtrad y aurora,
  no que la escena esté bien montada; para eso, comparar con la FIFO de una escena real del juego.
- **Abierto:** la ambiental es la del escenario 008 para todos (el 001 en combate tiene la suya); sin sombras en el suelo (HSD_Shadow) ni
  suelo; el encuadre automático usa las articulaciones (corta el pelo del Oiroke); dos tiras de color de las manos (variantes 1501/1514) en el
  pase normal; el contrato dice que la orden inicial se aplica «antes del primer frame», pero llegan antes los 73 de la inicialización
  (dejarlo escrito en el contrato de T7.14).

## 17. Hecho en T7.14 (05/11/26): el bucle real y la primera imagen del título en directo
<!-- RKO (05/11/26 21:16) — T7.14 -->

- **Qué es.** `scon4-core boot ISO --ventana [--mando] [--visor]` (preset linux-gcc-ventana) presenta el juego entero en directo:
  título, demo, menús, selección y combate, con la FIFO del port → gxtrad → aurora en el mismo proceso. El usuario lo jugó con mando y
  ventana (fluido, la ventana responde; la pausa del entrenamiento se abre con START mantenido, a confirmar en Dolphin en T7.15).
  Diseño y variables en `docs/f7/ventana.md` §6, §7 y §10; aquí, lo que toca a la imagen.
- **La llamada en la pila del host (A).** `gos_host_call` (`port/include/os/gos_host.h`, contrato del orquestador; `port/src/os/gos_host.c`):
  una sola corrutina del host, 8 MiB de pila en el montón (mmap con guarda), cambio de contexto de `coro.h` (nada de ucontext ni de x86 fuera
  de `coro*`), el host sin FTZ y el entorno del juego intacto al volver, reentrante, unos 24 ns por llamada. Si no se puede reservar la pila,
  aborta (llamar en la pila del juego rompería el lockstep sin avisar). Sustituye a las tres pilas ucontext de T7.2-T7.13 (ventana.c,
  input/pila_host.c, hsdview/hsdv_pila.c); `pila_host.{c,h}` se borró en el cierre. `coro_ftz` (en coro.c) es ahora la única copia del FTZ por
  arquitectura. Prueba `gos_host` en los 4 presets.
- **El bucle (B).** La ventana es un diagnóstico de gxfifo en la copia al XFB; fuera el `--wrap=VISetPostRetraceCallback`. Un frame de
  ventana por copia, al ritmo del retrace virtual (ventana.md §7). Cada copia: eventos → frame de aurora → `gxtrad_frame` → captura →
  limitador → `aurora_end_frame` (drain antes de volver al juego).
- **Arreglos en gxtrad destapados por el juego entero:**
  - **Operaciones lógicas (BP 0x41).** aurora no las tiene y abortaba («unsupported logic op 11») en la demo de G4NJDA hacia la copia 1044.
    `cmode0_aurora` las aproxima con mezcla, con la tabla de `BlendingState::ApproximateLogicOpWithBlending` de Dolphin (GPL-2.0+, fila en
    PROVENANCE; R la cotejó entrada por entrada). Solo cambia lo que va a aurora, no gxdec ni la FIFO.
  - **Arrays en potencias de 2.** aurora vuelve a copiar el array ENTERO a su «storage» fijo de 8 MiB por frame cada vez que cambian su
    dirección o su tamaño, y aborta sin mensaje si no cabe. gxtrad emitía el tamaño exacto (índice máximo + 1) en cada tira: en la copia 3040
    de sg4_modo_4p_2cpu, 3691 LOAD_ARRAYBASE y 33,4 MB copiados para 41 KB de datos. Ahora el tamaño se redondea a la potencia de 2 siguiente
    (mín. 64, recortado a la vista): 32 LOAD_ARRAYBASE y 102 KB. `GxTradStats.bytes_arrays` lo mide; `GxTrad.arrays_exactos` (solo pruebas)
    conserva el tamaño exacto.
  - **dffview (R).** Con tamaños redondeados aurora ya no ve cambiar el array y dibujaba con los vértices de antes de la actualización de
    memoria del trozo del .dff (frame 0 del combate de SG4, SSIM 0,24). dffview emite un CP INVAL_VTX (0x48) cuando una actualización se
    solapa con un array mandado, con un presupuesto de 4 MiB por frame (un INVAL por trozo volvía a abortar); el informe dice cuántos se
    saltaron. `dffview --entero` es lo equivalente al directo; los trozos, al FIFO Player de Dolphin.
- **Sombras negras a escala de ventana (con el usuario; parche de aurora 0002).** `copy_tex` mapeaba el rectángulo de la copia del EFB con
  `map_logical_scissor` (hacia fuera); a escala no entera entraba el píxel de borde que nadie pinta, y la textura de sombra de HSD (256×256, I4,
  CLAMP) estiraba ese borde negro por el suelo. Se reproduce a 1,2, 1,4708 y 2,1458 (no a 1, 1,25, 1,5, 2, 3). El parche
  `patches/aurora/0002-copias-efb-redondeo-del-rasterizador.patch` usa `map_logical_copy_rect`, `[ceil(a−0,5), ceil(b−0,5))`, la regla del centro
  de píxel; a escala entera da lo mismo (48/48 md5). `aplicar.cmake` trata ahora los parches como serie. Es la misma familia que la «cuña
  negra» de T7.10.
- **Validación (C y R).**

  | Comprobación | Resultado |
  |---|---|
  | Lockstep L1, con ventana (oculta, sin limitador) frente a T5.80 | 75/75, 1 106 315 frames (col. 6/7, rc, última PAD-ESCENA, UNIMPL) |
  | Sin ventana frente a T5.80; con ventana frente a sin ventana | 75/75 y 75/75 |
  | FIFO por frame, con ventana frente a sin ventana | 1 106 505 copias iguales, 0 errores de gxdec |
  | Directo frente a dffview (mismo .dff) | bit a bit (título, menú, selección y combate de las dos ISO) |
  | Frente al FIFO Player de Dolphin (SSIM) | título 0,996-0,998; menús 0,988; selección 0,986-0,993; combate G4 0,986-0,990, SG4 0,974; combate a 4 0,945-0,978 |
  | Sombras a escala 1,4708 (% de píxeles casi negros, f0) | sin 0002: 71,1; con 0002: 1,78; Dolphin: 1,86 |
  | Ritmo (oculta, limitador) | 59,9401 frames/s, p99 de \|intervalo − periodo\| 11-13 µs |
  | ctest | linux-gcc 63, ventana 65, sin-sdl 57, ubsan 60; gx_fifo_tests de aurora con 0001+0002: 232/232 |

  sg4_modo_3mc_score sale con rc 139 igual que en T5.80 (fallo previo, no de la ventana).
- **Stubs de la FIFO y del PE** (GXInitFifoBase, GXSetCPUFifo, GXSetGPFifo, `__GXFifoInit`, `__GXPEInit`): nadie del juego ni del port lee lo
  que dejan; portarlos solo cambia 13 palabras constantes de RAM (FifoObj, `__GXData+0x8/+0x10`, 0x80277758-64) desde el frame 1, y con
  ello toda la columna 6. Quedan en stub; se modelarán como «C real sin interrupciones» en su propio tramo (rollback o F8). Hallazgo para el
  rollback: `GXSetDrawDoneCallback` guarda el callback en una estática del host; la consola, en `lbl_8027777C` (RAM).
- **Abierto:** los cerezos (sakura) y los árboles del fondo pixelados (filtrado y LOD de aurora, T7.16); el «storage» de 8 MiB sigue
  abortando sin mensaje si un frame lo desborda (aviso en gxtrad con `bytes_arrays`, o parche de aurora que suba solo lo que cambia);
  `dffview` por trozos en frames muy pesados (f0 del combate a 4: SSIM 0,52 frente al directo; con `--entero`, 0,99); `LlamadaFila` y
  `EntradaFila` de entrada.c/pad.c son locales en la pila del juego en las que escribe el host (como el `VaFrame` que arregló R); frames
  negros de la demo (2300-2600) y el gris del 120 (vídeo h4m, F8).

## 18. Hecho en T7.16 (06/11/26): la imagen del combate como en Dolphin
<!-- RKO (06/11/26 10:41) — T7.16 -->

- **Qué es.** Cada diferencia que se conocía del combate (los cerezos, el moiré de la valla, el agua lejana y la hierba, la banda del
  agua, los bordes del HUD, el polvo del golpe de Ino, el libro de Kakashi), con su causa probada y arreglada o explicada. Medido en
  18 estados de combate (3 guiones anclados de SG4JDA sin CPU: cerezos, agua y noche) y en los 10 de T7.15; tablas y método en
  `docs/verify/combate.md`. Lo que queda es azar o fase, no imagen.
- **Los cerezos: el filtro mag/min se elige con el LOD sin recortar (parche de aurora 0003).** El follaje de Konoha Gates - Night es CMPR
  256×256 sin mips, mag NEAR y min LINEAR (mode0 0x000180), con alpha test == 255. La GC decide ampliar o reducir con el λ **sin recortar** y
  lo recorta después (muestreo manual de Dolphin, PixelShaderGen.cpp: `is_linear = lod > 0 ? min : mag`); Vulkan/WebGPU recortan antes, y
  aurora ponía lodMin = lodMax = 0 sin mips: siempre ampliaba, a bloques. 0003: en las texturas de un nivel (gxtrad declara uno cuando el
  filtro de mip es «ninguno», también con mips en la RAM) lodMax = 32, y el sesgo suma log2(K / escala) para que a escala de ventana
  amplíe o reduzca donde la consola lo hace a 1×; las copias del EFB quedan con sesgo ≈ 0. Quedan cuatro diferencias escritas en el
  preámbulo del parche, ninguna usada por SCON4 hoy (censo de 16 141 lecturas: toda textura con mag ≠ min tiene bias 0): Dolphin pone el
  bias a 0 con mip «ninguno»; min_lod > 0 con mips; el LOD diagonal y la norma de las derivadas; Dolphin no compensa log2(K).
  Resultado frente a Dolphin manual: cerezos 0,9725 → 0,9986; vuelo de cámara 0,9517 → 0,9951; follaje (fondo.izq) 0,875 → 0,996.
  **De cerca el follaje sigue a bloques, y así sale en Dolphin manual:** es el mag NEAR del juego (la sesión del usuario lo confirmó).
- **El centro de píxel en 7/12 (parche de aurora 0004).** La GC muestrea en 7/12 del píxel (Dolphin, VertexShaderManager/VertexShaderGen:
  `pixel_center_correction = 7/12 − 1/2`); aurora en 1/2. En texturas reducidas sin mips 1/12 de píxel cambia el texel: el moiré, el agua,
  la hierba, el suelo lejano, la banda del agua (RGB5A3 64×128, max_lod 0) y los bordes del HUD y de los sprites. 0004 resta 1/12 de
  píxel lógico al origen del viewport (`map_logical_viewport`) y al rectángulo de las copias del EFB (`map_logical_copy_rect`, el del
  0002), no al scissor (Dolphin tampoco). En gxtrad rompía las copias a escala no entera (volvía la cuña negra de T7.14); en aurora, dibujo
  y copia se mueven juntos. Es K/12 píxeles del host (Dolphin mueve 1/12 del host a su resolución interna); «a escala entera da lo mismo»
  solo vale para K ≤ 5. Estados 6/9/10: 0,969/0,956/0,960 → 0,999/0,998/0,999; banda del agua 0,838 → 0,998; HUD 0,9920 → 0,9998.
- **Lo que no era imagen.** El polvo del golpe (estado 7) y el libro de Kakashi son **azar**: HSD_Rand (0x80276EF8) y get_random
  (0x80277030) se separan en las cargas; escribiendo en el port con gdb el azar de Dolphin, el polvo sale en el mismo frame y Kakashi saca el
  libro (SSIM 0,999). El estado 7 bajo (0,855) era **fase**: anclando en `mem=0x80243A20,1` el golpe de Ino da 0,997. El parpadeo de
  Jiraiya, la cara de Lee y las luciérnagas de Tanzaku, lo mismo.
- **La referencia.** El camino rápido de Dolphin (por defecto, el del oráculo) se equivoca como aurora con los cerezos: frente a él, el
  arreglo «empeora» (0,9718 → 0,9702). Las referencias de imagen van desde ahora con `-C Graphics.Hacks.FastTextureSampling=False` (los
  10 de T7.15 cambian ≤ 0,0006). El Dolphin del usuario (anisotropía 16×, que fuerza LINEAR) no es referencia.
- **Validación (revisor).** 7 escenarios con ventana oculta = sin ventana = T5.80 y FIFO por frame igual; ctest 66/66, 60/60, 63/63, 68/68;
  check.sh OK; gx_fifo_tests de aurora 232/232 sobre un clon limpio de 8e356df con 0001-0004. A 1,4708 y 2,1458 todo sube y **sin cuña
  negra** (negro en toda la imagen de vs.dff: Dolphin 3,58 %, port 3,41 %; con la cuña de T7.14 era 71,1 %). Directo = `dffview --entero`
  bit a bit en 29/29 frames.
- **Lección: parches de aurora ya aplicados.** Un cambio solo en el preámbulo es seguro (aplicar.cmake dice «ya estaba aplicado» y el árbol
  no cambia); si cambia un hunk, hay que volver a bajar aurora (`_deps/aurora-*`). Con `FETCHCONTENT_SOURCE_DIR` no corre el PATCH_COMMAND.
- **Pendiente (T7.17).** En el vuelo de cámara de 1v1 Fight (SG4JDA) el directo sale **más claro** que `dffview --entero` del mismo .dff
  (dif. RGB +41 → +5 en las copias 7547-7581, también con 0001-0002): el directo casa con el juego real en Dolphin (luma 70,6 frente a
  70,1) y el .dff con el FIFO Player (62,3 frente a 62,0-62,6). Al .dff le falta algo que el juego hace (memoria que no graba el escritor,
  un poke al EFB o un fundido fuera de la FIFO); hasta entonces «directo = dffview» no vale en ese tramo. SSIM no lo ve (0,98).

## 19. Hecho en T7.17 (06/11/26): copias del EFB, sombras y efectos
<!-- RKO (06/11/26 20:53) — T7.17 -->

- **Qué es.** Todo lo que el juego pinta copiando la pantalla, frente a Dolphin, con cada diferencia con su causa probada. Tablas,
  censo y la sesión con el usuario en `docs/verify/efectos.md`.
- **El censo (A).** Solo dos llamadas a GXCopyTex: `scr_copy` (fn_80085B2C) y la sombra de HSD (shadow2.c), más la copia al XFB. En
  los 75 escenarios (1 099 074 frames, gxtrad con `-DGXTRAD_CENSO`), **tres tipos**: la del XFB; la **copia de pantalla** 640×480 →
  320×240 RGB565 con reducción a la mitad (destino fijo 0x010B1D80), que leen la pantalla de carga congelada y el fundido entre rondas
  (NEAR), la estela del vuelo de cámara y el aura del modo de Naruto (LIN_MIP_LIN, proyectada; realimentación: cada frame lee la del
  anterior) y los anillos de refracción (LINEAR); y las **sombras** R4 256×256 con borrado (88 destinos), leídas como I4 proyectadas
  desde la posición, de 1 a 3 por dibujo. Todas con EFB RGB8_Z24, gamma 1,0, sin antialias y el filtro 8,8,10,12,10,8,8. Ni copias de
  Z ni de intensidad, ni texturas indirectas, ni GXSetZTexture.
- **El fundido del vuelo de cámara (hallazgo de R en T7.16): no era imagen.** El vuelo funde una copia de pantalla hecha en la copia
  7538, antes del tramo grabado; la RAM del port no tiene copias del EFB (no hay GPU), así que un .dff que empieza después la lee a cero.
  **`SCON4_GXFIFO_DFF_PREVIO=N`** (B) mete los N frames anteriores en el frame 0 del .dff (sus copias de pantalla pasan a copias a textura
  con la marca `DFF_BP52_PROLOGO`, bit 23 del BP 0x52, que Dolphin y gxdec ignoran) y scon4-core avisa al cerrar si algún dibujo lee una
  copia anterior al rango y qué PREVIO haría falta. Con PREVIO=9, directo = `dffview --entero` bit a bit a 1, 1,4708 y 2,1458, y el FIFO
  Player da la luma del juego real (70,13). Sin PREVIO el .dff sale byte a byte como antes. La realimentación del aura pide ~40.
- **Las manchas oscuras de la valla** (captura del usuario): sombras proyectadas legítimas (la valla multiplica su textura por las dos
  copias de sombra del frame); el juego real en Dolphin las tiene iguales (SSIM de la zona 0,998).
- **Parche 0005 (truncar a 8 bits).** La copia reducida de aurora guardaba la media bilineal tal cual; Dolphin trunca a 8 bits en sus
  dos caminos (`uint4(tex_sample * 255.0)`): 7 % de píxeles a un paso de 565 → 0 % frente a la caja 2×2 truncada.
- **Parche 0006 (copias que reducen, a su tamaño lógico) y 0007 (opción).** A escala K aurora hacía la copia a K·320×240; ampliada con
  NEAR, el fundido entre rondas salía a bloques de 2/K píxeles lógicos con bordes duros (1,4708: 0,8995 frente a Dolphin). El 0006 guarda
  el byte de mipmap de LOAD_COPY_DST y hace esas copias a su tamaño lógico con la media de la huella de cada texel (n×n muestras, exacto a
  escala entera; el sesgo del 0003 pasa a log2(K) para ellas): 0,8995 → 0,9683, y como la consola a 1× (bloques de 2×2). Pero a resolución
  alta se ve pixelado y Dolphin, con «Scaled EFB Copy», no: el 0007 lo deja como opción, **`SCON4_VENTANA_COPIAS=consola|interna`**, y el
  port fija **«interna»** por defecto (`aurora_comun.cpp`; elección del usuario). A escala 1 las dos dan lo mismo. Las sombras (sin
  mipmap) siguen a la resolución interna. Límite: una copia sin mipmap con origen ≠ 0 a escala no entera puede salir con n = 2 (ninguna
  en SCON4).
- **Parche 0008 y el filtro antiparpadeo.** El hardware aplica a todas las copias el filtro vertical de GXSetCopyFilter (BP 0x53/0x54;
  SCON4: 16/32/16 por filas); aurora lo ignoraba y Dolphin 2606 lo quita por defecto (`Graphics.Enhancements.DisableCopyFilter=True`; la
  clave en Hacks no hace nada; en Dolphin solo afecta a la copia a VRAM). **`SCON4_VENTANA_ANTIPARPADEO=1`** lo aplica con los
  coeficientes del juego, por filas lógicas, a las copias a textura y a la imagen presentada (el port copia el EFB al final del frame y
  aurora presenta esa copia: órdenes nuevas `GX_AURORA_SET_COPY_FILTER` 0x0043 y `GX_AURORA_PRESENT_COPY` 0x0044). Encendido casa con
  Dolphin `DisableCopyFilter=False` (0,997-0,999). **Apagado por defecto** (al usuario «le marea un poco»).
- **Los rótulos («Point!»)** a escala de ventana: fieles (textura C8 de 110×62 ampliada ×8 con LINEAR; Dolphin a resolución interna 2 y 3
  los enseña igual).
- **Validación.** Lockstep: 8 escenarios (R) + los de A y B, con y sin ventana = T5.80, FIFO por frame = T7.16; ctest 66/66, 60/60, 63/63,
  68/68; check.sh OK; gx_fifo_tests de aurora 232/232 con 0001-0008 sobre un clon limpio; sin cuña negra a ninguna escala.
- **Límites.** El FIFO Player dibuja como mucho 10 001 objetos por frame (`m_ObjectRangeEnd`): con PREVIO=40 su frame 0 sale negro.
  dffview por trozos aborta con un prólogo largo (8 MiB de storage): usar `--entero`. HSD_Rand sigue sin casar tras las cargas (cámaras de
  agarre y KO, partículas).
- **Lección: parches de aurora ya aplicados.** Para cambiar el comportamiento de uno que ya está en uso, un parche nuevo en serie (0007
  sobre 0006), no reescribir el hunk.
