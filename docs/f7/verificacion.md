<!-- RKO (22/10/26 15:36) — T5.74: plan de F7, parte «verificacion» (oráculo de imagen, rendimiento, lockstep y plan global) -->
<!-- RKO (22/10/26 18:03) — T7.1: la caché del modo NI sola da ×1,8; el ×2,55 de este informe incluía -march=x86-64-v3 (ver ADR 004 y 006) -->
# T5.74 · Verificación de F7 y plan global (clave «verificacion»)

Investigación sin tocar el repo. Todo lo de este informe está en `build/t574/verificacion/`. Las medidas se tomaron el
22/10/26 con el HEAD `5a7feaf` (T5.73). Las partes de imagen (aurora, capa GX, `hsdview`) y de mando (SDL3, reasignación)
son de los otros dos agentes; aquí solo aparecen cuando la verificación depende de ellas.

## 0. Resumen
1. **El oráculo de Dolphin está roto desde el 17/10.** `dolphin-emu` 2609 (cachyos-extra-v3, y también el 2609-1 de Arch
   extra) **ya no trae `dolphin-emu-nogui`**, así que `tools/oracle/dolphin_run.sh headless` falla. El `dolphin-emu-nogui`
   2606, extraído de la caché de pacman a `build/`, **funciona sin instalar nada**: sin ventana, con Vulkan y volcando PNG.
   Dos ejecuciones dan **480 de 480 imágenes idénticas byte a byte**.
2. **Cada imagen volcada ya se puede casar con su frame lógico.** Con `ImmediateXFBEnable=True` y
   `SkipDuplicateXFBs=False`, cada `GXCopyDisp` da exactamente un PNG (**1687 copias = 1687 PNG**). Un gancho del T-DOL en
   `GXCopyDisp` escribe el frame lógico de cada copia.
3. **Comparar por número de frame absoluto no funciona: port y Dolphin no van alineados.**
   - La semilla del juego es `seed_random(OSGetTick())` (`src/game/m_main.c:21`) y sale distinta en cada lado.
   - Las cargas asíncronas consumen frames lógicos en Dolphin y ninguno en el port, que lee el DVD de forma síncrona.
   - Medido: el título aparece en el frame 73 del port y en el 198 de Dolphin (SG4JDA, sin vídeos). La espera del título
     hasta la demo dura 707 frames en el port y 865 en Dolphin (G4NJDA).
   - Con imagen en movimiento, **un solo frame de desfase baja el SSIM a 0,76**.
   - Hace falta **forzar la semilla y alinear por anclas** (cambios de escena), no por número de frame.
4. **El SSIM ≥ 0,90 por sí solo es un criterio flojo** (calibrado con imágenes de Dolphin):
   - un hueco negro de 128×128 da 0,945;
   - cambiar el rojo por el azul da 0,985.
   - Propongo una **puerta triple**: SSIM global, peor tesela de 8×8 y diferencia media de color.
5. **Rendimiento hoy, sin imagen** (un campo de VI = 16,68 ms de presupuesto):

   | Escenario | Media | p99 |
   |---|---:|---:|
   | vscom | 1,11 ms | 2,68 ms |
   | sg4_vscom | 0,93 ms | 2,11 ms |
   | entreno | 1,83 ms | 2,53 ms |
   | partida real (6 luchadores) | 1,65 ms | 4,82 ms |

   - Hay picos de ~23 ms al cargar el menú principal (DVD síncrono).
   - El **78 % del tiempo se va en matrices**: `PSMTXConcat`, `PSMTXInvXpose` y `HSD_MtxScaledAdd`.
   - Casi todo ese coste es leer el MXCSR en cada operación de coma flotante (`PPC_GET_NI`). Con el modo NI en una
     variable, la simulación va **2,55 veces más rápida** (vscom: p99 de 1,05 ms) y los hashes salen **idénticos**.
6. **Que el tiempo real no cambie el estado ya está comprobado.**
   - Con esperas reales aleatorias de 0 a 3 ms en cada VI (lo que hará el ritmo de la ventana): 0 frames distintos de 5996
     en las columnas 6 y 7.
   - El valor que devuelve `GXPeekZ` tampoco cambia el estado: 0 frames distintos de 35 970, con 14 519 lecturas, entre
     «nada tapa» y «todo tapa». Así que el `GXPeekZ` asíncrono de aurora (instantáneas a 30 Hz de reloj real) solo afecta
     a la imagen.
7. **Dibujar sí escribe estado del juego** (matrices de los JObj en `displayfunc2.c` → `HSD_JObjSetupMatrixSub`). Para el
   rollback, la resimulación tiene que ejecutar también el código de dibujo del juego, con el backend descartando lo que
   le llegue. La línea de separación es la mitad de `gx.c` que el juego relee frente a la mitad que envía a aurora.
8. **Plan:** 23 tramos de F7 (unas 45-60 h, más ~10 h de holgura). Cinco tramos de verificación van antes de la primera ventana, porque no
   necesitan imagen. Los 665 de F5 se intercalan a partir del hito «título con imagen».

---

## 1. Punto de partida (lo que ya hay y lo que falta)
| Pieza | Estado | Fuente |
|---|---|---|
| Port headless, tiempo virtual, VI como alarma de 59,94 Hz | El juego no espera nunca al reloj real; `SCON4_MAX_FRAMES` cuenta retraces de VI | `port/src/os/vi.c`, `port/src/os/gos.c` |
| Mando reproducido por frame lógico y hashes por frame | `SCON4_PAD_REPLAY`/`SCON4_PAD_LOG` (col. 6 = .data..bss, col. 7 = montón) | `port/src/os/pad.c`, `tools/pad/README.md` |
| T-DOL (ganchos `OSReport` en Dolphin) | Funciona (probado hoy con 2606 nogui); `@pad_replay` retirado por falta de memoria | `tools/hookpatch.py`, `docs/oracles.md` |
| Películas `.dtm` | Solo se reproducen con la interfaz Qt y ventana visible (nogui no las reproduce, T4.6 s3) | `docs/oracles.md` |
| «Lockstep» | **No está definido ni implementado**. El del plan de F6 («3 combates ≥ 2 min sin divergencias») nunca se hizo | plan, `docs/progress.md` |
| Comparación port ↔ Dolphin del estado | **No existe.** Los hashes no son comparables: el SDK del port no deja el mismo estado y las regiones dependen del host | `docs/oracles.md` |

---

## 2. Oráculo de imagen

