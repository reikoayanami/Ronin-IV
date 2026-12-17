<!-- RKO (25/11/26 18:53) — T9.0 (B): el renderizador de la Vita (vitaGL frente a vkvita) y cómo encaja con la capa GX/aurora -->
# Informe B · el renderizador de la Vita
**Resumen.** Recomiendo **un backend propio sobre vitaGL** que cuelga de `gxdec` (no de aurora): lotes por estado, caché de mallas de las DL, sombreadores CG
generados por configuración del TEV (102 en todo sg4_vscom) con caché GXP en ux0, y un **spike en el aparato antes de escribirlo** que decida si el camino
caliente baja a `sceGxm` directo. **vkvita no sirve para reutilizar aurora** (Dawn necesita compute y aurora lee los vértices de storage buffers con
aritmética entera, que GXM no tiene). El riesgo grande **no es la GPU sino la CPU del render**: decodificar la FIFO en un A9 (estimación 9-17 ms en 1v1).
## 1. Cómo dibuja hoy el port (leído y medido)
- Camino: juego + `os/gx*` escriben la FIFO BE (`gxfifo`) → en cada copia al XFB, `ventana.c` llama a `GxBackend.enviar` → `gxtrad_frame` (C99: recorre
  con `gxdec` y reescribe al dialecto `GX_AURORA`: arrays con tamaño, LOAD_TEXOBJ/TLUT con id+versión por hash, copias, scissor/viewport corregidos,
  logic op→mezcla, 16:9 por clases) → `aurora::gx::fifo` (hilo propio; `drain` antes de volver al juego) → WGSL por TEV, texturas decodificadas en CPU
  (`texture_convert.cpp`), paletas y readback de copias en GPU (compute) → Dawn/Vulkan. ImGui 1.91.9b de aurora (interfaz, entrenamiento, visor).
- **Portable tal cual:** `gxdec`, `estado_gx`, `dff*`, `backend_null`, el modelo de GXPeekZ, las cachés de id/versión y la lógica 16:9/HUD/visor de
  `gxtrad` (pero hoy **mezclada** con la emisión al dialecto de aurora), `sobre_soft`, y todo el ImGui de interfaz/visor (falta su renderer).
  **Atado a aurora/WebGPU:** `backend_aurora.cpp`, `ventana_aurora.cpp`, `aurora_comun.*` (34 llamadas `aurora*`: ventana, swapchain, readback, imgui).
- **Medido** (`build/t90/b/censo`, C que enlaza `libscon4_gx.a` y recorre .dff del port: `correr.sh` = build común sin ventana,
  `SCON4_GXFIFO=bufer SCON4_GXFIFO_DFF`, mando de `build/t580/rev/esc`; tablas en `build/t90/b/med/*.censo|*.fifo`):

| Escena (120 frames) | dibujos/fr | vértices/fr | dib. con PNMTXIDX (pers.) | TEV / pipelines | lotes estado/fr | texturas/fr | copias EFB/fr | gxdec PC (sin hash) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| sg4_vscom combate 1v1 | 3048 | 63 221 | 1439 / 43,9 k vért. | 23 / 26 | 264 | 88 · 0,68 MiB | 3,0 | 0,94 (0,47) ms |
| sg4_modo_ver_1v1 combate | 2071 | 50 036 | 1337 / 40,6 k | 23 / 31 | 113 | 54 · 0,74 MiB | 3,2 | 0,71 ms |
| sg4_modo_4p_2cpu (4 jug.) | **6389** | **95 337** | 2427 / 79,1 k | 20 / 30 | 191 | 66 · 1,24 MiB | 1,0 | 1,60 (0,77) ms |
| sg4_vscom entero (2994 fr) | 1252 | 29 063 | — | **102 / 125** | 107 | **305 · 5,8 MiB** en total | — | p99 1,17 ms |

  Etapas TEV por dibujo: 1-5 (casi todo 1-2). Formatos: CMPR el más usado, C4/C8 186 texturas (menús), RGB565, I4, RGB5A3, RGBA8, IA8. FIFO directa
  241-424 KB/frame y **≈ 50 % más dentro de DL** (486-918 KB con las DL en línea). gxtrad entero (con sumidero vacío): 1,1-2,5 ms/frame en el PC.
