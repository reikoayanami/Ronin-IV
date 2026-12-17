<!-- RKO (25/11/26 19:50) — T9.0: ADR 008, el diseño y el plan de F9 (el port a la PS Vita, solo SCON4), con las decisiones del usuario -->
# ADR 008 · F9: el port a la PS Vita (solo SCON4)

<!-- RKO (11/12/26 17:58) -->**APARCADA el 11/12/26** (T9.19b: la puerta de viabilidad NO PASA; T9.20-T9.21 suspendidos; balance y cómo retomar en `docs/f9/cierre.md`). Siguiente: F10, Windows.

Estado: **aceptada** el 25/11/26 (T9.0). Informes completos, con cifras, órdenes y fuentes, en `docs/f9/simulacion.md`, `docs/f9/imagen.md` y `docs/f9/scon4-paquete-memoria.md`
(3 agentes de investigación, sin tocar el árbol; datos de trabajo en `build/t90/{a,b,c}/`).

## Contexto

F8 está terminada (T8.27): el juego completo en C, jugable en Linux con imagen, mando, sonido, tarjeta y vídeos, y en la Steam Deck con los
mismos hashes que el PC. **F9 = el port a la PS Vita, solo para SCON4** (SG4JDA 2.1.0; ADR 005, decisión del 24/11/26), **sin rollback**
(22/10/26) y con las opciones del port de escritorio (controles reasignables, entrenamiento, visor de hitboxes, frame data). SCON4 no tiene vídeos
(`h4m_play` → `blr`, `docs/scon4/inventory.md`): el trabajo de HVQM4 para la Vita de T8.25 ya no hace falta.

Lo que ya hay de la Vita (T7.12b, T8.25): la simulación compila con VitaSDK, corre en la Vita real del usuario con el mismo estado que el PC en ARM
(lockstep, también con sonido), y el banco `scon4-banco` mide en el aparato. Falta todo lo demás: velocidad, imagen, mando, sonido en vivo,
tarjeta, menú y paquete.

### Lo que dice la investigación (T9.0)

| | Simulación (A) | Imagen (B) | Resto (C) |
|---|---|---|---|
| Cifras | **SCON4 pesa más que G4NJDA** (lo medido en la Vita era G4): 4778 PSMTXConcat por frame en 1v1 (G4 2194). Combate 1v1 en la Vita ≈ 41-46 ms sin sonido y **46-51 con sonido** (estimación: PC × 37,5, calibrado con G4) → hace falta **≈ 3×** (no 2×). 6 personajes ≈ 73 ms; selección de 4 jugadores ≈ 90 ms; menús ≈ 19 ms; 3 contra 3 ≈ 1,15× el 1v1 | Combate 1v1: 2071-3048 dibujos y 50-63 k vértices por frame, 16-23 configuraciones del TEV, 113-264 lotes de estado; todo sg4_vscom: 102 TEV / 125 pipelines, 305 texturas, 5,8 MiB. 4 jugadores: 6389 dibujos (3203 de ≤ 4 vértices), 95 k vértices | No hay SCON4 pública posterior a la **2.1.0** (01/05/2025; sus publicaciones oficiales, 25/11/26). La ISO: 1392 MiB (1211 de ficheros; 1036 sin h4m; 818 con zstd). Memoria: el banco va con 256 MiB de MAIN porque le falta `ATTRIBUTE2=12` (→ **365 MiB**, sin DMR) |
| Dónde se va el tiempo | **El 58-74 % del frame es el dibujo del juego** (`fn_80011884`; `HSD_PObjDisp` 41-60 %). El 74 % de las PSMTXConcat, el 98-100 % de PSMTXInvXpose y todo HSD_MtxScaledAdd son **matrices que solo van a GX** (≈ 54 % del 1v1). El 67 % de las muestras, en `ppcfp.h` (29 `vmrs` en PSMTXConcat en ARM). La fma soft de doble: 8 % en 1v1, 20 % en el 4p | El riesgo es **la CPU del render en el A9** (decodificar la FIFO), no la GPU: estimación 8-14 ms (1v1) y 12-20 ms (4 jugadores) en su núcleo, con caché de DL y fusión de dibujos; GPU 4-8 ms a 960×544 | Modos de > 2 personajes: 4 Player Battle, 2P vs 2CPU, Three Man Cell, Watch 3MC. Con una Vita, solo contra la CPU; 2 humanos con MiniVitaTV (DS3/DS4) |
| Herramientas | libperf (MIT; contadores PMU por hilo; `.skprx` en *KERNEL); vita-agent-use `performance` (% por núcleo, FPS, memoria); psp2-tooling **no** (pide módulos de DevKit). **CapUnlocker da el 4.º núcleo, no una frecuencia** | vitaGL (LGPL-3), libshacccg en el aparato, caché GXP propia. **vkvita no sirve** para llevar aurora (sin enteros en los sombreadores, sin compute) | `vita_create_vpk`, LiveArea en PNG de 8 bits indexado, `ATTRIBUTE2=12` |

## Decisiones del usuario (25/11/26)

| Tema | Decisión |
|---|---|
| Versión de SCON4 | **La 2.1.0** (sha1 del DOL 40bb9529…); el port rechaza otro DOL con un aviso. Una SCON4 estable nueva = **tramo aparte, T9.B**, fuera de F9 (2-3 h si solo cambian datos; 4-10 h si cambia el DOL) |
| 3-4 jugadores | F9 apunta a **1v1 y 3 contra 3 a 60 fps**. Nada se recorta antes de medir: **se decide en T9.7** con la cifra real tras optimizar (ralentizados con aviso u ocultos con un filtro del host solo en la Vita, sin tocar la simulación del PC). Perseguir el ≈ 5× no compensa. <!-- RKO (27/11/26 20:24) -->**Decisión del usuario (27/11/26, tras T9.7): en la Vita solo 1v1**; los modos de 3-4 jugadores, ocultos con un filtro del host solo en la Vita (la simulación del PC no cambia) |
| Multijugador local | **Sí, en F9**: el usuario tiene DS3/DS4; 2 jugadores locales con MiniVitaTV (ya en ur0:tai) en T9.20 |
| La ISO | <!-- RKO (25/11/26 20:16) — corregido en T9.1 -->**Corregido el 25/11/26 (T9.1):** en la Vita solo está G4NJDA.iso. Decisión del usuario: **cambiar G4NJDA por SCON4** en `ux0:data/scon4/` (el propio usuario borra G4NJDA.iso en la Vita y se sube SG4JDA ≈ 1,4 GB) en la sesión de T9.1; el banco de la Vita pasa a los escenarios sg4_*. El port la busca por el ID del disco (SG4JDA). Sin `.pak` compacto |
| Perfil en el aparato | **libperf en T9.1**. <!-- RKO (25/11/26 21:02) -->**Precisado en T9.1 (25/11/26): sin tocar `ur0:tai/config.txt`**: el banco carga `libperf.skprx` en caliente al arrancar (y lo descarga al salir), para no arriesgar YAMT (SD2Vita), vita-agent-use ni los demás plugins; un reinicio lo deja todo como estaba. Si no carga, el pase «fino» sin PMU |
| Determinismo | **El estado, idéntico al PC** (lockstep); **la FIFO de GX de la Vita puede no ser bit a bit la del PC**, validada por SSIM. NEON, solo en lo que va a la imagen |
| Sombreadores | **Pantalla «preparando»** la primera vez (≈ 10-15 s, compila los conocidos) y caché GXP en `ux0:data/scon4/`: después, nunca tirones |
| Latencia | **Se acepta +1 frame** de mando si el render tiene que ir en paralelo en su núcleo (60 fps estables a 960×544) |
| Menú gráfico | Resolución **720×408 y 960×544** (480×272 fuera salvo que T9.19 diga lo contrario), aspecto 4:3 / 16:9, **MSAA 0/2/4** |
| Ya decidido antes (ADR 005, T8.25, T8.27) | menú de opciones propio (referencia: el port de Animal Crossing a la Vita, captura del 25/10/26); sonido completo con el mezclador en su núcleo + **«sonido reducido»** apagado por defecto; saltar la reverb sin envíos si sale bit a bit; salir con **Select+Start** mantenidos y «Salir del port» arriba del menú |

## Decisiones técnicas (recomendaciones adoptadas; se pueden revisar)

### Simulación: optimizar sin cambiar el estado
Todo en **C portable**, el mismo código en el PC y en la Vita, para que la regresión de 75 lo valide bit a bit. Orden: primero sacar de la
simulación lo que solo va a GX, luego abaratar la emulación de coma flotante con caminos rápidos exactos.

| | Qué | Base (i686) | Ganancia estimada | Bits |
|---|---|---|---|---|
| O1 | **Matrices solo-GX diferidas**: SetupRigid/SharedVtx/Envelope y `pobj_load_nrm_tex` emiten «carga de matriz» con las entradas copiadas; el cálculo (Concat, ScaledAdd, InvXpose) lo hace el lado GX (en el PC en el mismo hilo: FIFO idéntica; en la Vita en el hilo de render, con NEON). Las escrituras de estado (`lbl_8024B158`, HSD_PerfCountEnvelopeBlending, pobj_jobj_setup_matrix) siguen en la simulación | 54 % 1v1, 31 % 4p | −40-50 % 1v1, −25 % 4p | estado igual <!-- RKO (27/11/26 16:08) -->**En la Vita (T9.7, 1v1 con sonido, media):** −13,1 ms |
| O2 | **Lotes exactos** de PSMTX*/HSD_Mtx* de estado: banderas acumuladas (FPSCR IDC/UFC/IOC/OFC; MXCSR) leídas una vez y caída a la vía lenta (<!-- RKO (26/11/26 18:13) -->**hecho en T9.4 con pruebas enteras por operación, no con banderas**: SSE decide el diminuto después de redondear, Intel SDM vol. 1 §4.9.1.5; `docs/f9/o2o3.md`) | ≈ 15-25 % | −10-15 % | iguales (fuzz + 75) <!-- RKO (27/11/26 16:08) -->**En la Vita (T9.7, 1v1 con sonido, media):** −1,1 ms (Concat gana; Inverse/InvXpose/MultVec pierden en el micro) |
| O3 | Una sola `ppcfp_fma_soft` (hoy 34 copias, 99 KB en ARM; <!-- RKO (26/11/26 18:13) -->**hecho en T9.4**: −89 796 B en el banco de la Vita) | caché I | 1-3 % | iguales |
| O4 | fma de doble con transformaciones sin error y **redondeo a impar** (Boldo-Melquiond 2008), prefiltro de rango y caída a la soft | 8 % 1v1, 20 % 4p | −5 % / −12-15 % | iguales (<!-- RKO (27/11/26 08:38) -->**hecho en T9.5**: Algoritmo 1/Teorema 4, prefiltro de exponentes, 0 caídas en partida; PC −2-5 % sobre O5; `docs/f9/o4o5.md`) <!-- RKO (27/11/26 16:08) -->**En la Vita (T9.7, 1v1 con sonido, media):** −1,7 ms |
| O5 | `gfn_host_of`: tabla directa en vez de búsqueda binaria (5312 entradas) | 3 % | −3 % | iguales (<!-- RKO (27/11/26 08:38) -->**hecho en T9.5**: cubos de 64 B, prueba en los 2³² valores; 27 → 4 ns por llamada, frame −3-8 %) |
| O6 | `-O3`, modo ARM | — | −5-7 % | iguales (<!-- RKO (27/11/26 12:07) -->**hecho en T9.6**: `vita` = -O3 Thumb, `vita-o2`, `vita-o3a`; los bits no dependen del -O) <!-- RKO (27/11/26 16:08) -->**En la Vita (T9.7, 1v1 con sonido, media):** -O3 Thumb la mejor (ARM +1,2 %, -O2 +6 %) |
| O7 | MusyX dentro de la simulación (HandleReverb, synth) con O2 | +5,3 ms/frame | −1-2 ms | iguales (<!-- RKO (27/11/26 12:07) -->**hecho en T9.6, solo `HandleReverb`** (85-90 % de MusyX en la CPU): lote exacto, `SCON4_O7`, 0 caídas; en el PC no gana, ARM en T9.7) <!-- RKO (27/11/26 16:08) -->**En la Vita (T9.7, 1v1 con sonido, media):** −0,6 ms |