### 2.1 Dolphin instalado y cómo sacar referencias sin ventana
- **Versión:** `dolphin-emu 1:2609-1.1` (cachyos-extra-v3), instalado el 17/10/26 desde 2606-3.1 (`/var/log/pacman.log`).
  - Lista de ficheros: `pacman -Ql dolphin-emu` → solo `/usr/bin/dolphin-emu`.
  - Del paquete 2606-3.1 de la caché salen `dolphin-emu` **y** `dolphin-emu-nogui`.
  - Arch extra 2609-1 tampoco lo trae (https://archlinux.org/packages/extra/x86_64/dolphin-emu/files/).
- **Consecuencia:** `tools/oracle/dolphin_run.sh headless` (y `tdol_run.sh`, `tdol_bisect.sh`) fallan con «command not
  found». Solo funcionan `replay`/`play`, que usan Qt con ventana.
- **Solución probada sin instalar nada:**
  - `bsdtar -xf /var/cache/pacman/pkg/dolphin-emu-1:2606-3.1-x86_64_v3.pkg.tar.zst usr/bin/dolphin-emu-nogui`
    → `build/t574/verificacion/dolphin2606/`.
  - `ldd` no echa en falta ninguna biblioteca y usa el `Sys` de 2609 sin quejarse.
  - sha256 del binario: `0281303d…2116`.
  - Es frágil: depende de libavcodec.so.63, Qt6Core y glslang.so.16. Ver la decisión D1.
- **Receta** probada (headless, Vulkan, perfil aislado `-u build/…`, nunca `~/.config/dolphin-emu`):
  ```
  dolphin-emu-nogui -u $U -p headless -v Vulkan \
    -C Dolphin.Core.CPUThread=False -C "Dolphin.DSP.Backend=No Audio Output" \
    -C Dolphin.Core.SIDevice0=6 -C Dolphin.Core.SIDevice1=0 -C Dolphin.Core.SIDevice2=0 -C Dolphin.Core.SIDevice3=0 \
    -C Dolphin.Core.SlotA=1 -C Dolphin.Core.MemcardAPath=$U/card_a.raw -C Dolphin.Core.SlotB=255 \
    -C Dolphin.Core.EnableCustomRTC=True -C Dolphin.Core.CustomRTCValue=0x386D4380 -C Dolphin.Core.EnableCheats=False \
    -C Dolphin.Movie.DumpFrames=True -C Dolphin.Movie.DumpFramesSilent=True \
    -C Graphics.Settings.DumpFramesAsImages=True -C Graphics.Settings.InternalResolution=1 \
    -C Graphics.Settings.FrameDumpsResolutionType=2 \
    -C Graphics.Hacks.ImmediateXFBEnable=True -C Graphics.Hacks.SkipDuplicateXFBs=False \
    -e build/…/tdol.iso
  ```
- **Cuidado con el sistema de configuración.**
  - El sistema de los gráficos se llama `Graphics.*`, no `GFX.*`. Con `GFX.Settings.DumpFramesAsImages=True`, Dolphin
    ignoró la opción en silencio y volcó un AVI en mpeg4 con pérdidas.
  - Las PNG salen en `$U/Dump/Frames/framedump_N.png`, numeradas desde 1.
  - Con `FrameDumpsResolutionType=2` miden **640×480**; sin ese ajuste, 640×528 (el XFB crudo).
- **Reproducible:** dos ejecuciones dan 480 de 480 PNG idénticas byte a byte.
- **Casar imagen y frame lógico:**
  - T-DOL con el gancho `GXCopyDisp=XFB %08x %08x %08x\n;m:0x80223460,m:0x802775EC,r3` (frame lógico, `retraceCount`,
    destino), en `build/t574/verificacion/tdol/xfb.hooks`.
  - Con ImmediateXFB y sin saltar duplicados, en 40 s hubo **1687 líneas XFB y 1687 PNG**.
  - Por tanto, la PNG k es la k-ésima línea XFB, y esa línea da el frame lógico.
  - Sin esos dos ajustes, Dolphin salta copias duplicadas: el AVI de prueba tenía saltos de PTS de 1, 2 y hasta 12 campos.
- **Hallazgo lateral:** `dolphin_run.sh` acaba con un `kill -9` a **todos** los procesos `dolphin-emu` del usuario, también
  si tienes uno abierto jugando. Hay que matar solo el PID que lanza (tramo T7.1).

### 2.2 Alineación: por qué el frame absoluto no vale
Medido con el T-DOL `lock.hooks`, que da por frame lógico: frame, escena (`0x80223470`), modo (`0x802261EC`), semilla de
`HSD_Rand` (`0x80276EF8`) y estado de `get_random` (`0x80277030`). En el port se usó `SCON4_PAD_LOG` con `SCON4_PAD_DUMP`.

| Qué | Port | Dolphin |
|---|---|---|
| SG4JDA sin mando: escena 0 → 3 (título) | frame 73 | frame 198 |
| G4NJDA sin mando: secuencia | 0 → 3 (73) → 4 demo (780) → 3 (2777) | 0 → 1 vídeos (193) → 3 (5227) → 4 (6092) → 1 (8402) |
| G4NJDA: del título a la demo | 707 frames | 865 frames |
| Estado de `get_random` (SG4JDA, frames 300 / 800 / 2000) | `c3d304d1` / `c3d304d1` / `c3d304d1` | `bc5ca206` / `437300c7` / `437300c7` |
| Semilla de HSD_Rand (frame 300) | `70e961d4` | `001514e1` |

**Causas:**
- La semilla se toma de `OSGetTick()` en `guest_main`: tiempo virtual en el port y tiempo emulado en Dolphin.
- `DVDReadAsyncPrio` termina en el acto en el port (`port/src/os/dvd.c`, `pread` síncrono), mientras que en Dolphin la
  carga tarda N frames y el juego sigue contando frames lógicos.
- Además, el port no tiene vídeos (`h4m_play` está en stub), así que se salta la escena 1 entera.

**Consecuencias y remedio:**
1. **Semilla forzada en los dos lados:**
   - En el port, `SCON4_SEED=hex` (o el tick de Dolphin).
   - En el T-DOL, un gancho en `seed_random` que la escriba en el log y otro que fije `r3` (hookpatch no sabe escribir
     registros: se añade `@set_r3=`).
   - Sin esto, la IA de la CPU, las partículas aleatorias y la demo divergen desde el arranque.
2. **Anclas en vez de frames absolutos:** cada estado se define como «n.º de cambio de escena o menú + k frames». Los dos
   logs (`PAD-ESCENA` del port y `FRM` del T-DOL) ya dan los cambios.
3. **Mando anclado:** la tabla de mando se escribe relativa a las anclas (`padgen.py`: «espera escena=N»). Si no, una
   pulsación pensada para el ritmo del port cae en otro menú en Dolphin, porque las cargas allí son más largas.
4. **Búsqueda en ventana:** `ssim.py --ventana` compara con ±K frames y da el desfase. En cada guion el desfase tiene que
   ser **estable**; si no, el estado está mal elegido.
5. **Estados quietos donde se pueda.** En imagen con movimiento (frames de vídeo de Dolphin), el SSIM entre frames
   contiguos es 0,76, con 5 frames de distancia 0,63 y con 30, 0,53: solo vale el frame exacto. En un logotipo que se
   anima despacio, 10 frames de distancia aún dan 0,95.

### 2.3 Cómo meter mando en Dolphin sin ventana
- nogui no reproduce `.dtm` (T4.6 s3) y Qt necesita ventana visible.
- La vía sin ventana es un **`@pad_replay` comprimido por tramos (RLE) y anclado** en el hueco del T-DOL
  (0x80001900-0x80003000, unos 5,9 KB; los ganchos ocupan ~0x160 B).
- Tramos (segmentos de entrada constante) que tienen hoy los guiones:

| Guion | Filas | Segmentos | ~B a 16 B/segmento |
|---|---:|---:|---:|
| fd_golpe.pad | 14 974 | 130 | 2 080 |
| sg4_vscom.pad | 6 658 | 239 | 3 824 |
| sg4_4p.pad | 6 212 | 263 | 4 208 |
| vscom.pad | 15 907 | 1 281 | 20 496 |
| entreno.pad | 17 645 | 1 485 | 23 760 |
| chr_vs_kak_nej.pad | 35 350 | 3 472 | 55 552 |
| partida real (p889) | 12 324 | 7 985 | — |

- Los guiones de verificación (navegar y unos pocos golpes; ≤ ~300 segmentos) caben. Los combates largos y la partida
  real no: para esos queda la película `.dtm` con Qt y ventana (`dolphin_run.sh replay`, con el usuario delante).
- Hay otras vías que no recomiendo:
  - La entrada por *pipes* de Dolphin es asíncrona, así que no es determinista.
  - Ampliar MEM1 con RAMOverride cambia el mapa de memoria del juego.
  - Leer la tabla del disco desde el T-DOL añade tiempo de DVD.

### 2.4 Captura en el port
- aurora (espejo `encounter/aurora` @ `0812291`, 24/09/26) **no tiene captura de pantalla**: solo texturas, `png_io` de
  lectura y la API de offscreen (`include/dolphin/gx/GXAurora.h`).
- Hace falta un parche pequeño (`patches/aurora/`): al acabar el frame del `GXCopyDisp` cuyo frame lógico esté en
  `SCON4_SHOT=F1,F2,…`, `CopyTextureToBuffer` del framebuffer a 640×480 (escala 1×, sin MSAA) → `MapAsync` → PNG.
- **Pipelines asíncronos.** `lib/gfx/pipeline_cache.cpp` encola los pipelines (`queuedPipelines`) y crea con hilo propio
  salvo la prioridad `Blocking`. Los dibujos cuyo pipeline aún no está listo **no salen en ese frame**. En verificación
  hay dos opciones:
  - una pasada de calentamiento antes (la caché de pipelines persiste en sqlite);
  - un interruptor del parche que haga bloqueante la creación.
- **Tamaño canónico:** 640×480 en los dos lados (Dolphin con `FrameDumpsResolutionType=2`). El juego copia el EFB a un XFB
  de 528 líneas (`GXSetDispCopyYScale`), así que hay que comparar contra la copia ya escalada a 480.

### 2.5 Métrica: SSIM y algo más
- **Herramientas instaladas:**
  - ffmpeg 9.0.2 con el filtro `ssim`: `ffmpeg -i ref.png -i port.png -lavfi "[0]format=gray[a];[1]format=gray[b];[a][b]ssim" -f null -`.
  - numpy 2.5.4, scipy 1.18.1 y Pillow 12.3.0.
  - scikit-image **no** está instalado (existe `python-scikit-image` 0.26.0 en cachyos-extra-v3, pero no hace falta).
- `scripts/ssim.py` (numpy + scipy) implementa SSIM de Wang 2004 sobre luma BT.601, con gaussiana 11×11, σ = 1,5,
  K1 = 0,01 y K2 = 0,03. Da también el mapa y la búsqueda en ventana. Frente al de ffmpeg, que usa bloques de 8×8, da
  cifras parecidas pero no iguales (0,952 frente a 0,949; 0,847 frente a 0,830): **hay que fijar una herramienta**.
  Propongo `tools/verify/ssim.py`, con ffmpeg como contraste.
- **Calibración** (sobre un frame de vídeo de Dolphin, `ssimcal/`):

| Defecto simulado | SSIM | Peor tesela 8×8 | Píxeles con SSIM local < 0,5 | Dif. media RGB |
|---|---:|---:|---:|---:|
| gamma 0,9 | 0,9963 | 0,989 | 0,00 % | 7,2 |
| desplazado 1 px | 0,9649 | 0,883 | 0,09 % | 2,6 |
| remuestreo a 0,5× y vuelta | 0,9760 | 0,937 | 0,00 % | 2,1 |
| RGB444 | 0,9613 | 0,920 | 0,04 % | 7,6 |
| **hueco negro de 128×128** | **0,9446** | **0,079** | **5,35 %** | 7,0 |
| **rojo ↔ azul** | **0,9852** | 0,946 | 0,02 % | **40,0** |
| imagen plana (todo un color) | 0,6298 | — | — | — |

- **Propuesta de puerta por estado** (umbrales que se recalibran en T7.14 con las primeras imágenes reales):
  - SSIM global ≥ 0,90 (el del plan);
  - peor tesela ≥ 0,60 (o < 1 % de píxeles con SSIM local < 0,5);
  - diferencia media RGB ≤ 12.
- Así se cazan el efecto que falta y los canales cambiados, y se perdonan el filtrado, la gamma y la precisión del EFB.
- **Suelo de ruido:** Dolphin contra sí mismo da 1,0000.
- Para regresiones del propio port: golden images propias en la misma máquina, con SSIM ≥ 0,99.
- <!-- RKO (06/11/26 23:02) — T7.18 --> **Fijado en T7.18** (cómo se usa: `docs/verify/puerta.md`):
  - **Métrica** (`tools/verify/ssim.py`): SSIM de Wang 2004 en luma BT.601, gaussiana 11×11 σ 1,5, **solo ventanas enteras** (el «valid»
    de `ssim_index.m`; una implementación aparte con fftconvolve da lo mismo hasta 1e-13). **Peor tesela de 16×16**, que cuenta todo lo no
    excluido, borde incluido (con 8×8 salía negativa en casi todos los pares buenos). Frente a ffmpeg (ventanas uniformes de 8×8, paso 4):
    de 0 a +0,0023 con SSIM ≥ 0,98. Las cifras de T7.15-T7.17 salen con `--bordes reflejo --tesela 8` (el estado 8: 0,9032 reflejado,
    0,9009 con ventanas enteras, 0,8978 en ffmpeg).
  - **Umbrales frente a Dolphin, escala 1:** SSIM ≥ 0,99, peor tesela 16 ≥ 0,50 y dif. media RGB ≤ 2,0. Pasan los 49 estados juzgados
    (mínimos 0,9951 / 0,545 / 1,42) y se cazan los defectos simulados sobre frames reales: hueco negro de 32×32 (solo la tesela), canales
    R↔B (solo la dif.), efecto que falta, desplazado 1 px, la cuña negra de T7.14, el fondo con NEAR a ½ resolución o emborronado, franjas
    de 8 px en el borde; y 22 de 26 pares reales de antes de T7.16 (todos los combates; se escapan 4 bordes de texto con SSIM ≥ 0,993).
    Con los umbrales viejos de arriba solo se cazaban 5 de esos 26. Franjas de 2-4 px no se cazan.
  - **Golden** (port frente a port, misma máquina y pila): IGUAL si el md5 coincide; PARECIDA (pasa con AVISO) si SSIM ≥ 0,995, peor
    ≥ 0,80 y dif. ≤ 1,0; si no, FALLA. `--estricto`: solo el md5.
  - **Azar y fase:** 13 estados con zonas excluidas (polvo, parpadeos, luciérnagas, la animación de Sakura y de los modelos de la
    selección; el 3 excluye el 54 %: queda el texto, que es lo que cubre) y 15 `solo_port` (otra cámara al azar) que solo se juzgan en golden.
  - **Defectos reales:** aurora sin el 0004 → FALLA 41 de 49 frente a Dolphin; sin el 0003 → FALLA los cerezos (c-v, c-e); COPIAS=consola a
    2,1458 frente a golden de esa escala → FALLA 16.
  - **A escala de ventana** Dolphin 1× no sirve con estos umbrales (SSIM 0,92-0,99): ahí solo golden.

### 2.6 Los 10 estados propuestos
Mitad G4NJDA y mitad SG4JDA. Se prefieren pantallas quietas o congeladas, y cada estado lleva un ancla.

| # | Versión | Estado | Ancla y guion | Riesgo que cubre |
|---|---|---|---|---|
| 1 | G4NJDA | logotipo de Eighting (sin mando) | k frames desde el 1.er cambio de escena | 2D, fundido, texturas I8/RGBA |
| 2 | SG4JDA | título quieto | escena 3 + 120 | fondo 2D/3D, texto |
| 3 | G4NJDA | menú principal (cursor en 練習) | cambio de menú + 30 | menús, texto Shift-JIS, TEV de UI |
| 4 | G4NJDA | selección de personajes (2 cursores) | escena de selección + 60 | retratos, TLUT/CI |
| 5 | SG4JDA | selección de SCON4 (39 casillas) | igual | datos de SCON4 |
| 6 | G4NJDA | presentación del escenario (antes de «¡Lucha!») | escena 6 + 30 | escenario 3D, niebla, luces |
| 7 | G4NJDA | entreno: golpe conectando (fd_golpe) | escena 6 + frame del golpe | partículas y efectos de impacto (frame exacto) |
| 8 | G4NJDA | entreno con la pausa abierta | START + 30 (congelado) | combate quieto + menú encima |
| 9 | SG4JDA | 1人から4人 (sg4_4p) | escena 6 + 60 | 4 luchadores, rendimiento |
| 10 | SG4JDA | combate de un personaje solo de SCON4 (Itachi o Kisame) | escena 6 + 60 | modelos y texturas añadidos por SCON4 |

Opcionales:
- pantalla de victoria;
- caja de texto de la historia (p889, con `.dtm`);
- un escenario con destellos, sabiendo que la oclusión depende de `GXPeekZ` (ver 4.3).

---

## 3. Rendimiento

### 3.1 Coste de un frame hoy (sin imagen)
- **Cómo se midió:**
  - Primero con `time`: vscom, 36 000 VI → **43,6 s** con `SCON4_PAD_LOG` (montón cada 60 frames) y **40,0 s** sin log,
    o sea, 1,11 ms por VI.
  - Después, frame a frame, con un `scon4-core` privado (`tree/`, `git archive HEAD` + parche en `vi.c`:
    `SCON4_FRAMETIME` escribe ns monotónicos por retrace). Compilado con `-O2 -g` en 22 s a 4 hilos.
  - Resumen con `scripts/ftstats.py`.

| Escenario | Campos | Media | p50 | p90 | **p99** | p99,9 | Máx. | > 16,6 ms |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| vscom (G4NJDA) | 35 999 | 1,112 | 0,662 | 1,962 | **2,682** | 2,830 | 22,7 | 1 |
| vscom, solo combate (VI ≥ 1700) | 34 300 | 1,124 | 0,662 | 1,966 | 2,700 | 2,830 | 13,3 | 0 |
| sg4_vscom (SG4JDA) | 35 999 | 0,934 | 0,865 | 0,892 | **2,105** | 2,887 | 23,3 | 2 |
| entreno, en combate | 10 300 | 2,006 | 2,014 | 2,192 | 2,539 | 2,596 | 9,1 | 0 |
| partida real p889 | 14 999 | 1,652 | 0,878 | 4,031 | **4,823** | 5,626 | 23,5 | 8 |
| p889, entreno de スリーマンセル (6 luchadores) | 1 201 | 2,867 | 2,263 | 4,826 | 4,938 | 5,081 | 5,5 | 0 |

- **Los picos de ~23 ms** son cargas síncronas: VI 97, 767, 3477… de p889, siempre al entrar en el menú principal. Dan un
  campo perdido por carga: un tirón visible, pero fuera del combate.
- **Perfil** (`perf record` en espacio de usuario, vscom 12 000 frames):
  - `PSMTXConcat` 57,0 %, `PSMTXInvXpose` 14,6 % y `HSD_MtxScaledAdd` 6,3 %;
  - después, `gfn_by_guest` 2,0 %.
- **La causa es `PPC_GET_NI()`**: `include/guest/ppcfp.h` lee el MXCSR (`stmxcsr`) en cada `PPC_FMADDS` y en cada redondeo
  a simple.
  - Con NI fijo en una variable (experimento privado, `tree/build/port-ni`), vscom pasa a **0,436 ms de media y 1,05 ms de
    p99 (2,55 veces más rápido)**, p889 a 0,65 ms y 1,75 ms, y sg4_vscom a 0,35 ms y 0,81 ms.
  - Hashes de las columnas 6 y 7 en cada frame: **0 distintos de 5996**.
  - `-march=x86-64-v3` solo (con `fma` en línea) gana un 6 % (1,04 ms) y también da hashes idénticos.
  - El arreglo es portable (vale igual para la Vita): `PPC_SET_NI` guarda el modo en una variable y `PPC_GET_NI` la lee.
    Todas las corrutinas heredan NI = 1. Después, `PSMTXConcat` sigue en el 41 %: hay margen para más.

### 3.2 Cómo medir el p99 con imagen
Son dos métricas distintas y el plan las mezcla:
1. **Trabajo por frame del hilo del juego** (simulación + llamadas GX + entrega a aurora), sin vsync ni limitador. El p99
   tiene que ser < 16,6 ms; en la práctica conviene apuntar a < 8 ms, porque el rollback tendrá que resimular varios frames
   en uno. Se mide con `SCON4_FRAMETIME` (el parche de `vi.c` llevado al repo) o con marcas en `aurora_begin_frame` y
   `aurora_end_frame`.
2. **Ritmo de presentación:** con el limitador a 59,94 Hz, el intervalo entre presentaciones. Se cuentan los campos
   perdidos (> 1,5 × 16,68 ms) en 10 min de vscom, **fuera de las cargas** (los cambios de `PAD-ESCENA` las marcan), y los
   tirones de las cargas se dan aparte.

- **GPU:** aurora trae Tracy y un perfilador de marcas de tiempo (`lib/webgpu/gpu_prof.cpp`) y expone `aurora_get_stats()`
  (draw calls, pipelines en cola).
- **Monitor del usuario:** `hyprctl monitors` da DP-3 1920×1080 @ **99,65 Hz y `vrr: false`**; tiene el modo de 59,94 Hz.
  Con vsync a 99,65 Hz, un juego de 59,94 Hz tiembla: cada frame del juego se ve 1 o 2 refrescos, con el patrón 2-2-1.
  Ver la decisión D4.
- **Herramientas:** `tools/verify/ftstats.py` (media, p50, p90, p99, p99,9, máx., > 16,6 ms, > 8 ms, por rango de VI) y un
  guion que pase los 22 escenarios.

---

## 4. Lockstep y determinismo con imagen

### 4.1 Qué significa «lockstep en verde» (propuesta)
| Nivel | Qué compara | Cómo | Cuándo |
|---|---|---|---|
| **L1 interno** | port sin aurora = aurora con backend Null = aurora con Vulkan y ventana | `SCON4_PAD_LOG` con `SCON4_PAD_HEAP=1`: columnas 6 y 7 en cada frame, en los 22 escenarios y p889 | En cada tramo de imagen, y como puerta de F7 |
| **L1b ritmo** | con y sin esperas reales, con y sin pausa por pérdida de foco | igual | Una vez (T7.15) |
| **L2 externo ligero** | port ↔ Dolphin: secuencia de escenas, modo y semillas por ancla | T-DOL `lock.hooks` + `PAD-ESCENA` | T7.2 y T7.3 |
| **L2 de combate** | port ↔ Dolphin: por frame relativo al ancla, acción, frame de la acción, posición y vida de cada luchador (los campos de `SCON4_FRAMEDATA`) | T-DOL con lectura a través de punteros (hookpatch no la tiene: el ChrP está en el montón) | T7.22: valida también la frame data publicada |
| **L3 rollback** | guardar en F, avanzar N, restaurar y repetir dan los mismos hashes | instantánea del memfd de 32 MiB + ARAM + estado del host | Más adelante (prioridad 3), pero F7 no debe añadir estado escondido |

- <!-- RKO (12/11/26 22:43) — T7.22 --> **Hecho en T7.22: el L2 de combate** (docs/verify/l2_combate.md): 12 combates de frame data en las dos ISO,
  iguales a Dolphin en todas las columnas con el azar de Dolphin por frame (7/12 con el azar solo en el ancla; lo demás, alineación).
- <!-- RKO (07/11/26 10:59) — T7.19 --> **Fijado en T7.19: el L1 interno con imagen** (receta: `tools/verify/lockstep.sh`; formato de la
  columna 8: `tools/pad/README.md`, «Formato de SCON4_PAD_LOG»):
  - **Qué compara:** los 75 escenarios de la regresión de T5.80 (`build/t580/rev/lote_real.txt`, en vez de los 22 y p889 de la tabla)
    con `SCON4_PAD_HEAP=1`, en cuatro variantes: **sin0** (build linux-gcc sin FIFO, las condiciones de T5.80: SCON4_PAD_LOG BYTE A
    BYTE igual a la referencia, cabecera incluida), **sin** (port sin aurora, FIFO en búfer con gxdec y la columna 8,
    `SCON4_PAD_FIFO=1`), **nulo** (`--ventana` oculta, aurora sobre el backend Null de Dawn, `SCON4_AURORA_BACKEND=nulo`) y **ven**
    (`--ventana` oculta, Vulkan). Juicio por escenario (`tools/verify/lockstep.py`): columnas 1-7 fila a fila frente a T5.80; la columna
    8 (el FNV-1a 64 de la FIFO de GX desde la fila anterior, para ver en el frame exacto una diferencia de imagen que venga del juego) y
    SCON4_GXFIFO_LOG copia a copia (bytes, hash, frame lógico y escena; 0 errores de gxdec) iguales entre sin, nulo y ven; y rc, última
    PAD-ESCENA y el informe de UNIMPL iguales a la referencia. Dice IGUAL/DISTINTO y el primer frame distinto.
  - **Uso:** `tools/verify/lockstep.sh [-j N] [--variantes sin0,sin,nulo,ven] [--comparar] [ESCENARIO…]`; variables `SAL`, `BIN_SIN`,
    `BIN_VEN`, `LISTA`, `REF`, `SLOTS` (semáforo de ranuras compartible entre pasadas y agentes, con `SLOT_PRIO`), `TOPE`, `MEM` y
    `EXTRA_ENV`; cada ejecución con `tools/aislar.sh -m 3G`. Salidas: **0 todo IGUAL, 1 algo DISTINTO** (o una ejecución que falta), **2
    uso, 77 falta algo** (binario, ISO o referencia). Una última línea sin salto (un port que cae deja el búfer de stdio a medias:
    sg4_modo_3mc_score sale con rc=139, igual que en T5.80) no se compara, ni en SCON4_PAD_LOG ni en SCON4_GXFIFO_LOG.
  - **Resultado (07/11/26): 75/75 IGUAL en las cuatro variantes**, con 4 425 260 filas de SCON4_PAD_LOG y 1 106 505 copias de la FIFO
    comparadas. La columna 8 está comprobada por dos caminos (con `SCON4_GXFIFO_LIMITE=pad` es el hash de la línea de SCON4_GXFIFO_LOG
    en 2996 de 2996 filas, y pad y copia dan lo mismo) y discrimina (2892 valores distintos en 2996 filas). R lo reprodujo en 7
    escenarios (sin0/sin/ven, 7 IGUAL) y con mutaciones: un byte de la columna 6 de la referencia, la columna 8 de ven o el hash de una
    copia de la FIFO salen DISTINTO en el frame exacto, con rc 1.
  - **Tiempo de la pasada entera: 8281 s de reloj (2 h 18 min) con 3 ranuras**; suma por variante: sin0 3896 s, sin 5146 s, nulo
    7303 s, ven 7374 s. La columna 8 cuesta ~0,19 ms por frame (+4,5 %).
  - **ctest:** `lockstep_py` (la comparación con registros sintéticos, 9 casos, < 1 s; todos los presets) y `lockstep` (etiqueta
    `lockstep`, opcional como `imagen`: salta con 77 salvo con `SCON4_PRUEBA_LOCKSTEP=1`; 3 escenarios cortos, `SCON4_PRUEBA_LOCKSTEP_ESC`
    para otros; sin0 y sin, y nulo y ven en el preset con ventana). La pasada de los 75 es la de `lockstep.sh` a mano.
  - **Hacia L3** (sin mover nada todavía): el estado de GX ya es serializable (docs/f7/estado_gx.md) y el estado del host está
    inventariado con su regla automática (docs/f7/estado_host.md).

### 4.2 Lo que ya está medido (sin imagen)
- **El reloj real no entra en el estado.** `SCON4_PACE=jitter` (espera real aleatoria de 0-3 ms en cada retrace), vscom
  6000 frames con el montón en cada frame: **0 frames distintos de 5996** en las columnas 6 y 7. El binario privado y el
  oficial también dan 0 distintos.
- **GXPeekZ no entra en el estado.** `GXPeekARGB` del port (que en realidad es GXPeekZ, T5.67) devolviendo 0 («todo tapa»)
  frente a la z de borrado («nada tapa»), sin mando y 36 000 frames con el montón en cada frame: **14 519 lecturas y
  0 frames distintos de 35 970**. En vscom y en los 6000 primeros frames de p889 no se llama nunca.

### 4.3 Riesgos con imagen y regla de diseño
- **`GXPeekZ` de aurora es asíncrono y va con el reloj real.**
  - `lib/dolphin/gx/GXCpu2Efb.cpp` → `depth_peek::read_latest`, con la instantánea pedida a 30 Hz de `steady_clock`
    (`lib/gfx/depth_peek.cpp`, `DepthPeekSnapshotHz = 30`).
  - Por lo medido en 4.2 solo cambia lo que se dibuja (la oclusión de los destellos). Se puede usar para la imagen, con L1
    vigilando.
  - Si algún día cambia el estado, se vuelve al modelo «EFB recién borrado» del port.
- **Nada del backend escribe en la RAM de consola.** `GXCopyTex` va a texturas de GPU de aurora (no a `dest`), y
  `GXPeekARGB`/`GXPeekZ`, `GXReadDrawSync` y los tokens de PE se responden desde la mitad de `gx.c` que el juego relee, de
  forma determinista.
- **El tiempo virtual no se toca.** `OSGetTime`/`OSGetTick` siguen siendo virtuales; el limitador duerme fuera, en la
  presentación. Con la pausa por pérdida de foco (`AuroraConfig.pauseOnFocusLost`), el bucle no avanza el tiempo virtual.
- **Dibujar escribe estado del juego.** `src/game/displayfunc2.c` llama a `HSD_JObjSetupMatrixSub`
  (`src/sysdolphin/baselib/jobj7.c`) y reserva matrices (`HSD_MtxAlloc`) durante el dibujo. Para el rollback, resimular
  sin dibujar cambiaría el estado (las esferas de colisión salen de los huesos). Por eso:
  - la **mitad visible para el juego** de la capa GX (registros sombra de `__GXData`, objetos de luz y de textura en RAM)
    se ejecuta siempre;
  - la **mitad backend** (envío a aurora) se puede desactivar en la resimulación.
  - Coste de resimular con el arreglo de NI: unos 0,4-1,7 ms por frame. 7 frames de rollback caben en un campo en 1 contra
    1; en 4 luchadores, justo.
- **Estado en estáticos del host:** hay unas 60 variables `static` en `port/src/os`.
  - `gos.c` (14): `now`, cola de listos, alarmas, contextos de corrutina.
  - `pad.c` (12), `vi.c` (5: `retrace_count`, callbacks), `seqtrace.c` (3: el modelo de r7), `dvd.c`, `ai.c`,
    `musyx_shim.c`…
  - Para L3 hay que llevarlas a una estructura serializable o a GOS_STATE.
  - <!-- RKO (07/11/26 10:59) — T7.19 --> **Inventariadas en T7.19** (docs/f7/estado_host.md): en port/src/os son 81, de las que 42 son del
    juego; en todo lo que acaba en scon4-core, 211 (51 del juego). `tools/estado_host.py` con la tabla `tools/estado_host.tsv` y el ctest
    `estado_host` fallan si aparece un estático nuevo sin clasificar.
  - **Regla para F7:** el estado nuevo de presentación (ventana, aurora, limitador, visor) puede vivir en el host; el estado
    nuevo del juego, no.

---

## 5. Plan global de F7

### 5.1 Hitos visibles para el usuario
| Hito | Tramo | Qué se ve |
|---|---|---|
| H0 | T7.4 | Referencias de Dolphin de los 10 estados y lockstep ligero port ↔ Dolphin en verde (informe) |
| H1 | T7.6 | **Primera ventana** (color de borrado de `GXSetCopyClear` a 59,94 Hz) |
| H2 | ~T7.9 | **Título con imagen** |
| H3 | ~T7.12 | **Combate con imagen** (vscom reproducido en ventana) |
| H4 | T7.14 | Puerta de imagen: 10 de 10 estados pasan |
| H5 | T7.17-19 | **Mando real**: 8BitDo y arcade stick reasignables, P1 y P2 |
| H6 | T7.20-21 | **Visor**: cajas y frame data encima del combate |
| H7 | T7.23 | F7 cerrada: partida de 30 min del usuario, p99 y L1 en verde |

### 5.2 Tramos propuestos (≤ 3 h cada uno)
- Los de verificación (V) son los míos.
- Los de imagen (I) y mando (M) son orientativos: el detalle es de los otros dos agentes.
- «Usuario» = hace falta el usuario delante.

| Tramo | Tipo | Contenido | Horas | Usuario |
|---|---|---|---|---|
| T7.1 | V | **Oráculo de Dolphin sin ventana:**<br>• nogui 2606 en `build/oracle/` (o lo que se decida en D1) y `DOLPHIN_NOGUI` en `dolphin_run.sh`<br>• modo `refdump` (receta de 2.1)<br>• matar solo su PID<br>• `tools/verify/ssim.py` y `refmap.py` (PNG → frame lógico por las líneas XFB)<br>• actualizar `docs/oracles.md` | 1 h 30 – 2 h | no |
| T7.2 | V | **Semilla y anclas:**<br>• `SCON4_SEED` en el port<br>• `@set_r3`/log en `seed_random` del T-DOL<br>• anclas en `padgen.py` y `SCON4_PAD_REPLAY`<br>• lockstep L2 ligero sin mando (escenas y semillas iguales por ancla) | 2 h – 2 h 30 | no |
| T7.3 | V | **`@pad_replay` RLE anclado** en hookpatch (≤ ~300 segmentos en 0x80001900-0x80003000); L2 ligero con mando en fd_golpe, sg4_vscom y sg4_4p | 2 h 30 – 3 h | no |
| T7.4 | V | **Guiones `ssim_*.pad` y referencias** de los 10 estados (PNG, mapa de anclas, hashes en `docs/verify/estados.md`); desfase estable comprobado | 1 h 30 – 2 h | no |
| T7.5 | V | **Rendimiento base:**<br>• `SCON4_FRAMETIME` en `vi.c`<br>• `ftstats.py`<br>• **caché de NI en `ppcfp.h`** (tests de ppcfp, `ppcdiff_all`, 22 escenarios y p889 con hashes iguales); cifras antes y después | 1 h 30 – 2 h | no |
| T7.6 | I | aurora fijada a un commit (+ `patches/aurora/`) y opción CMake del port; ventana con el color de borrado y limitador de 59,94 Hz (H1). Riesgo: compilar Dawn | 2 h – 3 h | sí (ver la ventana) |
| T7.7 | I | spike `hsdview` (listas de dibujo y texturas BE) | 2 h – 3 h | no |
| T7.8 – T7.12 | I | capa GX con backend (shim → aurora): estado, texturas y TLUT, TEV, listas de dibujo, copias EFB; render HSD; H2 y H3. **En cada tramo, L1 en los escenarios que toque** | 5 × 2-3 h | a ratos |
| T7.13 | V | **Captura en el port:** parche de aurora `SCON4_SHOT=F…` (640×480, 1×), modo de verificación con pipelines bloqueantes o calentamiento | 2 h | no |
| T7.14 | V | **Puerta de imagen:** `tools/verify/ssim_all.sh` (10 estados, triple umbral recalibrado, informe con mapas) → H4 | 1 h 30 – 2 h | no |
| T7.15 | V | **L1 con imagen:** 22 escenarios y p889 sin aurora / Null / Vulkan con ventana; esperas, pausa por foco y GXPeekZ de aurora | 2 h | opcional |
| T7.16 | V | **Ritmo y p99 con imagen:** limitador, vsync o modo de 59,94 Hz (D4), métricas de 3.2, tirones de carga | 2 h | sí (mirar tirones) |
| T7.17 – T7.19 | M | SDL3 (gamepad y joystick en crudo), reasignación por dispositivo y jugador, fichero legible, asistente, conexión en caliente → H5 | 3 × 2-3 h | **sí** (8BitDo, arcade stick) |
| T7.20 – T7.21 | I/V | **Visor de entrenamiento:** superposición de cajas y esferas (datos de `framedata.c`, solo lectura), frame data en directo, pausa y avance frame a frame; L1 con el visor encendido → H6 | 2 × 2-3 h | sí (validar a la vista) |
| T7.22 | V | **L2 de combate:** T-DOL con lectura a través de punteros; frame data del port frente a Dolphin en fd_golpe y fd_bloqueo (2-3 personajes) | 2 h 30 – 3 h | no |
| T7.23 | V | **Cierre de F7:** balance (SSIM, p99, L1, L2), partida de 30 min del usuario con mando, ADR 006 y memoria | 1 h 30 | **sí** |

- **Suma:**
  - verificación, ~22 h;
  - imagen, ~14-21 h (según el agente de imagen);
  - mando, ~6-9 h;
  - visor, ~5 h.
  - **F7 ≈ 45-60 h**, más ~10 h de holgura (el plan decía 60-120 h).
- **Se pueden hacer antes de tener imagen:** T7.1-T7.5 (y T7.7, que es un spike). T7.5 adelanta el arreglo de NI, que
  ahorra la mitad del tiempo de todas las ejecuciones largas y de los workflows de F5.

### 5.3 Cómo intercalar lo que queda de F5 (665 funciones que ningún escenario alcanza)
- **Hasta H2:** nada de F5 salvo caídas (los escenarios ya no tocan nada sin portar).
- **Desde H2 (título con imagen):**
  - el usuario puede **navegar a mano** por menús, opciones, historia y misiones;
  - cada recorrido se graba como guion (padgen o `.dtm` → tabla) y abre frontera nueva con el modo híbrido;
  - propongo **1 tramo de F5 por cada 2-3 de F7**, con un workflow por grupo:
    1. menús y opciones (se ven ya en F7);
    2. historia y cajas de texto;
    3. misiones;
    4. ナルトの世界 y récords;
    5. lo que aparezca.
  - A ~70-145 funciones por workflow (T5.66-T5.73), las 665 son **5-8 tramos de workflow**.
- **La tarjeta** sigue en stub «sin tarjeta» durante F7. Es de F8, con `.gci` compatible con Dolphin: aurora trae CARD
  sobre kabufuda, con `.gci` y `.raw`.

### 5.4 Lo que F7 deja para F8 y F9
- **F8 sonido (MusyX + DTK):**
  - el bucle de presentación de F7 debe llevar el reloj detrás de una interfaz, para que F8 pueda esclavizar el vídeo al
    audio o al revés sin tocar el tiempo virtual;
  - verificación: espectrograma o correlación frente a la salida de audio de Dolphin (volcado WAV de Dolphin).
- **F8 vídeo HVQM4:**
  - con los vídeos, la escena 1 de G4NJDA debería durar lo mismo que en Dolphin (5034 frames sin mando), y se comprueba
    con las anclas;
  - las anclas de T7.2 siguen valiendo.
- **F8 tarjeta:** `.gci`/`.raw` intercambiables con Dolphin; la receta del oráculo usa una tarjeta raw sin fichero
  (determinismo, T4.6).
- **F9 Windows:**
  - aurora con D3D12 o Vulkan;
  - `coro_x86_64.S` tiene que guardar también **xmm6-xmm15** (ABI de Win64), no solo los callee-saved de SysV;
  - `fma` de MinGW contrastada con `mslchk` (T5.73) antes de fiarse de la libm de MSL;
  - mismos hashes L1 que en Linux con los 22 escenarios.

---

## 6. Riesgos
1. **El oráculo depende de un binario de Dolphin que ya no se distribuye** (nogui). Si se actualizan ffmpeg, Qt6 o glslang,
   dejará de cargar. Remedio: compilar nogui fijado (D1).
2. **Deriva de frames por cargas y semilla distinta.** Sin semilla forzada y anclas no hay comparación posible de estados
   con movimiento ni de combate. Una carga asíncrona dentro de una escena (retratos de la selección) puede dejar incluso
   desfases dentro del ancla: la búsqueda en ventana lo detecta.
3. **El SSIM global es poco sensible** a lo que falta en zonas pequeñas y al color. Por eso la puerta triple (2.5); sus
   umbrales se calibran con imágenes reales.
4. **Pipelines asíncronos de aurora:** sin calentamiento, las capturas de los primeros frames de cada escena salen
   incompletas.
5. **Estado escrito por el dibujo y lecturas del backend:** L1 tiene que pasar en cada tramo de imagen, no solo al final.
6. **Rendimiento:** con el arreglo de NI, el presupuesto sobra en Linux. Para el rollback (7 frames de resimulación) y la
   Vita, `PSMTXConcat` sigue siendo el cuello. Los tirones de carga (~23 ms) se ven con ventana.
7. **Monitor de 99,65 Hz sin VRR:** temblor si se usa su vsync. Hay que decidir el ritmo (D4).
8. **Compilar Dawn y aurora** puede pasar de 15 min y exigir dependencias (lo dirá el agente de imagen).
9. **`dolphin_run.sh` mata todos los `dolphin-emu`:** si el usuario tiene Dolphin abierto mientras corre un oráculo,
   pierde la partida. Se arregla en T7.1.

## 7. Decisiones para el usuario (con recomendación)
- **D1 — Dolphin para el oráculo** (2609 ya no trae `dolphin-emu-nogui`).
  - (a) **nogui 2606 extraído de la caché de pacman** a `build/oracle/`, sin instalar nada.
    - Pros: 0 h, probado hoy.
    - Contras: se rompe con la próxima subida de soname de ffmpeg, Qt o glslang, y desaparece si `paccache` limpia la
      caché y no se ha copiado antes.
  - (b) **Compilar `dolphin-emu-nogui`** de upstream fijado a una etiqueta, en `~/Projects/scon4-oracle`.
    - Pros: robusto.
    - Contras: ~30-60 min de compilación, que la lanzas tú.
  - (c) Bajar el paquete a 2606 y retenerlo con IgnorePkg (sudo).
    - Contras: choca con tus actualizaciones y con el Dolphin de jugar.
  - **Recomiendo (a) ahora, copiando el `.pkg` de 2606 al proyecto, y (b) cuando falle.**
- **D2 — Entrada en Dolphin para las referencias.**
  - (a) **T-DOL con tabla RLE anclada.**
    - Pros: sin ventana, automatizable y repetible.
    - Contras: unas 3 h de herramienta, y solo guiones cortos (≤ ~300 segmentos).
  - (b) **Películas `.dtm` grabadas por ti, reproducidas con Qt y ventana.**
    - Pros: ya existe y sirve para partidas largas.
    - Contras: ventana en tu escritorio, tienes que estar delante, y la entrada va por VI (cuesta anclarla).
  - **Recomiendo (a) para los 10 estados y (b) para recorridos largos (historia).**
- **D3 — Puerta de imagen.**
  - (a) Solo SSIM ≥ 0,90 (el plan).
  - (b) **Puerta triple** (SSIM ≥ 0,90 + peor tesela ≥ 0,60 + diferencia media RGB ≤ 12), recalibrada en T7.14, con los
    10 estados de 2.6.
  - **Recomiendo (b):** (a) deja pasar un hueco de 128×128 (0,945) y los canales cambiados (0,985).
- **D4 — Ritmo en tu monitor** (99,65 Hz, sin VRR).
  - (a) **Limitador propio a 59,94 Hz sin vsync.**
    - Pros: ritmo exacto del juego.
    - Contras: puede haber tearing.
  - (b) Vsync con el monitor en su modo de 59,94 Hz mientras juegas (`hyprctl keyword monitor …`, temporal).
    - Pros: ni temblor ni tearing.
    - Contras: hay que cambiar de modo.
  - (c) Vsync a 99,65 Hz.
    - Contras: temblor visible (cada frame se ve 1 o 2 refrescos, patrón 2-2-1).
  - **Recomiendo (a) por defecto, con (b) como opción del port** («usar el modo de 60 Hz»). (c), no.
- **D5 — Intercalado de F5** (665 funciones).
  - (a) **1 tramo de F5 por cada 2-3 de F7 desde H2.**
  - (b) F5 solo cuando algo bloquee.
  - (c) Un bloque de F5 entero tras cerrar F7.
  - **Recomiendo (a):** con imagen encuentras frontera nueva navegando, y no se acumula.
- **D6 — Caché de NI en `ppcfp.h`** (cambia el «NI = MXCSR.FTZ» de la ADR 004 por «NI en una variable que pone
  `PPC_SET_NI`»).
  - (a) **Sí, en T7.5.** Simulación 2,55 veces más rápida y hashes idénticos (medido).
  - (b) Dejarlo para la fase de rollback.
  - **Recomiendo (a):** abarata también todas las ejecuciones largas y la validación de F5.
- **D7 — Lockstep de combate frente a Dolphin (L2 de combate, T7.22) dentro de F7.**
  - (a) **Sí.** Valida la frame data publicada contra el juego real.
  - (b) Solo L1 y L2 ligero.
  - **Recomiendo (a):** la tabla de frame data se publica y nunca se ha contrastado con Dolphin.

## 8. Órdenes para el usuario (opcionales; nada es imprescindible para este tramo)
- Guardar el paquete de 2606 antes de que `paccache` lo limpie (D1-a; sin sudo):
  `mkdir -p ~/Projects/scon4-decomp/build/oracle && cp "/var/cache/pacman/pkg/dolphin-emu-1:2606-3.1-x86_64_v3.pkg.tar.zst" ~/Projects/scon4-decomp/build/oracle/`
- Para la prueba de ritmo de T7.16 con D4-b, temporal y sin tocar la configuración de Omarchy:
  - `hyprctl keyword monitor DP-3,1920x1080@59.94,0x0,1` para cambiar al modo de 59,94 Hz;
  - `hyprctl keyword monitor DP-3,1920x1080@99.65,0x0,1` para volver.

## 9. Fuentes
**Repo:**
- `docs/progress.md` (cabecera, «Siguiente tramo», T5.66-T5.73)
- `docs/adr/003-guest-memory.md`, `docs/adr/004-gekko-fp.md`, `docs/adr/005-objetivos-y-plataformas.md`
- `docs/oracles.md`, `docs/f5_workflow.md`, `docs/ppcdiff.md` (`--fifo`)
- `tools/pad/README.md`, `tools/pad/run.sh`, `tools/pad/play_alineada.sh`
- `tools/oracle/dolphin_run.sh`, `tools/hookpatch.py`, `tools/tdol/mkiso.py`, `tools/tdol/pad_record.hooks`
- `tools/framedata/README.md`
- `port/CMakeLists.txt`, `port/CMakePresets.json`
- `port/src/os/{vi,gx,pad,dvd,gos}.c`, `port/src/core/scon4_core.c`
- `include/guest/ppcfp.h`, `port/src/os/mtx.c`
- `src/game/m_main.c:21`, `src/game/m_sys.c` (`seed_random`), `src/game/displayfunc2.c`, `src/sysdolphin/baselib/jobj7.c`
- `config/G4NJDA/symbols.txt` (GXCopyDisp 0x8018383C, VISetNextFrameBuffer 0x801746C4, retraceCount 0x802775EC)
- Plan: `(plan interno)` (F6-F9, estimaciones)

**aurora** (`~/Projects/scon4-mirrors/aurora.git` @ `0812291`, clonado con `--shared` en `build/t574/verificacion/aurora`):
- `README.md`, `include/aurora/aurora.h` (`BACKEND_NULL`, `vsync`, `pauseOnFocusLost`), `include/aurora/gfx.h`
  (`aurora_get_stats`)
- `lib/dolphin/gx/GXCpu2Efb.cpp`, `lib/gfx/depth_peek.cpp`, `lib/gfx/pipeline_cache.cpp`, `lib/gx/command_processor.cpp`
- `lib/webgpu/gpu_prof.cpp`, `include/dolphin/gx/GXAurora.h`

**dusklight** (`@ b245c6bef8`): `src/m_Do/m_Do_main.cpp` (bucle con `game_clock`, simulación separada de la presentación
e interpolación).

**Sistema:** `pacman -Qi/-Ql/-Si dolphin-emu`, `/var/log/pacman.log`, `/var/cache/pacman/pkg/dolphin-emu-1:2606-3.1-*`,
`hyprctl monitors`.

**Web:**
- https://archlinux.org/packages/extra/x86_64/dolphin-emu/files/ (2609-1: solo `usr/bin/dolphin-emu`)
- https://man.archlinux.org/man/dolphin-emu-nogui.6.en
- https://forums.dolphin-emu.org/Thread-compiling-dolphin-to-run-headless?pid=465982

## 10. Qué hay en `build/t574/verificacion/`
| Ruta | Qué es |
|---|---|
| `informe.md` | este informe |
| `scripts/run_t574.sh`, `scripts/ftstats.py`, `scripts/ssim.py` | ejecución del port privado, estadística de frames y SSIM (numpy + scipy) |
| `tree/` | `git archive HEAD` (port, include, src, config/G4NJDA/symbols.txt, gen_guest.py) con el parche de medida en `vi.c` (`SCON4_FRAMETIME`, `SCON4_PACE`) y `gx.c` (`SCON4_PEEKZ`); builds `port-linux-gcc`, `port-v3` (`-march=x86-64-v3`) y `port-ni` (NI fijo + v3) |
| `perf/` | tablas de mando, tiempos por VI (`ft_*.ns`), perfiles `perf_*.data` |
| `det/` | logs de los experimentos de determinismo (jitter, PeekZ, v3, NI) |
| `lock/` | port SG4JDA sin mando con volcados de RAM (semillas) |
| `tdol/`, `tdol_g4l/`, `tdol_sg4/` | T-DOL con ganchos XFB/FRM y sus ISO (`tdol_sg4/tdol.iso` es una **copia real de 1,4 GB**: la ISO de SCON4 está en ext4 y no admite reflink; las de G4NJDA son reflink) |
| `dolphin2606/` | `dolphin-emu-nogui` 2606 extraído de la caché de pacman |
| `dolphin-user*/` | perfiles aislados de Dolphin con sus volcados (AVI y PNG) y logs |
| `ssimcal/` | imágenes de la calibración de SSIM |
| `aurora/`, `dusklight/` | clones `--shared` de los espejos (solo lectura) |
| `dumps/` | vacío (el primer volcado fue al perfil) |

Nota: borré una copia temporal mía, `build/t574/verificacion/ppcfp.h.orig`, que usé para deshacer el experimento de NI en
`tree/`. Era un duplicado de `include/guest/ppcfp.h`. No toqué nada más fuera de esta carpeta. El repo sigue limpio:
`git status` vacío.

<!-- RKO (06/11/26 07:09) — T7.15 -->
## Hecho en T7.15 (06/11/26): semilla, anclas, mando en el T-DOL y los 10 estados

- **Semilla:** `SCON4_SEED` en el port (gancho `gos_seed_hook` en la rama del port de `seed_random`, src/game/m_sys.c; es la única
  siembra desde el reloj: la semilla natural del port es 0x000A535B, la de Dolphin 0x001514E1) y `seed_random@seed=` en el T-DOL.
- **Anclas y mando:** contrato `tools/pad/ANCLAS.md` (v2): `ancla`/`ancla?` en los `.pad`, tabla anclada en texto (port) y binario ANC2
  (T-DOL), condiciones `escena`, `modo`, `menu` y `mem`. Detalle en `tools/pad/README.md` y `docs/oracles.md` («Mando anclado…»).
- **L2 ligero** (§4.1) en fd_golpe, sg4_vscom y sg4_4p anclados: SEED, anclas y la secuencia entera de (escena, modo) iguales en el port
  y en Dolphin. HSD_Rand igual en el ancla 0 y distinta desde la 1 (se consume por frame durante cargas más largas en Dolphin).
- **Los 10 estados** (§2.6), con referencias de Dolphin OGL, capturas del port, desfase estable y la métrica triple de §2.5:
  `docs/verify/estados.md`. SSIM 0,855-0,998; la peor tesela 8×8 sale negativa en casi todos y hay que recalibrarla en T7.18 (y fijar
  herramienta y bordes: el estado 8 cruza 0,90 según cómo se calcule). Cambios: el estado 1 es la entrada del título (el logotipo de
  Eighting es vídeo, F8); el 2 se mide en +400.
- **Lo aprendido de la alineación:** las anclas de escena no absorben las cargas de Dolphin (esperas largas en los guiones); contra la
  CPU el combate no sale igual aunque coincida la semilla.

<!-- RKO (07/11/26 18:23) — T7.12b -->
## Hecho en T7.12b (07/11/26): validar el modo de la Vita en el PC

La Vita usa la RAM de consola con **base variable** (`SCON4_GMEM_BASE`, ADR 003 «T7.12b», docs/f7/vita.md). Antes de subir nada al
aparato, se valida en el PC con dos presets nuevos (port/CMakePresets.json; build y test presets con el mismo nombre):

| Preset | Qué es | Para qué |
|---|---|---|
| `linux-gcc-base` | `linux-gcc` + `SCON4_GMEM_BASE=ON`: la RAM es el array `__gmem_ram`, las variables del DOL salen de `gen/dolsyms.S` relativas a `.bss`, binario PIE (la RAM queda por encima de 4 GB), la ventana de pilas en un bloque del montón (`gmem_pilas`) | caza punteros del host truncados a 32 bits o tomados por direcciones de consola y valida la traducción de la ventana de pilas |
| `linux-gcc-i686` | `linux-gcc-base` en 32 bits: `-m32 -msse2 -mfpmath=sse -DPPCFP_FMA_SOFT=1`, `coro_i386.S`, sin SDL3 (no hay lib32-sdl3); necesita lib32-glibc y lib32-gcc-libs | punteros de 4 bytes y `size_t` de 32 como la Vita, y la fma soft de la Vita (la `fma` de glibc i386 no ve el MXCSR.FTZ) |

- **Uso:** `cd port && cmake --preset linux-gcc-base && cmake --build ../build/port-linux-gcc-base -j8 && (cd ../build/port-linux-gcc-base && ctest -j4)`;
  el lockstep, con `BIN_SIN=build/port-linux-gcc-base/scon4-core tools/verify/lockstep.sh --variantes sin0 [ESCENARIO…]` (igual con
  i686). El banco de la Vita compila también aquí: `cmake --build ../build/port-linux-gcc-base --target scon4-banco` (fuera de «all»).
- **Resultados al cerrar:** ctest linux-gcc 73/73, linux-gcc-base 73/73, linux-gcc-i686 67/67 (sin las 6 de SDL3). Lockstep sin0
  frente a T5.80: **identidad 75/75 IGUAL byte a byte** (1 106 315 filas; el modo por defecto no cambia de comportamiento), **base
  74/75** (sg4_modo_4p_coop, solo la columna 7 en dos ventanas cortas, por un local sin iniciar previo: ADR 006) y 14/14 en la
  revisión, **i686 42/42** (faltan 33 por tiempo: la pasada entera en i686 tarda unas 3 h). Coste por frame: base +1-4 %, i686
  ×2,9-3,2.
- **`tools/check_dolsyms.py` en modo relativo:** si el `dolsyms.ld` es de base variable (`PROVIDE(n = __gmem_ram + 0xOFF)`), cada
  variable del DOL del binario tiene que valer `__gmem_ram + OFF` y **no ser absoluta** (tipo `A` de `nm`: una absoluta no la reubica
  `vita-elf-create` y en la Vita el juego leería otra dirección); y tiene que existir `__gmem_ram`. Con `NM=arm-vita-eabi-nm` vale para
  el ELF de la Vita. En identidad comprueba lo de siempre (`ABSOLUTE(0x8…)` y que ninguna TU la defina).
- **`tools/check.sh` [3b]:** además de `ppcfp_host_test` (vectores de Dolphin), lo compila con `-DPPCFP_FMA_SOFT=1` y pasa
  `tests/guest/ppcfp_fma_test.c` en los dos modos (`PPCFP_FMA_SOFT=0` y `=1`): 2 M de casos por NI contra la `fma` de glibc con
  MXCSR.FTZ = NI, y el hash y los 320 bordes de `tests/guest/ppcfp_vectors.h`, que son los que comprueba la Vita en el aparato.
- **En la Vita** (docs/f7/vita.md §6 y §9): el banco `scon4-banco` hace el pase L (columnas 1-6 y 7 frente a la referencia de PC en
  el propio aparato) y el pase T (tiempos). Resultado: 2996/2996 con las columnas 1-6 iguales; combate p50 28,7 ms (1v1) y 78,0 ms
  (4 jugadores).

## Hecho en T8.15 (19/11/26): el lockstep con el sonido encendido
<!-- RKO (19/11/26 23:38) — T8.15 -->
- **`tools/verify/lockstep.sh --sonido`** compara con **`build/ref_sonido/`** (los 75 de T5.80 con `SCON4_SONIDO=1`, las mismas tablas del mando, dos
  pasadas byte a byte iguales): 75 IGUAL en las cuatro variantes. Sin la opción, todo como antes (referencia de T5.80). Desde T8.15, **cada cierre
  hace las dos regresiones**: apagado 75 × 4 frente a T5.80 y encendido (`--sonido`, sin0 y ven) frente a `build/ref_sonido`.
- **`SCON4_PAD_JUEGO=1|2`** añade al registro del mando el hash de la parte de juego (sin MusyX ni el audio) y del montón sin los bloques de
  MusyX; `tools/verify/juego_cmp.py` compara dos registros (`docs/f8/musyx.md` §9).
- Si un cambio de comportamiento encendido es a propósito, `build/ref_sonido` se regenera (dos pasadas) y se explica la diferencia.