## 2. vitaGL (Rinnegatamante, **LGPL-3**: compatible con el GPL-3 del repo; el de `~/vitasdk`, libvitaGL.a de 18/07)
- GL ES 2 + GL 1.x fijo sobre `sceGxm`; CG (`GL_CG_*_EXT`) y GLSL (traductor a CG) compilados en el aparato con libshacccg vía vitaShaRK;
  `vglGetShaderBinary`/`vglShaderGxpBinary` = **caché GXP propia** (la caché del vitaGL de vdpm no guarda nada, memoria vita3k-setup). Compilar: ≈ 400 ms
  el 1.º y ≈ 88 ms los demás (Vita3K, 25/10/26) → 125 pipelines ≈ 11 s una vez → precalentado con la lista de claves de las 75 + caché en ux0.
- Texturas: DXT1 (`GL_COMPRESSED_RGBA_S3TC_DXT1_EXT`), paletas (`glColorTable`, `GL_PALETTE*_OES`), L8/LA8, 565. CMPR→DXT1 es **transcodificar**
  (orden de bytes, índices al revés, teselas 8×8), no descomprimir. Con paletas en P4/P8 todo el recorrido cabe en **≈ 6 MiB**; expandidas, 25 MiB.
- Copias del EFB: `glCopyTexSubImage2D`/`glBlitFramebuffer`/FBO; en GXM cada una corta la escena (coste a medir). Memoria: pools VRAM (CDRAM)/RAM/
  PHYCONT (`vglInitWithCustomSizes`). ImGui: el `imgui_impl_vitagl` de vdpm es de **ImGui 1.61**: usar el ImGui 1.91.9b del port con
  `imgui_impl_opengl2` (MIT) sobre el GL fijo de vitaGL, o uno propio de ~150 líneas. Trampas conocidas: splash/presentación (NO_SPLASHSCREEN),
  `vglInit*` no devuelve éxito, `glReadPixels` a cero en Vita3K.
- Referencia: **Animal Crossing Vita** (Brendonm17/ACGC-Vita-Port, licencia «Mixed» sin aclarar: solo ideas, nada de código) usa vitaGL con un fork
  que cachea estado de GXM, **fusión de dibujos**, sombreadores especializados con uber-shader de reserva, DXT en otro hilo, 50/75/100 % de 960×544 y
  MSAA 0/2/4 (https://www.gamebrew.org/wiki/Animal_Crossing_Vita, 25/11/26). Mapeo del TEV: el generador WGSL de aurora (`lib/gx/shader.cpp`, **MIT**,
  2041 líneas) es la referencia legible; Dolphin (GPL-2+) solo descripción, como siempre.
## 3. vkvita (https://github.com/DrDecki/vkvita, clon --depth 1 a20c565 del 17/11/26, **GPL-3+**, 38 commits, 9 estrellas, «Experimental, built with Claude»)
- Vulkan 1.0 parcial sobre GXM (143 funciones), SPIR-V→Cg→libshacccg en el aparato, sin compute, swapchain fijo 960×544, mips solo en potencias de 2,
  copias por CPU, una salida de color, **«the compiler has no uint»**, sin `floatBitsToInt` (docs/COVERAGE.md, SHADERS.md).
- **aurora/Dawn encima: inviable.** aurora lee los vértices BE de `var<storage> array<u32>` con desplazamientos y máscaras (shader.cpp:1986) y su readback
  de copias es compute (`copy_pack.cpp`, `efb_gather.cpp`); Dawn además exige un Vulkan completo y nunca se ha llevado a ARM32/newlib. Licencia: GPL-3
  casa con el repo (GPL-3) y con aurora (MIT)/Dawn (BSD); el problema es técnico y de madurez (un autor, sin releases). Escribir nuestro backend en
  Vulkan-sobre-vkvita no aporta nada frente a vitaGL y añade una capa experimental.