Acumulado estimado (1v1 de SCON4 con sonido): **≈ 48 → 15-18 ms**, justo; 4 jugadores ≈ 78 → 35-40 ms, no cabe a 60. Prohibido: NEON o
coma flotante rápida en el estado (FTZ siempre, sin doble). Saltar dibujos rompe la columna 6 (`frameCount++` está dentro de `fn_80011884`): solo
como opción fuera del lockstep. Palancas aparte: **4 núcleos** con CapUnlocker (simulación, mezclador, render, y O1/lectura de la ISO).

**Criterio «cabe»** (en el aparato; combate 1v1 de SCON4 con sonido: sg4_vscom, sg4_modo_ver_1v1, sg4_entreno): hilo de la simulación
**p50 ≤ 12 ms y p99 ≤ 14,5 ms**, < 1 % de frames por encima de 16,68 ms; render y mezclador < 80 % de su núcleo; regresión de 75 IGUAL.

### Imagen: backend propio sobre vitaGL
- <!-- RKO (26/11/26 10:31) -->**Decidido en T9.2 (usuario, 26/11/26): backend MIXTO**: vitaGL para iniciar, texturas, FBO/copias del EFB (blit, nunca `glCopyTexSubImage2D`) y la caché GXP; **sceGxm directo en el bucle de dibujo**; **fusión de dibujos y caché de DL obligatorias**, hash de gxdec apagado (`docs/f9/imagen-spike.md`). Lo que sigue era la propuesta de T9.0:
- **Backend `gxvita` sobre vitaGL** que cuelga de `gxdec` (no de aurora), con un camino caliente fino (pocos `glDraw*`, búferes propios) y salida a
  `sceGxmDraw` si el spike (T9.2) lo pide. Alternativas: GXM directo desde el principio (+30-50 h) · vkvita + aurora: **descartada** (técnica y madurez;
  la licencia, GPL-3, no era el problema).
- **Arquitectura:** separar de `gxtrad` lo que no es de aurora (`gxestado`: clases 16:9/HUD, perspectivas del visor, TLUT, ids/versiones, logic op,
  scissor/viewport) para que aurora y la Vita lo compartan; el backend de la Vita produce **paquetes de dibujo** (estado + vértices LE des-indexados,
  lotes por estado, caché de mallas de las DL) en C portable, probados en el PC con un render **GLES2 de Mesa sin ventana** y SSIM frente a aurora.
- **Sombreadores:** un IR del TEV que genera **CG (Vita) y GLSL ES (PC)**; caché GXP en ux0 y precalentado con la lista de claves de los escenarios.
  Referencia legible: el generador WGSL de aurora (`lib/gx/shader.cpp`, MIT); Dolphin, solo descripción.
- **Texturas:** CMPR → DXT1 transcodificado (no descomprimido), C4/C8 → paletas P4/P8 nativas, I4/I8/IA → L8/LA8; ≈ 6 MiB todo sg4_vscom.
- **Hilos:** render en su núcleo con 1 frame de cola (lee la RAM de consola del frame anterior: posibles roturas de 1 frame en vértices dinámicos,
  nunca del determinismo); el hash FNV de gxdec, apagado en la Vita salvo en lockstep.
- **ImGui:** el 1.91.9b del port con `imgui_impl_opengl2` (MIT) sobre vitaGL (el `imgui_impl_vitagl` de vdpm es de ImGui 1.61), o uno propio.

### Memoria (MAIN de 365 MiB con `ATTRIBUTE2=12`; estimación salvo lo medido)
Juego (RAM de consola 24 + pilas 8 + ARAM 16 + código ≈ 6) = **54, medido** · montón de newlib 32-48 · pila del hilo del juego 13 (zona del host de
1 MiB) · hilos del mezclador y del render ≈ 2 · vitaGL en RAM 32-48 · ImGui ≈ 2 · caché de la ISO 4-8 → **≈ 145-180 de 365**. Texturas y
framebuffers en **CDRAM** (110 MiB libres). DMR no hace falta.

### Sonido
Mezclador del host en su núcleo con el trampolín de las llamadas al sistema **por hilo** (TPIDRURO; fila 98). «Sonido reducido» (sin reverb/eco,
remuestreo lineal, −54 %) apagado por defecto; saltar reverb/eco cuando no hay envíos y la cola está a cero, solo si sale bit a bit (≈ −45 % del mezclador).

### Tarjeta
`ux0:data/scon4/tarjeta/A/`, 251 bloques. El volcado pasa a `gos_host_call` con `GOS_HOST_PILA` por plataforma (8 MiB en el PC, 1 MiB en la Vita)
y la zona del host de 256 KiB → 1 MiB con guarda (fila 41); `sceIoSyncByFd` antes de cerrar; la secuencia .bak/tmp de `tarjeta.c` ya es correcta con
`sceIoRename` que no sobrescribe (`recuperar_bak`); el bucle del reinicio en la app (fila 45).

### Paquete
App `scon4` con TITLEID **SCON40000** (SCON40001-3 son las builds del banco; comprobar antes en VitaDB), `-d ATTRIBUTE2=12`, LiveArea con el
icono seigaiha de la Deck en PNG de 8 bits indexado. Datos en `ux0:data/scon4/` (`iso/`, `tarjeta/A/`, `mandos.ini`, `entreno.ini`, `vita.ini`,
`registros/`, caché GXP). **La ISO**, buscada por los 6 bytes del ID (solo SG4JDA) en `ux0:data/scon4/iso/` → `ux0:data/scon4/*.iso` → `uma0:` →
`imc0:`; sin ninguna, una pantalla es/en con las rutas y «START sale».

## Referencias y licencias
vitaGL (Rinnegatamante, LGPL-3) · libshacccg (de la consola del usuario, no se distribuye) · libperf (shoui520, MIT) · CapUnlocker (GrapheneCt, MIT) ·
MiniVitaTV (TheOfficialFloW) · vita-agent-use (solo herramienta; no se enlaza) · aurora (`lib/gx/shader.cpp`, MIT: referencia) · Animal Crossing Vita
(Brendonm17/ACGC-Vita-Port, licencia «Mixed» sin aclarar: **solo ideas**) · vkvita (DrDecki, GPL-3+: descartado) · DMR (sin licencia: no se usa) ·
Boldo y Melquiond, «Emulation of FMA and correctly rounded sums: proved algorithms using rounding to odd» (IEEE TC, 2008). Nada de Dolphin ni de Tilka.

## Verificación

| Pieza | Oráculo | Exactitud |
|---|---|---|
| Cada optimización de la simulación | regresión de 75 × 4 apagada + `--sonido` + `--videos` en el PC; fuzz de cada camino rápido frente a la vía lenta (≥ 10⁹ casos) | IGUAL bit a bit |
| La simulación en la Vita | `scon4-banco` pases L/LS en el aparato con los sg4_* (columnas 1-6; la 7 por el DAZ, aceptada) | IGUAL |
| Cada compilador nuevo | `check.sh` [10] con `SSO_CC` = el gcc de VitaSDK | OK |
| La FIFO tras O1 en el PC | FIFO y capturas de aurora idénticas a antes | byte a byte |
| `gxestado` y los paquetes de dibujo | aurora byte a byte igual; render GLES2 de Mesa sin ventana frente a aurora en los 75 | SSIM personajes ≥ 0,98, escenario ≥ 0,96 |
| La imagen en la Vita | capturas del aparato (vita-agent-use) frente al render GLES2 del PC a la misma resolución | SSIM con los mismos umbrales |
| Rendimiento | criterio «cabe» de arriba, en el aparato | — |
| Tarjeta | guardar en la Vita y cargar en el PC (y al revés); cortes con `gos_tarjeta_fallar_es` | `.gci` idéntico salvo campos enmascarados |
| Vista, escucha y tacto | el usuario, en las sesiones con la Vita que lanza el orquestador | — |

<!-- RKO (28/11/26 10:02) -->**Pasadas del cierre de cada tramo (decisión del usuario, 28/11/26).** Ni `ven` ni `--sonido` miran la imagen o el sonido: comparan el
estado del juego con la referencia. **Siempre:** los 75 en `sin0`, `sin` y `nulo`, diferido, `--videos` (4 escenarios, con sonido y las 4 variantes),
las redes (flujo de T9.8, triángulos, texturas…), ctest, estado_host, DOL, `check.sh` y las builds de la Vita. **`ven` (aurora sobre Vulkan con la GPU
real)** solo si el tramo toca aurora, `gxtrad`, la ventana o la red de flujo da distinta; además una vez por hito (H2, H3…) y tras una actualización del
sistema que toque Mesa/Vulkan. **`--sonido`** solo si el tramo toca sonido, MusyX, AI, el ritmo o el núcleo de la simulación (T9.12b, T9.14…).
**Ante la duda, las dos.** Guion: `CIERRE_VEN=1` y `CIERRE_SONIDO=1` las encienden (apagadas por defecto); el informe de cierre dice cuáles corrieron.

## Plan de tramos (F9)

Un tramo por petición. Los bloques 1 (simulación) y 2 (imagen en el PC) no necesitan la Vita y van seguidos; las sesiones con el aparato se agrupan
cuando se pueda. **Hitos:** H1 la simulación cabe (T9.7) · H2 la imagen en el PC por el camino de la Vita (T9.11) · H3 la imagen en la Vita (T9.13) ·
H4 el juego completo en la Vita (T9.18) · H5 F9 cerrada (T9.21).

| Tramo | Contenido | Horas | Depende | Usuario |
|---|---|---|---|---|
| T9.0 | El plan de F9: esta ADR, con 3 agentes de investigación | 2-3 | — | sí (decisiones) **hecho 25/11/26** |
| T9.1 | **Perfil en el aparato**: banco `vita-o3` con pase P por zonas (lógica, dibujo, solo-GX, tic de MusyX), calibración de los MHz reales (`scePowerGetArmClockFrequency`, bucle calibrado, ciclos de libperf), **libperf** instalado con el usuario, vita-agent-use `performance watch`; pases con la ISO de SCON4 (confirmar su ruta en ux0); prueba de SSO con el gcc de VitaSDK; `build/t825/vita3k.sh` y vita-o3/vita-arm en el aparato (fila 99) | 3 | T9.0 | sí (≈ 1 h) | <!-- RKO (25/11/26 22:53) -->**hecho 25/11/26 con el usuario y su Vita** (pases P/PS por zonas y MHZ en el banco, ganchos por `--wrap`; libperf en caliente sin tocar config.txt: PMU accesible; SSO bien en el aparato; 1v1 con sonido p50 ≈ 50-51 ms, 6 personajes 62,5 (1,2× el 1v1), menús 19,6; solo-GX 33-40 % del frame; IPC 0,9 con 41 % de paradas por dependencias, caché 2-4 %; CPU real 437 MHz; o3t −4,6 %, o2a −1,6 %; lockstep 1-6 IGUAL; `docs/f9/perfil.md`)
| T9.2 | **Spike de la imagen en el aparato**: gxdec + censo con VitaSDK sobre los .dff de combate (ms reales), microbanco de vitaGL (1000-6000 dibujos con cambios de estado, compilar CG y caché GXP, copia del EFB a 960/720) → decide vitaGL o GXM directo en el camino caliente | 6-8 | T9.1 | sí | <!-- RKO (26/11/26 10:31) -->**hecho 26/11/26 con el usuario y su Vita** (pase G: gxdec con caché de DL 5,6 ms en 1v1 y 9,2 con 6 personajes, sin caché 21-36, +47 % con tráfico de memoria en otro núcleo; enviar dibujos: vitaGL 5,0 µs/dibujo + 4,2/lote, sceGxm 3,9 + 2,2; sombreadores 292 ms por par (≈ 37 s la primera vez), caché GXP 0 compilaciones; MSAA activo; copytex bloquea, blit no; las cifras de GPU no valen (geometría sintética). **Decisión del usuario: backend mixto vitaGL + sceGxm, fusión obligatoria**; `docs/f9/imagen-spike.md`)
| T9.3 | O1: matrices solo-GX diferidas (PC primero: FIFO idéntica, 75 + ventana) | 6-8 | T9.1 | no | <!-- RKO (26/11/26 14:47) -->**hecho 26/11/26** (`gxmtx`: órdenes de matriz con entradas copiadas; `SCON4_O1=inmediato` por defecto, FIFO byte a byte igual; `diferido` = pseudo-orden 0xF8 que gxdec expande, 2718 capturas iguales; PC 0,51-0,60× el frame de combate; Vita estimada 1v1 ≈ 46-50 → 27-32 ms, la expansión ≈ 20-26 ms en el lado de GX: NEON o 4.º núcleo; `docs/f9/o1.md`)
| T9.4 | O2 + O3: lotes exactos de las matrices de estado y una sola fma soft (fuzz, autoprueba en el banco) | 5-6 | T9.1 | no | <!-- RKO (26/11/26 18:13) -->**hecho 26/11/26** (6 funciones en lote con pruebas enteras y caída a la vía lenta, `SCON4_O2=rapido` por defecto, 0 caídas en partida; fuzz 10⁹ por función 0 distintos; una sola fma soft extern, **por defecto en Linux**: −18-23 % del frame con O1 inmediato; en x86-64 O2 no gana, en i686 0,82-0,99×; Vita estimada 1v1 ≈ 28 ms antes de lo que O2 quita en ARM; `docs/f9/o2o3.md`)
| T9.5 | O4 + O5: fma de doble exacta y `gfn_host_of` en tabla | 3-4 | T9.4 | no | <!-- RKO (27/11/26 08:38) -->**hecho 27/11/26** (fma de doble rápida exacta con caída a la lenta, `SCON4_O4`; fuzz 10⁹, 7 mutantes; gfn por cubos; ppcdiff con la fma soft; PC base 0,89-0,95×, i686 0,90-1,00×; Vita estimada 1v1 ≈ 24 ms; `docs/f9/o4o5.md`) |
| T9.6 | O7 + O6: MusyX en la simulación; `-O3`/ARM en el preset | 2-3 | T9.4 | no | <!-- RKO (27/11/26 12:07) -->**hecho 27/11/26** (O7: la reverb HI en lote exacto con guarda y caída por muestra, fuzz 10⁷ llamadas; O6: -O3 Thumb por defecto en la Vita y presets de comparación; Vita estimada 1v1 ≈ 23-25 ms; el lote de T9.7 en `build/t96/b/t97/`; `docs/f9/o6o7.md`) |
| T9.7 | **Medida tras optimizar** y lockstep LS en el aparato; **decide los 3-4 jugadores** (ralentizados con aviso u ocultos) con la cifra real — **H1** | 2-3 | T9.3-T9.6 | sí (≈ 1 h) | <!-- RKO (27/11/26 16:08) -->**hecho 27/11/26** (autopruebas 0 distintos en o3t/o2t/o3a, lockstep 1-6 igual; **no cabe**: 1v1 p50 27,5 ms, 3 contra 3 34,3; plan B → T9.12b; 3-4 jugadores tras el plan B; -O3 Thumb principal; `docs/f9/medida-h1.md`)
| T9.8 | `gxestado` fuera de `gxtrad` (aurora byte a byte igual: 75 apagada/encendida, FIFO y capturas idénticas) | 6-8 | — | no | <!-- RKO (27/11/26 20:24) -->**hecho 27/11/26** (gxestado C99 sin aurora, API de una vez y por pasos; red `gxtrad_flujo` 31 502 unidades + gancho `SCON4_GXTRAD_HASH`: flujo de los 75 igual a HEAD en 4:3 y 16:9; gxtrad −2,1 %; `docs/f9/gxestado.md`) |
| T9.9a | <!-- RKO (27/11/26 22:45) -->(T9.9 partido en dos a petición del usuario, 27/11/26; geometría primero) **Geometría**: vértices LE des-indexados, lotes por estado (clave con las ids de textura de `gxestado`), caché de mallas de las DL; los mismos triángulos que gxdec en la red de T9.8 | 7-9 | T9.8, T9.2 | no | <!-- RKO (28/11/26 01:58) -->**hecho 28/11/26** (`gxpaq`: vértices canónicos LE, listas u16 con el giro de GX, lotes por estado con lista blanca W1-W8 y paleta de matrices por valor, caché de mallas de las DL validada por bloques de 512 B; oráculo independiente + red de 45 .dff × 7 pasadas, 0 diferencias; PC 0,64-1,4 ms/frame, Vita estimada ≈ 29 ms en 1v1: **no cabe tal cual**, medir `us_paq`; `docs/f9/geometria.md`) |
| T9.9b | <!-- RKO (27/11/26 22:45) -->**Texturas** GC→Vita (DXT1, L8/LA8, P4/P8 con TLUT, RGBA8…) bit a bit frente al decodificador de referencia, elección de mips por filtro subida a `gxestado`, caché de texturas por id/versión (si cambia la clave de textura, repasar los recuentos de lotes de T9.9a) | 5-7 | T9.9a | no | <!-- RKO (28/11/26 09:08) -->**hecho 28/11/26** (`gxtex`: I/IA → U8 con swizzle, RGBA8, C4/C8 → P4/P8, CMPR → UBC1 transcodificado salvo las de transparencia de 3 colores → RGBA8 (decisión del usuario: sin halo), RGB565/RGB5A3 → RGBA8 exacto (decisión del usuario); mips a gxestado (aurora igual); caché por id/versión LRU 8 MiB; referencia independiente + red de 45 .dff × 6 pasadas, 0 diferencias; caliente ≈ 0,1 ms/frame en el PC (≈ 4-6 ms Vita estimado, el hash de versiones); `docs/f9/texturas.md`) |
| T9.10a | <!-- RKO (28/11/26 09:24) -->(T9.10 partido en tres a petición del usuario, 28/11/26) **Censo y descripción del TEV**: censo de rasgos del TEV en el corpus; descripción intermedia desde `gxestado` (etapas 1-16, ksel/konst, swap, alpha compare, niebla, texgens, canales y luces; indirectas y Z **solo detectadas y contadas**, decisión del usuario); referencia en C del TEV (aritmética entera de GX) y del lado de los vértices; oráculo independiente | 5-6 | T9.9b | no | <!-- RKO (28/11/26 23:15) -->**hecho 28/11/26** (`gxtev`: forma/valores/marcas, píxel en aritmética entera de GX y vértice en f32; censo: 125 materiales, 1-4 etapas, sin COMP/bias/escala, alfa sin clamp intermedio 28 %, niebla EXP 69 %, 0 indirectas/Z/EMBOSS; `GxTevBanco` por BP 0xE0-0xE7; evaluador independiente + red de 75 M píxeles y 56 M vértices, 0 diferencias; fallo latente de konst en la clave de gxpaq arreglado; `docs/f9/tev.md`) |
| T9.10b | <!-- RKO (28/11/26 09:24) -->**Generadores** GLSL ES y CG desde la descripción; luces y texgens en el **sombreador de vértices** con la paleta de gxpaq (decisión del usuario); banco GLES2 sin ventana frente a la referencia en C; el CG solo en texto (se compila en T9.13) | 5-6 | T9.10a | no | <!-- RKO (02/12/26 21:40) -->**hecho 02/12/26** (`gxsomb`: GLSL ES 1.00 y CG desde la forma, TEV entero emulado en floats exactos, vértice con luces y paleta, uniformes fijos, prólogos de producción y de banco con el mismo cuerpo; `GxTevMemo`; banco GLES2 sin ventana en radeonsi y llvmpipe: 162,7 M píxeles bit a bit (niebla ±1 en 5), 45 M vértices dentro del criterio; paleta de la Vita: 64 + medir en T9.13 + dos tamaños, decisión del usuario; `docs/f9/sombreadores.md`) |
| T9.10c | <!-- RKO (28/11/26 09:24) -->**Render GLES2 de frames enteros** (gxpaq + gxtex + sombreadores + blend/Z/cull/scissor/viewport/alfa de destino; `gxestado_logicop_aprox` **reescrita** desde la semántica de GX, decisión del usuario); SSIM frente a aurora en las .dff y los 75 (sin copias del EFB: T9.11); lista de claves para precalentar; coste | 5-6 | T9.10b | no <!-- RKO (03/12/26 01:20) -->**hecho 02-03/12/26** (`gxgl`: traducción pura GX→GLES2 + render en FBO; centro de píxel 7/12 como aurora; logic op reescrita desde GX, una tabla para aurora/PC/Vita con el desempate de B, decisión del usuario; SSIM por zonas de dibujo: personajes 495/495 ≥ 0,98 y escenario 934/934 ≥ 0,96 con el criterio original, decisión del usuario; oráculo de estado 0 en 2,6 M dibujos; 195 programas, ≈ 1,4 ms/frame en el PC; `docs/f9/render.md`) |
| T9.11 | Copias del EFB, 4:3/16:9, 720×408 y 960×544, GXPeekZ, presentación y ritmo; SSIM — **H2** | 6-8 | T9.10c | no <!-- RKO (03/12/26 04:45) -->**hecho 03/12/26 — H2** (copias del EFB con cuadro y sombreador de copia, formatos como GX, bilineal a mano; escala y 16:9 como aurora; presentación y ritmo simulado; GXPeekZ legible en gxgl; SSIM con copias sin quitar dibujos: 934 frames × 6 resoluciones dentro del criterio; oráculo de copias bit a bit a escala 1 y 2; decisiones provisionales de la noche PENDIENTES DE CONFIRMAR y GXPeekZ real PARADO; `docs/f9/copias.md`) |
| T9.12 | Trampolín de las llamadas al sistema por hilo (TPIDRURO; fila 98): requisito del mezclador y del render en sus núcleos | 1,5-2 | — | sí (0,5 h) | <!-- RKO (03/12/26 08:23) -->**hecho 03/12/26 con la Vita** (registro por hilo en el hueco 0xFC del TLS leído con TPIDRURO; `plat_hilo_crear`; parches del trampolín global fuera; en la Vita: autoprueba de 3-4 hilos en los núcleos 0-3 con pilas ajenas TODO OK, L/LS iguales, directo +1,2 ciclos; `docs/f9/trampolin.md`) |
| T9.12b | <!-- RKO (27/11/26 16:08) -->**Plan B de H1** (decisión del usuario en T9.7): el dibujo del juego (HSD → FIFO, ≈ 12 ms p50) del frame N en el 4.º núcleo mientras la lógica calcula el N+1, sobre una copia del estado que lee el dibujo, con +1 frame de cola; **estudiar** el tic de MusyX (≈ 3,4 ms) en el núcleo del mezclador sin romper `--sonido`; banco con libperf; nueva medida en el aparato → criterio «cabe» (<!-- RKO (27/11/26 20:24) -->en la Vita solo 1v1: decidido el 27/11/26) | 12-20 | T9.12 | sí (≈ 1 h)  <!-- RKO (03/12/26 12:31) -->**partido en tres por el usuario (03/12/26)**: 12b-1 estudio y diseño en el PC — **hecho 03/12/26** (el dibujo lee ≈ 220 págs/frame y escribe ≤ 8,5 KB; K3 de B = lockstep y FIFO IGUAL en 12 escenarios; R: hace falta una 2.ª instancia del código contra otra base (D7); estimación V1 p50 14,8 / p99 19,5: no llega al criterio sin abaratar el dibujo; la reverb de MusyX se puede diferir con `--sonido` IGUAL; `docs/f9/dibujo-estudio.md`); <!-- RKO (03/12/26 18:35) -->12b-2 implementación en el PC — **hecho 03/12/26** (D7: la 2.ª instancia enlazada con prefijo `i2_` dibuja byte a byte igual sobre su propia RAM, también en otro hilo; Vita ≈ +56 MiB tal cual / 31-38 recortada, .vpk ≈ 7,5 MB, producción ≈ 20-30 h + V1; D4: la reverb/eco de MusyX en el hilo «scon4-aux», `SCON4_MUSYX_AUX=hilo`, 75 `--sonido` IGUAL, ≈ 1-1,4 ms estimados en la Vita; `docs/f9/doble-instancia-aux.md`); <!-- RKO (03/12/26 20:20) -->12b-3 medida en la Vita — **hecho 03/12/26** (D4: la reverb en su hilo −1,45 ms por frame, LS igual en el aparato, **encendida por defecto en la Vita**; puerta del plan B: (a) D2 +4,2/+4,9 ms frente a 1,5 → **NO pasa**; (b) la 2.ª instancia en otro núcleo 1,03 frente a 1,15, FIFO iguales → pasa; **plan B aparcado**, siguiente T9.13; `docs/f9/puerta-plan-b.md`) |
| T9.13 | **Backend vitaGL en la Vita**: pools, hilo de render en su núcleo (4 núcleos con CapUnlocker), CG con caché GXP y pantalla «preparando»; O1 en el hilo de render con NEON solo-GX; capturas y SSIM frente al PC — **H3** | 15-20 | T9.2, T9.11, T9.12, T9.3 | sí <!-- RKO (04/12/26 11:27) -->**partido en tres por el usuario (04/12/26), con la PSTV de banco: 13a hecho 04/12/26** (gxpaq y gxtex medidos en el aparato —41,7 + 8,9 ms— y abaratados con la salida idéntica a 21,0 + 2,5; no caben en el núcleo del render; `docs/f9/coste-gx-aparato.md`); **13b** gxpaq en su núcleo + decodificador propio + arena estable, backend vitaGL/sceGxm y render en su núcleo; **13c** H3 (SSIM en la Vita, copias del EFB en GXM). <!-- RKO (04/12/26 17:43) -->**13b partido por el usuario (04/12/26): 13b-1 hecho 04/12/26** (gxpaq + gxtex en su núcleo con un frame de cola, barrera c1, arena estable, recorrido propio de la FIFO, gxtex en la misma pasada; con carga p99 vscom 34,9 / ver_1v1 42,5 ms: la puerta de 16,7 no pasa y el usuario cierra; `docs/f9/gxpaq-nucleo.md`); **13b-2** backend vitaGL/sceGxm con el render real. <!-- RKO (04/12/26 23:43) -->**13b-2 partido por el usuario: 2a hecho 04/12/26** (gxgl sobre vitaGL en la PSTV en un hilo: VBO por lote —vitaGL lee los arrays del cliente al cerrar la escena—, lectura con la «y» corregida, atributos sin huecos; vscom SSIM 0,998, GPU 58 ms; puerta de 223 frames: escenario 209/209, personajes 201/209, 14 sin leer por 5 escenas que tiran la app → **no pasa**, cerrado por la regla de las 5 h; pase S 195/195; `docs/f9/vitagl-banco.md`); <!-- RKO (05/12/26 20:59) -->**2a2 hecho 05/12/26 — la puerta PASA** (decisión del usuario: seguir en vitaGL y con el COLOR en la puerta; BC1 con mips → RGBA8, supermuestreo ss=2 contra el subpíxel de 1/16 de GXM, .dff encogida al abrir; 223/223 leídos, personajes mín 0,9861, escenario mín 0,9816, COLOR máx 1,49; `docs/f9/vitagl-banco.md` §8); <!-- RKO (06/12/26 10:04) -->**2b hecho 06/12/26** (decisiones del usuario: vitaGL salvo imposible, medir ss=2 primero, CG al instalar en 2b; render en su núcleo con el frame partido y los contratos (2) y (3) de gxcola —el (1) solo en el banco—; la puerta vuelve a pasar con hilos=3: 223/223, mín 0,9861 / 0,9816, COLOR 1,49, 0 compilaciones; CG al instalar 195 en ≈ 347 s, reanudable; ss=2 = ×3,1-3,3 de GPU; periodo vscom 275 → 191 ms, el cuello es la GPU; `docs/f9/render-nucleo.md`); <!-- RKO (06/12/26 16:30) -->**13c hecho 06/12/26 — H3** (decisiones del usuario: ss=2 como opción, muestra de 20 pequeñas, COLOR con la base del PC, C aparte, ss=3/4 rechazados; copias del EFB/XFB a 1×, presentación 960×544 y 725×544, el ancho impar de vitaGL arreglado, contrato (1) y rc −100; puerta en la PSTV con copias y ss=2: personajes 139/140, escenario 140/140, 960×544 54/54, 725×544 52/54 —raster de personajes diminutos—, 0 compilaciones, tandas sin fuga; copias ≈ 15 ms cada una en GXM; `docs/f9/imagen-vita.md`) |
| T9.14 | Sonido en su núcleo: salida de audio de la Vita, «sonido reducido» y saltar reverb/eco sin envíos si sale bit a bit (filas 71, 96, 97); lockstep `--sonido` | 3-4 | T9.12 | sí (escuchar)  <!-- RKO (06/12/26 19:35) -->**hecho 06/12/26 con el usuario y su PSVita** (salida sceAudioOut en su núcleo con 2 búferes alternos y deriva propia, escuchada: faltas 0; salto de la reverb/eco bit a bit, −35..−40 % del mezclador sin envíos, 21/21 hashes = PC en ARM; «sonido reducido» apagado por defecto; simulación con el mezclador vivo +3,3 % = **no pasa, con causa** (decisión del usuario) → T9.19; chasquidos del arranque de la música de combate de vscom aceptados por ahora; `docs/f9/sonido-vita.md`) |
| T9.15 | Tarjeta: volcado por `gos_host_call`, pila del host por plataforma, `sceIoSyncByFd`, bucle del reinicio, cortes; Vita ↔ PC (filas 41, 44, 45) | 2-2,5 | — | sí (0,5 h)   <!-- RKO (08/12/26 14:56) -->**hecho 08/12/26 con la PSTV** (`docs/f9/tarjeta-vita.md`): pila del host 1 MiB reservada al arrancar; secuencia .bak con `sceIoSyncByFd`; Vita = PC byte a byte en los dos sentidos; 20 cortes (12 cerrando la app, 8 deterministas) sin ninguna rota; partida borrada que resucitaba (R) y EACCES del camino de producción, arreglados. Bucle del reinicio → T9.18 |
| T9.16 | **Menú propio de la Vita** (ImGui 1.91.9b; pestañas como el de Animal Crossing): resolución, aspecto, MSAA, sonido reducido, controles reasignables, entrenamiento, visor de hitboxes y frame data a 960×544; Select+Start mantenidos y «Salir del port» arriba | 8-10 | T9.13 | sí  <!-- RKO (08/12/26 18:03) -->**partido en dos por el usuario (08/12/26): 16a hecho 08/12/26 con la PSTV** (ImGui 1.91.9b sobre vitaGL con backend propio y caché GXP; Select+Start, «Salir del port», pestañas Imagen y Sonido; menú cerrado = coste cero, abierto 0,7 ms de CPU + ≈ 2,5 ms de GPU; 4:3 en caliente sin fuga; el usuario lo probó 81 min con el mando; MSAA oculto hasta medirlo; `docs/f9/menu-vita.md`); <!-- RKO (10/12/26 11:44) -->**16b hecho 10/12/26 con la PSTV, la Vita y el usuario** (visor de entrenamiento en el banco = PC byte a byte por oráculo; en la Vita, por decisión del usuario, cajas + solo la ventaja en grande, sin panel ni historial; pestañas Visor, Colores y Mandos; mandos reasignables en `mandos.ini` con Ext2 siempre, Z = táctil trasero en la de mano y R2 en la PSTV; apagado = coste cero; el usuario lo probó en la tele y el táctil en su Vita; `docs/f9/visor-vita.md`) |
| T9.17 | Empaquetado: app `scon4` SCON40000, `ATTRIBUTE2=12`, LiveArea, búsqueda de la ISO por ID y aviso es/en, `ux0:data/scon4/` | 2,5-3 | T9.13 | sí (0,5 h)  <!-- RKO (10/12/26 14:31) -->**hecho 10/12/26 con la PSTV, la Vita y el usuario** (app propia con memoria ampliada: 290 MiB libres; la ISO del usuario encontrada por ID y sha1 del DOL; avisos es/en; LiveArea de diseño propio; uma0 se lee en la Vita; `docs/f9/app-vita.md`) |
| T9.18 | **El juego entero en la Vita**: los tres hilos, lockstep de los sg4_* en el aparato, pendientes (UNIMPL con nombres, `%zu`, `gf32 v[4]` de `model2.c`) — **H4** | 4-6 | T9.13-T9.17 | sí (≈ 2 h) |
| T9.18a | <!-- RKO (10/12/26 18:37) -->**partido por el usuario (10/12/26)**: el juego arranca desde la app y se juega (hilos, imagen, sonido, tarjeta, menú, mando) + **el fallo de Kankurou** | 4 (→ 5,3) | T9.17 | sí  **hecho 10/12/26 con la PSTV, la Vita y el usuario** (≈ 8 frames/s en combate, a cámara lenta; Kankurou arreglado: el `else` de `fn_80017B20`; referencias del lockstep regrabadas en `build/ref_t918a`; `docs/f9/juego-vita.md`) |
| T9.18b | <!-- RKO (10/12/26 18:37) -->Menú completo y visor sobre la imagen en vivo, lockstep de los sg4_* en el aparato, pendientes (UNIMPL con nombres, `%zu`, `gf32 v[4]`), A1-A4 de R, los iconos del usuario en la LiveArea — **H4** | 3-4 | T9.18a | sí  <!-- RKO (11/12/26 08:52) -->**hecho 11/12/26 con la PSTV, la Vita y el usuario — H4** (visor, Colores y Mandos sobre el juego en vivo; sticks; lockstep del banco en la PSTV y de la app con los tres hilos IGUAL en 1-6; 3mc_score ya no se cae; UNIMPL con nombre; regla `%zu`; `gf32 v[4]`; 2 referencias regrabadas con permiso; `docs/f9/juego-vita-2.md`) |
| T9.19 | Rendimiento de la imagen en el aparato: p99, MSAA, confirmar que 480×272 sobra, 4 jugadores; aplica la decisión de T9.7 (<!-- RKO (27/11/26 20:24) -->**filtro del host: en la Vita solo 1v1**, decidido el 27/11/26) | 6-10 | T9.18, T9.7 | sí <!-- RKO (11/12/26 16:25) -->**hecho 11/12/26 con la PSTV, la Vita y el usuario, cerrado con lo que había tras dos cortes de los agentes** (8 → ≈ 18 frame/s a 480 en combate; 960 ≈ 9, GPU; **480×272 de serie** con la fila del menú; solo 16:9; filtro 1v1 de serie; estirado WSOLA de serie; tarjeta diferida; VBO por frame descartado; lockstep de la app y del banco en la PSTV). `docs/f9/velocidad-vita.md`. |
| T9.19b | <!-- RKO (11/12/26 16:50) -->**La velocidad, 2.ª parte, y la VIABILIDAD de la Vita** (petición del usuario 11/12/26: «el juego local puede esperar hasta que optimicemos»; hoy hay que decidir si el port a la Vita es viable o se salta a Windows, F10). Primero el techo medido de cada etapa (hilo del juego, trabajador, render, GPU) frente a 16,7 ms y una puerta con umbral fijado ANTES de medir; si pasa, optimizar hacia 60 | 3-4 (estudio) + lo que diga la puerta | T9.19 | sí <!-- RKO (11/12/26 17:58) -->**hecho 11/12/26 — la puerta NO PASA** (P1a: el combate no se separa con la escena 1 de cada 2, pero el hash estricto sí, por el estado del dibujo; P1b: cota ≥ 20,4 ms por tic frente a 16, la simulación sola 14,4 p50). **F9 aparcada** (decisión del usuario: «en el futuro intentaremos un recompilado más agresivo»); siguiente F10. `docs/f9/cierre.md` |
| T9.20 | 2 jugadores locales con MiniVitaTV y los DS3/DS4 del usuario (mandos 2-4 en `mandos.ini`) <!-- RKO (11/12/26 16:50) -->(**espera a T9.19b**, usuario 11/12/26) | 2-3 | T9.19b | sí (con los mandos) | **suspendido: F9 aparcada (T9.19b)** |
| T9.20b | <!-- RKO (06/12/26 16:30) -->**2 arcade sticks por el USB único de la PSTV** (petición del usuario 06/12/26, uso competitivo): hub USB, reconocimiento XInput/HID (Qanba Obsidian = Xbox 360 045e:028e), sin conflictos entre los dos, latencia frente a DS4 | 2-3 | T9.20 | sí (con los sticks) | **suspendido: F9 aparcada (T9.19b)** |
| T9.21 | **Cierre de F9**: el usuario juega en la Vita; balance (`docs/f9/cierre.md`), triaje de pendientes — **H5** | 3-4 | todo | sí | **suspendido: F9 aparcada (T9.19b)** |