## 4. Propuesta para la ADR 008
**Decisión (recomendada A):** A) backend `gxvita` sobre vitaGL, con un camino caliente fino (pocos `glDraw*`, búferes propios mapeados) y salida a
`sceGxmDraw` si el spike lo pide · B) GXM directo desde el principio (+30-50 h: memoria, display, shader patcher, sincronía; máximo control) ·
C) vkvita (+aurora) descartada. **Arquitectura:** separar de `gxtrad` lo que no es de aurora (`gxestado`: clases 16:9/HUD, tabla de perspectivas del
visor, mapa de TLUT, ids/versiones, logic op, semántica de scissor/viewport) para que aurora y la Vita compartan lo mismo; el backend de la Vita es un
visitante de `gxdec` que produce **paquetes de dibujo** (estado + vértices LE des-indexados) en C portable, probados en el PC con un render GLES2 de
Mesa sin ventana y SSIM frente a aurora; los sombreadores salen de un IR del TEV a **CG (Vita) y GLSL ES (PC)**. Hash FNV de gxdec apagado en la Vita salvo
en lockstep (es la mitad de gxdec). **Hilos:** render en su núcleo con 1 frame de cola (lee la RAM de consola del frame anterior: posibles roturas de
1 frame en vértices dinámicos, nunca del determinismo; o `drain` serial si no cabe); **ojo: +1 frame de latencia de mando** y el trampolín de llamadas
al sistema hoy es de un solo hilo (docs/f8/vita.md) y `gos_host_call` pide 8 MiB de pila (ADR 006). C dice que CapUnlocker da un **4.º núcleo**.
**Coste por frame en la Vita (ESTIMACIÓN: lo medido en el PC × 20-36, el 36× de T7.12b es de la simulación):** gxdec sin hash 9-17 ms (1v1) y 15-28 (4 j.);
con caché de mallas de DL (≈ −50 % de bytes) y un decodificador de Vita sin visitante ni hash ≈ **5-9 ms (1v1) y 8-14 (4 j.)**, + vértices/lotes/GL
2-5 ms → **≈ 8-14 ms (1v1) y 12-20 (4 j.)** en el núcleo del render. GPU (sin medir; SGX543MP4+, TBDR): 50-95 k vértices es poco; relleno a 960×544
(0,52 Mpx, 1,7× el EFB de 640×480) ≈ 4-8 ms, 720×408 ≈ 55 %, 480×272 ≈ 25 %, + 0,5-1 ms por cada copia del EFB (1-3/frame).
**Resoluciones:** la CPU del render no depende de la resolución; la pantalla escala sola 480×272/720×408 (modos nativos del display). 960×544 por
defecto si la GPU cabe; **480×272 probablemente sobra** (por debajo de las 480 líneas del juego y no ahorra CPU); 4:3 = 725×544 con bandas, 16:9 con
la lógica de T7.22b. **Memoria:** texturas ≤ 6 MiB (P4/P8) o ≤ 25 MiB (RGBA8), FIFO 2 × 1 MiB, vértices 2 × ~3 MiB, mallas de DL ≤ 10-20 MiB, RT
3 × 2 MiB + EFB/copias ≈ 6 MiB, GXP ≈ 1-2 MiB → **≈ 30-60 MiB**, holgado frente a los 120 MiB libres medidos con el banco (CDRAM aparte).

| id | qué | h | depende | Vita+usuario |
|---|---|---:|---|---|
| T9.g1 | Spike en el aparato sin GPU y con GPU mínima: gxdec+censo con VitaSDK sobre los .dff de combate (ms reales), microbanco vitaGL (1000-6000 dibujos con cambios de estado, compilar CG y caché GXP, copia del EFB a 960/720/480) → decide A/B | 6-8 | — | sí |
| T9.g2 | `gxestado` fuera de `gxtrad` (aurora byte a byte igual: 75 apagada/encendida, FIFO y capturas idénticas) | 6-8 | — | no |
| T9.g3 | Paquetes de dibujo en C: lotes por estado, vértices LE des-indexados, caché de mallas de DL, texturas GC→Vita (DXT1, L8/LA8, P4/P8, RGBA8) con pruebas | 12-16 | g2 | no |
| T9.g4 | IR del TEV → CG y GLSL ES (etapas 1-16, ksel, alpha compare, niebla, indirectas, canales/luces); render GLES2 en el PC; SSIM frente a aurora en las 75 | 14-18 | g3 | no |
| T9.g5 | Copias del EFB, 4:3/16:9, las 3 resoluciones, GXPeekZ, presentación y ritmo; SSIM | 6-8 | g4 | no |
| T9.g6 | Backend vitaGL en la Vita: init/pools, hilo de render en su núcleo, CG con caché GXP en ux0:data/scon4/ y precalentado; capturas y SSIM frente al PC | 12-16 | g1,g5, trampolín multihilo | sí |
| T9.g7 | ImGui 1.91.9b en la Vita (renderer opengl2/propio): menú de la Vita (resolución, aspecto, MSAA), visor y frame data a 960×544 | 8-10 | g6 | sí |
| T9.g8 | Rendimiento de la imagen en el aparato (lotes, p99, 4 jugadores; qué resolución sobra) | 6-10 | g6, optimización de A | sí |

Total ≈ 70-94 h. **Validación:** lockstep sin cambios (el backend nunca escribe en la RAM de consola), SSIM frente a aurora en el PC (umbrales de T7.x:
personajes ≥ 0,98, escenario ≥ 0,96) y capturas del aparato (vita-agent-use, las lleva el orquestador) frente al render GLES2 del PC a la misma resolución.
**5. Riesgos.** CPU del render en el A9 (lo más serio; g1 lo mide primero) · coste por dibujo de vitaGL sin cifra publicada (AC Vita tuvo que fusionar dibujos y
bifurcar vitaGL) · 3203 dibujos de ≤ 4 vértices/frame con 4 jugadores (fusionarlos es obligatorio) · tirones al compilar CG la 1.ª vez · leer la RAM con
1 frame de desfase · ancho de banda compartido con la simulación (+13 % medido en T8.25 con carga de bus) · texturas comprimidas que no sean potencia de 2.
**6. Preguntas para el usuario.** 1. Sombreadores la 1.ª vez: (a) pantalla «preparando» ≈ 10-15 s una vez, (b) tirones la primera vez de cada efecto, (c) uber-shader lento mientras compila.  2. ¿Aceptas +1 frame de latencia (render en paralelo) si serial no cabe, o prefieres bajar a 720×408 antes?  3. ¿Quitar ya 480×272 o esperar a g8?  4. MSAA 0/2/4 en el menú de la Vita (en TBDR es barato), ¿sí?
**7. Para la duda de 3-4 jugadores (imagen).** Con 4 jugadores (sg4_modo_4p_2cpu frente a los 1v1): dibujos ×2,1-3,1 (6389), vértices ×1,5-1,9, dibujos de personaje ×1,7-1,8, texturas ×1,2-1,7 (sin
importancia), lotes por estado iguales (191 frente a 113-264), copias del EFB menos, gxdec ×1,6. Tras fusionar, la imagen de 4 jugadores cuesta ≈ 1,5×
la de 1v1 en CPU de render (estimación 12-20 ms): **cabe en su núcleo solo con la caché de DL y la fusión**; el cuello sigue siendo la simulación (A). (sg4_4p, modo 12, pinta como un 1v1: 1939 dibujos; C sabrá qué modo es.)
**8. Pendientes, limpieza y confirmaciones.** Pendiente: medir en el aparato (g1). LIMPIEZA: 7 filas «t90 | build/t90/b/…» (los .dff, 2 GB; ext/vkvita). Sin procesos vivos; sin ventanas (build sin
ventana), sin sonido (SDL_AUDIO_DRIVER=dummy), red solo lectura (GitHub, GameBrew; un clon --depth 1 sin compilar), sin Vita ni Vita3K, ~/.config,
partidas y tarjeta sin tocar (sin SCON4_TARJETA), TMPDIR=build/t90/b/tmp, sin commits, sin rm, árbol versionado sin tocar (`git status`: solo `?? port/gmon.out`, que es de A, avisado por A).