**Total ≈ 111-150 h** (la ADR 005 estimaba 60-150): la imagen (≈ 70-94 h) es lo más grande; la optimización, lo más incierto.

**Fuera de F9:** T9.B, una SCON4 estable nueva (cuando salga; tramo aparte). Windows (F10) y rollback (F11), solo SCON4 (ADR 005).

## Riesgos principales
- **La CPU del render en el A9** (8-14 ms estimados, sin medir): T9.2 lo mide primero; si no cabe, GXM directo o menos dibujos (fusión obligatoria con 4 jugadores).
- **La optimización no llega a 3×** en el aparato (las cifras son del i686; el A9 puede repartir distinto: por eso T9.1 va primero). Plan B: +1 frame de cola, 720×408, y el criterio «cabe» se revisa con el usuario.
- O1 debe dejar en la simulación todas sus escrituras de estado: cualquier fallo sale en la regresión de 75.
- El coste por dibujo de vitaGL, sin cifra publicada (el port de Animal Crossing tuvo que fusionar dibujos y bifurcar vitaGL).
- Una SCON4 nueva a mitad de F9 (los jugadores en red se moverían a ella): T9.B.
- MiniVitaTV está en beta; libperf necesita un plugin de kernel (se quita al acabar si el usuario quiere).
- El ancho de banda compartido entre la simulación y el render (+13 % medido en T8.25 con carga de bus).

## Pendientes heredados (de `docs/f8/cierre.md` y las ADR 006/007)

| Fila / origen | Qué | Tramo |
|---|---|---|
| 41, 44, ADR 006 | E/S del volcado en la pila de la corrutina; tarjeta de la Vita sin probar; `gos_host_call` 8 MiB frente a 256 KiB | T9.15 (y T9.13 para la pila del host) |
| 45 | Banco sin el bucle del reinicio (bit 0x40 de la SRAM: aceptado) | T9.15 / T9.18 |
| 71, 96, 97 | Reverb siempre; saltarla sin envíos; sonido completo + reducido. **Vídeos NEON + GOP: ya no** (SCON4 no tiene vídeos) | T9.14 |
| 98 | Trampolín global de un solo hilo | T9.12 |
| 99 | `build/t825/vita3k.sh` roto; vita-o3/vita-arm sin probar en el aparato (<!-- RKO (27/11/26 12:07) -->desde T9.6: `vita` = -O3 Thumb, `vita-o2`, `vita-o3a`; se prueban en T9.7) | T9.1 |
| ADR 006 | `gf32 v[4]` sin iniciar en `model2.c` (sg4_modo_4p_coop en base, columna 7) | T9.18 |
| ADR 006 | UNIMPL sin nombres en la Vita (sin `dladdr`); `%zu` que quedan | T9.18 |
| ADR 006 | La fma soft por defecto en Linux | T9.4 (encaja con O2/O3) <!-- RKO (26/11/26 18:13) -->**hecho** |
| ADR 007 | Prueba de SSO con el gcc de VitaSDK | T9.1 |

<!-- RKO (25/11/26 22:53) — T9.1 -->
### Pendientes abiertos tras T9.1 (25/11/26)
- **El orden O1 → O2/O3 → O4/O5 → O7/O6 se mantiene** (`docs/f9/perfil.md` §4-§5): lo solo-GX es el 33-40 % del frame en el A9 y la CPU para por
  dependencias (41 %), no por memoria (2-4 %). 6 personajes = 1,2× el 1v1 (no 1,5×): mejor punto de partida para la decisión de T9.7.
- El banco con libperf es «unsafe» y deja el módulo de kernel cargado si muere sin descargarlo (un reinicio lo quita; la segunda carga falla limpia y
  la PMU sigue accesible). La app final (T9.17) no lleva libperf: sigue «safe».
- `--wrap` no puede envolver funciones que pasan por GFN/GFNU (la RAM de consola guardaría una dirección sintética): la regla está en banco_zonas.c.
- La sesión: **subidas grandes por FTP de VitaShell** (vita-agent-use tardó > 1 h con la ISO por la verificación); vita-agent-use para instalar, lanzar
  y bajar resultados. El kit dejó copias duplicadas en `ux0:data/scon4/esc/esc/` y `ref/ref/` (1,2 MB, borrables por el usuario).
- Menores (R): el pase MHZ sin «f=» escribe «pedido 0 MHz»; los nombres de los eventos 0x73/0x74 de la PMU deberían ser «instrucciones FP/NEON».
- <!-- RKO (26/11/26 00:33) -->**Riesgo nuevo (orquestador, con las cifras del aparato):** el «≈ 48 → 15-18 ms» de O1-O7 era optimista. Con lo medido (1v1 con sonido,
  media 46 ms: lógica 11,7 · dibujo 12,9 · solo-GX 15,3 · MusyX 4,2 · resto 1,5), O1 deja ≈ 31 ms en el hilo de la simulación y O2-O7 con sus
  porcentajes, **≈ 20-22 ms**: no llega a 16,68. Lo que queda es el dibujo del juego (HSD generando la FIFO, ≈ 13 ms), que es estado (`frameCount++`
  dentro de fn_80011884). **Plan B** (tramo nuevo si T9.7 lo confirma): generar la FIFO del frame N en otro núcleo (el 4.º, CapUnlocker) mientras la
  lógica calcula el N+1, sobre una copia del estado que lee el dibujo; o recortar el dibujo por debajo de HSD sin cambiar la FIFO. Se decide en T9.7.

<!-- RKO (26/11/26 10:31) — T9.2 -->
### Pendientes abiertos tras T9.2 (26/11/26)
- **La GPU real, sin medir**: el microbanco usó triángulos sintéticos enormes (GPU 150-500 ms por frame, no representativa). Se mide con la escena de
  SCON4 en T9.13 (y MSAA en T9.19).
- **Primera vez ≈ 40 s** de pantalla «preparando» (125 pipelines × 292 ms + 3,5 s de vglInit): valorar precompilar los GXP en el PC con el libshacccg
  del usuario (Vita3K ya lo hizo en T9.2) y subirlos con el juego, o compilar en segundo plano lo menos usado.
- **El bus compartido**: gxdec +47 % con tráfico de memoria en otro núcleo; T9.13/T9.7 lo miden con la simulación de verdad al lado.
- **La caché de DL hay que validarla** (por contenido o por versión de memoria) aunque en 1100 frames no cambió ninguna; el camino sceGxm deja
  desfasada la caché de estado de vitaGL: reiniciarla o no mezclar dentro de un frame.
- `%zu` volvió a tumbar la Vita (banco_gx.c, arreglado): una regla de `check.sh` que lo prohíba en `port/src/vita/` sería barata.
- El banco reserva 128 MiB de montón (64 antes) para los `.dff` grandes: ≈ 56 MiB libres mientras corre.

<!-- RKO (26/11/26 14:47) — T9.3 -->
### Pendientes abiertos tras T9.3 (26/11/26)
- **O1 mueve la cuenta, no la quita**: en el PC el hilo de la simulación queda en 0,51-0,60× (diferido), pero expandir exacto en el A9 serían
  ≈ 20-26 ms, más que el núcleo del render (≈ 14 ms con gxdec 5,6). T9.13 necesita NEON en el ejecutor y/o el 4.º núcleo para O1; T9.7 lo mide.
- La simulación estimada tras O1 (Vita, con sonido): 1v1 ≈ 27-32 ms, 6 personajes ≈ 41: el riesgo de ≈ 20-22 ms tras O2-O7 sigue en pie.
- `inmediato` cuesta +2,1 % de instrucciones en el PC (copias; el parche de R quitó el 27 %). La FIFO cruda de `diferido` ocupa ≈ 2×.
- `gxfifo_expandir` no es multihilo (búfer estático); referencias débiles en gxfifo.o, a revisar en Windows (F10).
- Sin decidir: que `inmediato` no ejecute con la FIFO en «descartar» (R: seguro con condiciones); se decide con F11 (resimulación del rollback).

### Pendientes abiertos tras T9.4 (26/11/26) <!-- RKO (26/11/26 18:13) -->
- **O2 no se ha medido en el A9**: en el PC no gana en x86-64 (la vía lenta ya es SSE) y sí en i686; su ganancia es quitar el vmrs por operación en
  ARM. T9.7 corre la autoprueba (`o2=N`) y los pases P con `o2=0|1` en la Vita (`build/t94/b/datos/escenarios_o2*.txt`).
- Vita estimada tras O1-O3 (diferido, con sonido): 1v1 ≈ 27-28 ms, 4p ≈ 33 ms, menos lo que O2 quite en ARM (estimación gruesa 1-5 ms). **El riesgo
  de ≈ 20-22 ms sigue en pie.**
- T9.5: ppcdiff compila la TU sin `-DPPCFP_FMA_SOFT` (prueba la fma de glibc, no la de por defecto); O4 puede reutilizar las `l_*` de `ppcfp_lote.c`. <!-- RKO (27/11/26 08:38) -->**Hecho en T9.5.**

### Pendientes abiertos tras T9.5 (27/11/26) <!-- RKO (27/11/26 08:38) -->
- Vita estimada tras O1-O5 (diferido, con sonido; factores de T9.1): sg4_vscom ≈ 27,3 ms, 1v1 ≈ 23,7, entreno ≈ 21,1, 4p ≈ 31,9, sin contar lo que O2/O4
  quiten de más en ARM. **El riesgo de ≈ 20-22 ms sigue en pie**; T9.6 (MusyX, -O3) y la medida real en T9.7.
- T9.7: la autoprueba `o4=N` y los pases con `o4=0|1` en la Vita (`build/t95/b/datos/escenarios_o4.txt`), y el coste de los contadores u32.
- T9.13: la tabla de cubos de O5 se publica sin barreras; si otro hilo llama a `gfn_host_of`, publicarla de forma atómica.
- **La referencia de T5.80** (`build/t580/rev/esc/*/real.{frames,log}`) se borró por error en la limpieza del 26/11 y se regeneró desde 2ba6f63 (que el
  cierre de T9.4 dio igual byte a byte minutos antes): `build/t580/rev/LEEME_regenerada.md`.

### Pendientes abiertos tras T9.19 (11/12/26) <!-- RKO (11/12/26 16:25) -->
- **Velocidad**: ≈ 18 frame/s a 480×272 en combate (PSTV; Vita de mano 17,5-19); a 480 el render (≈ 50 ms) y el trabajador de gxcola (31-33) van a la par; a 960 manda la GPU (cambios de escena del EFB). El juego solo ≈ 50 ms en la app frente a 27,5 en el banco (O1 inmediato 15-16 ms + bus). Sigue en un tramo de velocidad propio cuando el usuario lo pida.
- **Vita de mano (T9.20)**: «el sonido crispa» y «momentos de tirones» (faltas 18 en 248 s, retraso real medio 392 ms, máx 1917; encargos de E/S máx 92,2 ms).
- `app_sonido_tempo_min.txt` solo se lee al arrancar; modo Historia con combates 3MC que el filtro 1v1 no para; visor encendido por defecto (de T9.18b).
- La fila del menú «Resolución» sigue (VO_RES_FIJA = 0); MSAA 4× sale gratis a 480 pero no tiene opción; `somb_rapido` (−13 ms de GPU a 960, ≤ 3/255) apagado.
- Paquetes de prueba en la PSTV (`t919_*.vpk`, `*.hecho`) y en la Vita (`t919_final.vpk`): borrar con permiso del usuario.

### Pendientes abiertos tras T9.18b (11/12/26) <!-- RKO (11/12/26 08:52) -->
- **H4 cumplido**: el juego entero en la app de la Vita, con lockstep en el aparato (banco y app) igual a las referencias del PC.
- **Velocidad (T9.19)**: ≈ 8 frames/s en combate en la PSTV; el visor encendido añade ≈ 24 ms por imagen de espera al render (`pruebas/app_visor_sin_espera.txt` para medir sin ella).
- Para el usuario: ¿visor encendido por defecto en la app?; ¿con espera o sin ella? (tras T9.19).
- `sg4_modo_3mc_score`: el opcode 0xCC (Tayuya, SCON4) cuelga la consola real; el port termina el hilo SEQ y sigue (aviso SEQ-FUERA). Decisión de diseño, no fidelidad.
- Paquetes de prueba en la PSTV (`ux0:data/scon4/pruebas/*.vpk`): borrar con permiso del usuario.

### Pendientes abiertos tras T9.18a (10/12/26) <!-- RKO (10/12/26 18:37) -->
- **Velocidad (T9.19)**: ≈ 8 frames/s en combate en la PSTV (960×544), ≈ 12 en la Vita de mano a 480. La GPU apenas escala con el reloj (222 MHz: −8 %); el hilo del juego (≈ 56 ms) y el trabajador de gxcola (57-64 ms) salen al doble que en el banco (¿L2/bus?: la prueba `app_sin_dibujo.txt` sin hacer). Sonido entrecortado por la lentitud (decisión del usuario: así hasta T9.19).
- Decisiones del usuario: GPU 222 / XBAR 166 pedidos por la app; EFB 960×544 en la PSTV hasta T9.19; 480 por defecto en la Vita de mano; sus iconos en el repo (verlos al empezar T9.18b).
- R (menores → T9.18b): A1 la salida normal reescribe `app.txt` mientras el proceso muere; A2 el registro se llena a los ≈ 13-14 min; A3 FPSCR del render implícito; A4 `realloc` fallido sin contar.
- **`sg4_modo_3mc_score` se cae (rc 139, frame 2904) desde T5.80**, también en HEAD (datos 0xCC de Tayuya en SCON4, handler nulo en SEQ_Exec): es un modo jugable y en la Vita mataría la app → **T9.18b** (R). El fflush por fila de SCON4_PAD_LOG (C) solo hace que su registro corte siempre igual.
- El árbol del cierre no es la e7 probada byte a byte: solo por ese fflush (`pad.c`, no corre en la Vita: la app quita SCON4_PAD_LOG) y los iconos del usuario; aceptado por el orq (R 19:15).
- **Kankurou: hecho** (el `else` que faltaba en `fn_80017B20`; 48 de 75 referencias regrabadas, explicadas una a una por el bit 0x40). Al cerrar: la build de Linux instalada y la de la Steam Deck con el arreglo (petición del usuario).

### Pendientes abiertos tras T9.17 (10/12/26) <!-- RKO (10/12/26 14:31) -->
- **vitaGL se queda 200 MiB de RAM y todo el CDRAM** al iniciarse: tras él quedan 84 MiB. T9.18 tiene que fijar el pool (y medir el arranque: hoy ≈ 5,5 s, 4,7 de `vglInitExtended`).
- La ISO del usuario se queda en `ux0:data/scon4/SG4JDA.iso` (decisión del usuario); la app la busca también en `iso/`, uma0 e imc0.
- El fallo de Kankurou B>B>B>B (25/11): en la primera prueba jugable en PSTV y Vita, **T9.18 o T9.19** (decisión del usuario 10/12/26).

### Pendientes abiertos tras T9.16b (10/12/26) <!-- RKO (10/12/26 11:44) -->
- **Visor sobre la imagen en vivo** (hoy el banco pinta sobre negro o una .dff): en T9.18, con la cámara sacada del estado de GX de gxgl.
- **Signo del NaN** en 0x802B2D14 (x86 `ffc00000`, ARM `7fc00000`, FPSCR DN=1): 431 filas del montón distintas desde el frame 2562 en `sg4_vscom`; anterior al tramo; sin tramo.
- Suelo y farola negros en las fotos de la .dff en la Vita (gxgl/.dff, ya en T9.16a).
- Mandos: `vm_cargar`/`vm_vivo_registrar` en scon4-core de la Vita (T9.18); dos sticks → un perfil por mando (T9.20b). MSAA, medirlo en T9.19.

### Pendientes abiertos tras T9.16a (08/12/26) <!-- RKO (08/12/26 18:03) -->
- **Volcado de la tarjeta**: decidido por el usuario = como la GameCube (por operación del CARD). **Tirón al guardar** (hilo de E/S) → T9.19 (usuario).
- MSAA oculto en el menú hasta medirlo en la PSTV (msaa=4x + cambio de tamaño + ss=2; R3); ss por defecto (×1) en T9.19.
- Integrar el menú (`mv_*`, `vo_imagen_aplicar` con gxcola quieta) en el port de verdad (T9.18); tirón de `mxa_apagar` sin medir.
- Montón de newlib del banco 46 → 66-71 MB por línea (también sin menú; el .dff en bucle): sin investigar.
- `mx_aux` reiniciado al reencender (pendiente de T9.14): **hecho** (`mxa_apagar`).

### Pendientes abiertos tras T9.15 (08/12/26) <!-- RKO (08/12/26 14:56) -->
- **Volcar por operación del CARD** (fiel a la GameCube: cortar en la 1.ª creación de la partida = aviso de partida dañada del juego) o al acabar la del juego: **decisión del usuario**.
- **Tirón al guardar**: el volcado (25-40 ms) va síncrono en el hilo del juego; hilo de E/S aparte: decisión del usuario (T9.16+).
- Pila del host sin medir con el mando en vivo; atajo de `au_cerrar` (T9.14) por quitar; la pila de hilo de reserva de 9 MiB ya no cabe con la zona del host nueva.
- Filas 41 y 44 cerradas en la Vita (en el PC el volcado sigue sin `gos_host_call`: deuda, el PC no cambia); fila 45 (bucle del reinicio) → T9.18.
- El «banco o3t» (SCON40001) de la PSTV quedó sustituido por el de la tarjeta (TitleID mal puesto en una build de B).

### Pendientes abiertos tras T9.14 (06/12/26) <!-- RKO (06/12/26 19:35) -->
- **+3,3 % de la simulación con el mezclador vivo** (TA, combate 26,49 → 27,37 ms p50; contención de bus/caché; a 60 fps el mezclador trabajará ≈ 1,5×): «no pasa, con causa» (usuario) → T9.19, con «sonido reducido» por defecto en la Vita como opción.
- Chasquidos al empezar la música de combate de vscom en la Vita (kak_nej limpio; el volcado de lo que va a sceAudioOut suena limpio en el PC; el volumen no los quita): aceptados por ahora; hipótesis sin probar: E/S de la tarjeta.
- **Pila del host**: la primera `gos_host_call` tardía con poca memoria aborta (pasó en `au_cerrar`, arreglado solo ahí) → reservarla al arrancar (T9.15/T9.18). **Hecho en T9.15** (1 MiB al arrancar).
- Reiniciar `mx_aux` al volver a encender los auxiliares (menú, T9.16); la ISO de la música en el hilo de audio del juego: medir sus parones en el juego.
- El salto apenas salta en combate con reverb (la cola tarda decenas de segundos en llegar a +0 exacto; el eco se queda en −1): para CPU, «sonido reducido».

### Pendientes abiertos tras T9.13c (06/12/26) <!-- RKO (06/12/26 16:30) -->
- **H3 conseguido** (con las decisiones del usuario). **Rendimiento (T9.19, lo primero)**: 186 ms/frame con ss=2 sin copias, ≈ 15 ms por copia (cada una parte la escena de GXM); **comprobar los relojes**: el banco solo pide CPU 444 (GPU/bus/Xbar a 222/222/166 solo en el spike de T9.2): si la GPU va a 111 MHz, explica parte del cuello (decisión del usuario: en T9.19).
- La C (píxeles que leen una copia) va aparte y sin umbral: pasa un mutante de ½ px (R); la C baja del suelo es la realimentación de la diferencia GXM/Mesa del TEV.
- F2 (dos frames seguidos sin montón: 5 escenas no vuelven a la pasada limpia); el juego aún no llama a `gxcola_reserva` (gancho del mando, T9.16+); alto impar y `gxgl_peekz` en vitaGL sin probar; la autoprueba de orientación del banco no vale con ss=2.
- 27 escenas pequeñas y las líneas de ss=1 de la puerta sin correr (tanda corta en la PSTV); la preparación de copias del pase S (`banco_somb.c`) sin correr en el aparato (T9.17).
- **Peticiones del usuario (06/12/26)**: tramo **T9.20b** antes del cierre de F9 = **2 arcade sticks a la vez por el USB único de la PSTV** (hub, reconocimiento XInput/HID, conflictos, latencia; uso competitivo). **F10 (Windows)** lo hará otra sesión de Claude Code en un PC con Windows 10, repo «Scon4-port» del usuario: habrá que pasarle este repo y comunicarse (Remote Control si el administrador de la cuenta lo permite; si no, ficheros .md compartidos). Reparto de aparatos de lo que queda de F9: banco en la PSTV; la Vita para revisar el menú (T9.16), instalar (T9.17), validar (T9.18-T9.19), MiniVitaTV (T9.20) y el cierre (T9.21).

### Pendientes abiertos tras T9.13b-2b (06/12/26) <!-- RKO (06/12/26 10:04) -->
- **Decisión del usuario: ¿se queda ss=2?** (×3,1-3,3 de GPU, +7,7 MiB de VRAM; recomendado como opción y decidir con T9.19).
- **La GPU es el cuello**: 57-79 ms por frame a 1× y 178-258 a 2× (vitaGL, 640×528); con el render en su núcleo el periodo es ≈ 191-203 ms. T9.19.
- Contrato (1) de gxcola (barrera de reserva en los frames sin dibujo) **solo cubierto en el banco**; en el juego, pendiente (13c/T9.18).
- `ss`/`bc1` en el XFB, la presentación y las copias del EFB (latentes de R de 2a2) → 13c. Suma del binario GXP en la caché → T9.17.
- La preparación cubre el corpus de 195; fuera de él se compila en el frame. Opciones de vitashark en la clave como literal.
- El planificador de la Vita no reparte turnos entre hilos de igual prioridad: todo hilo que gire sin bloquearse, en su núcleo o con prioridad baja.

### Pendientes abiertos tras T9.13b-2a2 (05/12/26) <!-- RKO (05/12/26 20:59) -->
- **La puerta pasa sobre vitaGL** con `ss=2` y `bc1=2` (solo en el banco: pase R sin copias). Llevar `ss` y `bc1` al camino del juego (XFB,
  presentación, copias del EFB) en 2b, con los tres latentes de R: el blit NEAREST de K× a 1× coge la fila 0 y u_proy apunta a la 1 (½ píxel en «y»);
  las copias del EFB a K× suben también el LOD (+log2 K) y guardan K² muestras; ss=3/4 sin control de memoria.
- **Coste de ss=2 sin medir**: ×4 el relleno de la GPU (58 ms/frame a 1×) y ≈ 11 MB más de VRAM. Decidir en 2b (sceGxm) si se queda.
- Puntos blancos en el cielo de sg4_modo_1p_tiempo (no tumban la puerta; no son la conversión BC1: salen también con bc1=4).
- **Decisión del usuario (05/12/26): compilar los CG al instalar** (≈ 1,8 s por programa, 195 en el corpus) → T9.17 / 2b.
- El montón de newlib es fijo: `gxgl_frame` corta el frame con `GXPAQ_ERR_MEMORIA` (rc −100) sin más aviso; el banco ya lo traza, el juego debe
  tratarlo. Fugas menores de banco_gl (descriptores de la traza en salidas de error, texprueba).

### Pendientes abiertos tras T9.13b-2a (04/12/26) <!-- RKO (04/12/26 23:43) -->
- **Puerta de SSIM no pasa** (`docs/f9/vitagl-banco.md`): 8 frames de personajes < 0,98 (mín 0,958; contornos de personajes pequeños, juntas
  de triángulos, franja del horizonte; frente al PC igual). Pruebas de R sin hacer: autoprueba subpíxel (bordes en k+0,5±δ), empate de Z y formato
  de Z de vitaGL, z de la niebla por varying (× 2^23).
- **5 escenas tiran la app en el 1.er frame** (t717_b ×2, sg4_modo_1p_tiempo, sg4_modo_3mc_tiempo, sg4_modo_historia_capitulo,
  sg4_modo_reglas_opciones): sin causa (no eran los lotes vacíos).
- `ids=1` agota los pools de vitaGL (cuelga la consola); `swap=0` también (rechazado). Copias del EFB/XFB nunca probadas en el aparato.
- vitaGL: **siempre VBO**; GPU 58 ms/frame a 640×528 sin MSAA (a bajar en 2b); CG en frío ≈ 1,8 s por programa (precalentar / «preparando»).
- Decisiones del usuario: ¿el COLOR en la puerta?; ¿seguir la puerta en 2a o repetirla en 2b con sceGxm?
- `gxgl_leer` en la Vita escribe w × 528 filas (contrato de gxgl.h: w × h); el programa con hueco y vs/fs no se borran en la Vita; la clave de la
  caché GXP lleva las opciones del compilador como texto fijo; B no mete la versión de vitaGL en su clave.

### Pendientes abiertos tras T9.13b-1 (04/12/26) <!-- RKO (04/12/26 17:43) -->
- gxpaq + gxtex en su núcleo (PSTV, con carga, p50 / p99): vscom 32,1 / 34,9 ms, ver_1v1 30,5 / 42,5; sin carga 17,5 / 19,5 y 14,8 / 21,8. **La
  puerta (p99 ≤ 16,7 con carga) no pasa**; el usuario cierra 13b-1 y la reevalúa en 13b-2 con el tráfico real del juego. A: en un núcleo cabe
  ≈ 26-29 / 31-36; para 16,7 hacen falta dos de: 2.º núcleo para validar, validación no exacta, menos carga, GPU (R: la cuenta del 2.º núcleo, optimista).
- **Contratos para 13b-2 (`gxcola.h`)**: barrera de reserva en los frames sin dibujo; «liberado por el render» antes de meter el N+1 (o arenas
  dobles, que rompen el «ya está»); FIFO con doble búfer, O1 diferido NO en otro hilo, vídeos HVQM4 en serie.
- Sin hacer (decisión del usuario: esperar): validación de las texturas en otro núcleo (≈ −4 ms). M1 es empírico: el modo «comprobar» en el PC/lockstep.
- R: la red no ejercita las guardas de la arena (falta una prueba sintética); el barrido se alimenta solo tras un cambio de escena (solo coste);
  fallo viejo de 13a solo sin memoria (`dl_plan` a medias). Riesgos de 13b-2: arrays BE, índices por atributo, límites del CG.

### Pendientes abiertos tras T9.13a (04/12/26) <!-- RKO (04/12/26 11:27) -->
- **Banco principal: la PSTV** (<IP de la LAN> por Ethernet; calibrada: +0,4-0,5 ms por frame frente a la Vita, todo lo demás igual).
- gxpaq + gxtex en el aparato (sin hash de gxdec, p50): vscom 21,0 + 2,5 = 23,5 ms, ver_1v1 17,5 + 3,0 = 20,5; ×1,45-2 con el bus cargado
  (CORRECCIÓN T9.13b-1: faltaba la pasada de gxestado_frame que alimenta a gxtex, fuera de us_tex: ≈ 35 ms con carga en vscom; el total real
  de 13a era ≈ 47 ms sin carga en vscom; desaparece en 13b-1, `docs/f9/gxpaq-nucleo.md`)
  (`docs/f9/coste-gx-aparato.md`). **No caben en el núcleo del render (≈ 14 ms).**
- **Decisiones del usuario (04/12/26):** gxtex valida con la suma NEON en la Vita (clase hash) y exacto en el dibujo fuera de ella; gxpaq valida
  EXACTO (copia + sello) con tope y liberación de las copias; **13b = gxpaq en su propio núcleo con un frame de cola + decodificador propio
  (gxdec + visitante fundidos) + posiciones estables en la arena (p99), medido siempre con carga**; el render y el envío, en otro núcleo.
- Riesgos de R para 13b: las mallas en la GPU no quitan el coste por tramo y dibujo; los arrays de GX son big-endian e indexados por atributo
  (sceGxm no tiene formatos BE ni índices por atributo: dar la vuelta/desindexar en la CPU); el «ya está» exige que solo gxpaq escriba sus arenas;
  el lote de gxtex exige la RAM en la misma dirección cada frame (M1). Opción sin usar: validar las DL de gxpaq con la suma (≈ −1,5-2 ms).
- Sin medir: gxpaq final con carga (×1,45 estimado de b4). La build `vita` con `--target all` falla en `test_gos_host.c` (timespec_get): de antes.

### Pendientes abiertos tras T9.12b-3 (03/12/26) <!-- RKO (03/12/26 20:20) -->
- **Plan B aparcado** (puerta (a) no pasa: la instrumentación de stores cuesta +4,2/+4,9 ms por frame en la Vita; la llamada sola ya +3,3/+3,8). La 2.ª
  instancia sí vale (en otro núcleo, razón 1,03; FIFO iguales en el aparato): si se retoma, con otro seguimiento de lo sucio, medido antes que nada.
  D2 (`SCON4_D2`) y D7 (`SCON4_BANCO_D7`) quedan en el árbol, apagados. El aserto «la 2.ª cedió» de banco_d7.c cuenta mal (2988 con FIFO iguales).
- **D4 encendido por defecto en la Vita** (decisión del usuario): `SCON4_MUSYX_AUX` sin definir = «hilo» con `__vita__`; «0» lo apaga; el 4.º núcleo
  rinde peor para este hilo. En Linux, apagado. Hoy en la Vita, 1v1 p50 ≈ 23,2-26,4 ms (criterio 12 / 14,5): siguen T9.13 (render en su núcleo) y abaratar el dibujo.

### Pendientes abiertos tras T9.12b-2 (03/12/26) <!-- RKO (03/12/26 18:35) -->
- **Decisión del usuario (03/12/26 18:31): el plan B sigue, con la puerta en 12b-3** (D2 ≤ 1,5 ms y el dibujo de la 2.ª instancia
  en otro núcleo encarecido ≤ 15 %); si no, aparcarlo y pasar a T9.13, que no depende de D7 y se puede adelantar.
- D7 a producción (R): P1 pilas por frame (acotar el tramo, ≈ 34 ms si se copian 8 MiB en la Vita), P2 estado del host por delta, P3 `--wrap` que no
  llegan a `i2_` (chequeo en CMake), P4 montón y TLS de coro compartidos; ARAM fuera del renombrado y RAM a 24 MiB; MusyX y aux_hilo fuera de la 2.ª.
- D4: medir `aux=0/1` y `auxn=` en la Vita y decidir `hilo` por defecto; DN/FZ en el hilo; TSan sin control positivo válido (la prueba es el volcado
  de la DSP + mutantes); instantánea L3 → `mx_aux_hilo_juntar` antes; atexit frágil; sin probar con `--videos` largo.

### Pendientes abiertos tras T9.12b-1 (03/12/26) <!-- RKO (03/12/26 12:31) -->
- **Decisiones del usuario (03/12/26):** **D7** prueba de concepto de 1-2 h al empezar 12b-2 (enlazar el juego dos veces en modo base con prefijo,
  medir tamaño/memoria y si arranca; luego se decide si sigue el plan B); **D4** la reverb/eco de MusyX diferida a otro hilo en 12b-2 (diferir, no quitar);
  **D1-D6 las de R**: V1 primero (V2 solo si la medida lo pide); instrumentación de stores midiendo antes su coste en la Vita y cubriendo memcpy/asm/E/S/
  MusyX/HVQM4; entrega en el hilo del juego con la lista derivada por arnés; 2.ª ventana de pilas dentro de D7; reparto de núcleos tras medir gxpaq.
- Calces locales al hilo para `irq_enabled`/`busy_tick` de gos.c (R, A5); guardas por frame (tareas 0x19-0x1D, vídeos) → en serie.
- «RAM quieta» de gxpaq/gxtex (R, M4): decidir con capturas de aurora si el render lee la copia del dibujo.
- K3 sin vídeos, KO ni fin de ronda con más jugadores; diff de las regiones rw de /proc/self/maps en el arnés.
- La estimación no llega al criterio (12 / 14,5) ni con el plan B: el dibujo (12,6 p50) y gxpaq (≈ 29 ms estimado) mandan → T9.13.

### Pendientes abiertos tras T9.12 (03/12/26) <!-- RKO (03/12/26 08:23) -->
- **Fila 98 resuelta:** el trampolín es por hilo (hueco 0xFC del TLS, TPIDRURO − 0x410, confirmado en el aparato). T9.12b-T9.14 crean sus hilos con
  `plat_hilo_crear`; las corrutinas de esos hilos, DENTRO de su pila real (la comprobación asíncrona del kernel no la cubre el trampolín).
- Bajos (R): una callback que llamara a una importada desde una zona fuera de [lo, hi) pisaría la llamada en curso; un error de `plat_hilo_esperar` en
  banco_video/gx no borra el hilo; `tools/vita/envoltorios_chk.py` siempre con `--base` en `check.sh`.
- En la Vita: el pase V no corrió (falta `G4NJDA.iso` en ux0:data/scon4); la burbuja SCON40090 (mutante m0) la borró el usuario a mano (03/12/26).

### Pendientes abiertos tras T9.11 (03/12/26) <!-- RKO (03/12/26 04:45) -->
- **DECIDIDO por el usuario el 03/12/26 (las de la noche del 02→03/12/26):** <!-- RKO (03/12/26 07:12) -->
  (1) referencias a escala < 1: a 544×408 la **exacta** (`dffview --escala 0.85 --reduccion punto` + `build/t911/r/inv_punto.py`); a 720×408, sin
  referencia exacta, la captura de aurora (`--captura-aurora`), como se recomendó; (2) **ritmo anclado al vblank de la Vita, confirmado** (un frame
  por vblank; medir el refresco real en T9.13).
- **GXPeekZ real en el port: se mantiene PARADO** (decisión del usuario, 03/12/26): el port sigue devolviendo la Z de borrado; no se enciende ni
  en el PC ni en la Vita. `gxgl_peekz` queda solo como herramienta.
- **T9.13:** coste de partir la escena de GXM por copia (≈ 8 MB de store/load); copias en U8/U5U6U5; salida (o + 0,25)/255; n y lineal en la clave
  del programa de copia; GXPeekZ en su punto de la FIFO un frame tarde; la lectura de la CPU de los destinos de copia; el literal de 5 888
  caracteres de gxgl.c y su `getenv`; la columna de más del 16:9 en los menús (853×480, 720×408).
- Sin .dff del fundido cruzado entre rondas: grabar una.

### Pendientes abiertos tras T9.10c (03/12/26) <!-- RKO (03/12/26 01:20) -->
- **Decisiones del usuario (02/12/26):** logic op = tabla nueva derivada de GX en aurora, PC y Vita, con el desempate de B en las dos; personajes con
  el criterio ORIGINAL (≥ 0,98 sin filtro; «sin motas» solo diagnóstico, tope 0,2 %).
- **T9.11:** las copias del EFB a textura (35 297 dibujos quitados en el juicio de T9.10c: sombras del suelo y copia de pantalla de 4p).
- **T9.13:** varyings ≤ 9 (GLES2 garantiza 8), 17 vec4 de fragmento (16 garantizados), `glBlendColor` ausente en vitaGL, bias_clamp/min_lod/edge
  LOD, mips nativos de GXM, precisión de `v_zw` en CG; la memo depende de que `es_tev()` de gxpaq siga a `GxTevMemo` (compartir la lista).

### Pendientes abiertos tras T9.10b (02/12/26) <!-- RKO (02/12/26 21:40) -->
- **Paleta en la Vita (decisión del usuario, 02/12/26):** 64 matrices; en T9.10c, dos tamaños (8 y 64) como bit de la clave; en T9.13, medir si caben
  226 vec4 de uniformes en GXM; si no, 31 matrices (+28-39 % de lotes) o búfer de uniformes.
- **T9.13 (CG en el aparato):** fastmath/fastprecision/fastint apagados y sin `SHARK_OPT_UNSAFE`; ¿GXM redondea o trunca la salida a 8 bits?; paleta
  indexada por atributo, WPOS y globales `static` en CG; normalización u8 y fma de GXM en el vértice.
- **T9.10c:** el prólogo de producción (muestreo, interpolación y cuantización de colores, z, x, blend) solo lo verá el SSIM; la memo de describir
  ahorra poco (5-15 %) si gxpaq no marca por lote los cambios del TEV.

### Pendientes abiertos tras T9.10a (28/11/26) <!-- RKO (28/11/26 23:15) -->
- **T9.10b:** describir por lote solo cuando cambien los registros del TEV (≈ 1,3-1,8 ms en la Vita si se describe siempre).
- **Color de vértice ausente = 0** (contrato y aurora) frente a blanco en Dolphin: 180 dibujos de sg4_modo_4p_3mc; mirarlo en el SSIM de T9.10c.
- `exp2f` de glibc frente a newlib: la niebla puede salir ±1 entre PC y Vita (T9.10c y T9.13 lo admiten).
- Reglas sin hardware que las confirme (salida `& 255`, konst 128/96/64/32, textura apagada = 255, k de SPEC): inertes en el corpus; contrastar si cambian la imagen.
- F11: GXES v2 que guarde las dos mitades de BP 0xE0-0xE7 (`GxTevBanco`).

### Pendientes abiertos tras T9.9b (28/11/26) <!-- RKO (28/11/26 09:08) -->
- **En la Vita (T9.13):** UBC1 en disposición lineal, paso/alineación implícitos de los niveles, índice 3 transparente de UBC1_ABGR, nibble de P4,
  swizzles GRRR/RRRR; medir `us_tex` y `us_paq` en el banco.
- El hash de versiones de `gxestado` domina la caché caliente (≈ 4-6 ms estimados en la Vita) y es de 32 bits (colisión = textura vieja): validar por
  escrituras de memoria del port.
- Tope de la caché de texturas: 8 MiB (3-7 escenas); un modo entero (sg4_vscom) ≈ 12 MiB: decidir con la memoria real.
- La mezcla 3/8-5/8 y el medio con alfa 0 de CMPR solo tienen a aurora como fuente (YAGCD dice «como DXT1»): contrastar en hardware o Dolphin (leer, no copiar).

### Pendientes abiertos tras T9.9a (28/11/26) <!-- RKO (28/11/26 01:58) -->
- **Coste de `gxpaq` en la Vita** (estimado ≈ 29 ms en 1v1 frente a ≈ 14 ms del núcleo del render): medir `us_paq` del banco con las 3 .dff de
  `build/t99a/b/dffdl/`; vías: mallas en la GPU una vez, NEON, memoizar `gxdec_vtx`, validar por versión de memoria.
- **`gxpaq_frame` exige la RAM de consola quieta** mientras corre (R, M1): con el dibujo en el 4.º núcleo (T9.12b), con el juego parado y sin escribir
  las copias del EFB en la RAM; igual para las texturas de T9.9b.
- T9.9b: recuento de lotes con la clave de textura; paleta y caché a medida de la Vita (≈ 8 MiB); luces con texgens EMBOSS; prueba de las uv del 16:9.

### Pendientes abiertos tras T9.7 (27/11/26) <!-- RKO (27/11/26 16:08) -->
- **H1 no se cumple todavía** (1v1 con sonido en la Vita: media 25,2 ms, p50 27,5, p99 38,1; lógica 10,0 · dibujo 12,0 · MusyX 3,4 · resto 1,4 ms p50).
  El riesgo de «≈ 20-22 ms» se confirmó (algo peor). **Plan B decidido con el usuario → T9.12b**; 3-4 jugadores se deciden con la medida de T9.12b.
- En ARM, el lote de O2 de Inverse, InvXpose y MultVec es más lento que la vía exacta (micro 0,65-0,85×): dejar en lote solo lo que gane (≈ 0,1-0,2 ms).
- El banco de T9.6 se compiló sin `SCON4_LIBPERF`: sin PMU en T9.7; compilar con libperf para T9.12b.
- Al acabar el último pase el banco se quedó parado al cerrar (sin volcado); mirar la salida del encadenado en T9.12b.

### Pendientes abiertos tras T9.8 (27/11/26) <!-- RKO (27/11/26 20:24) -->
- La elección de mips por filtro y su recorte siguen en gxtrad (`resolver`): subirlos a gxestado en T9.9b (texturas).
- `gxestado_logicop_aprox`: tabla citada de Dolphin (GPL-2.0+, desde T7.14) que ahora irá a la Vita: decidir si se reescribe. <!-- RKO (28/11/26 09:24) -->**Decidido (usuario, 28/11/26): se reescribe en T9.10c** desde la semántica de GX, sin código de Dolphin.
- Ninguna .dff lee la copia de pantalla a 16:9: grabar una para que la red `gxtrad_flujo` cubra ese camino sin el port.
- **En la Vita solo 1v1** (usuario, 27/11/26): el filtro del host de los modos de 3-4 jugadores va en T9.19.

### Pendientes abiertos tras T9.6 (27/11/26) <!-- RKO (27/11/26 12:07) -->
- **T9.7 (H1, con el usuario y la Vita):** el lote `build/t96/b/t97/` (escenarios.txt + env.txt): autopruebas de O2/O4/O7 en el A9 (también en o2t y o3a),
  el criterio «cabe» (p50 ≤ 12 ms, p99 ≤ 14,5 ms, < 1 % de frames > 16,68 ms) en 1v1, Ver, entreno y 3 contra 3, lockstep con y sin sonido, y cada
  optimización apagada por separado. Vita estimada tras O1-O7: 1v1 ≈ 23-25 ms menos lo que O2/O4/O7 ganen en ARM. **El riesgo de ≈ 20-22 ms sigue.**
- ARM o Thumb (`vita-o3a` frente a `vita`) se decide en T9.7 con cifras.
- `lbl_8027C550` (0,3 de la reverb, .sdata2) no lo excluye la guarda de O7: sin solape real hoy. T9.14: `mx_aux.c` repite la reverb para el host.
