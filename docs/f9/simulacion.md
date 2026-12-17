<!-- RKO (25/11/26 18:56) — T9.0 (A): perfil del código caliente y estrategia de optimización de la simulación para la Vita (sin romper el determinismo) -->
# T9.0 · A — Perfil y estrategia de optimización
## Resumen
- **SCON4 pesa más que G4NJDA** (lo medido en la Vita era G4NJDA): combate 1v1 p50 en base x86-64 1,08-1,22 ms (G4 0,79) → **Vita ≈ 40-46 ms sin
  sonido, ≈ 46-51 con sonido** (estimación: PC × 37,5; i686 × 24 da lo mismo; ambas factores calibrados con G4 en este tramo: 0,79/1,24 ms ↔ 29,7 ms).
  Hace falta **≈ 3× en 1v1**, no 2×. La causa: SCON4 hace 4778 PSMTXConcat por frame en 1v1 (G4 2194): más geometría con piel.
- **El 58-74 % del frame es el DIBUJO del juego** (`fn_80011884`: HSD_StartRender + fn_80011B58), no la lógica; `HSD_PObjDisp` 41-60 %.
  El 74 % de las PSMTXConcat, el 98-100 % de PSMTXInvXpose y todo HSD_MtxScaledAdd son **matrices que solo van a GX** (envolventes, normales,
  cargas; temporales locales, no estado). En 1v1 eso es **≈ 54 % del tiempo** (i686): la palanca grande, y es exacta para el estado.
- El **67 % de las muestras está en ppcfp.h** (emulación de la coma flotante de Gekko: NaN/NI/empate); en ARM PSMTXConcat lleva 29 `vmrs`
  y 40 `vmov` (objdump del banco de la Vita): cada comprobación vacía la tubería de la VFP. La **fma soft de doble** es el 8 % en 1v1 y el
  **20 % en el 4p de SCON4** (spline.c splArcLengthPoint de un WObj y el sen/cos de MSL); hay 34 copias de `ppcfp_fma_soft` (99 KB en ARM).
- **CapUnlocker NO sube la frecuencia: da el 4.º núcleo** (README y main.c de GrapheneCt/CapUnlocker, leídos 25/11/26; C igual): la memoria
  vita-port-herramientas-referencia lo dice mal. 444 MHz es lo que pide el banco; la frecuencia real hay que medirla.
## Lo medido (órdenes y fuentes; todo en build/t90/a/, HEAD b013b2a)
- `construir.sh linux-gcc-i686|linux-gcc-base|vita` (scon4-banco); pases T con `pases.sh` en `datos-{i686,base}/`; perf plano `perf.sh`
  (`cpu-clock:u`: las cadenas salen vacías y gprof cae con las corrutinas) ⇒ el reparto dibujo/lógica sale de una **copia instrumentada**
  (`copia/` = git archive HEAD + `parche_medida{,2}.py`, build `i686-medida`, `medida.sh`; `medida/v1_p*.txt`, `medida/p{3,5}.txt`).
- p50 de combate (ms; escena 6): base / i686 / **Vita estimada (base×37,5)**:
  sg4_modo_ver_1v1 1,22 / 1,81 / **46** · sg4_vscom 1,20 / 1,78 / **45** · sg4_entreno 1,08 / 1,58 / **41** · sg4_modo_ver_3mc 1,39 / 1,93 / **52** ·
  sg4_modo_4p_2p 1,10 / 1,64 / **41** · sg4_modo_4p_3mc (último combate, 6 personajes) — / 3,06 / **≈ 73** · selección de personajes de sg4_4p
  2,56 / 3,60 / **≈ 90-96** · menús (escena 3) 0,52 / 0,78 / **≈ 19**. Comprobación: G4 chr_vs_kak_nej 0,79 / 1,24 (Vita medida 29,7); modo_4p_4p 2,16 / 3,29 (Vita 80,4).
- Por frame (i686, pase entero): ver_1v1 1713 µs = dibujo 1121 (65 %) + resto 592; 4p_3mc 2371 = 1408 (59 %) + 963; G4 1v1 963 = 562 + 401;
  G4 4p 2287 = 1470 + 817; menús 762 = 564 (74 %) + 199. Concat por frame: 4778 / 4709 / 2194 / 6378 / 2151.
- perf plano i686 (combate): **1v1** PSMTXConcat 32,3 %, PSMTXInvXpose 19,3, fma soft 8,3, HSD_MtxScaledAdd 5,2, GXLoad*MtxImm 4,2, gfn_host_of
  3,3, SetupSharedVtx 1,3, mtx_row_vec 1,1, PSMTXInverse 1,0. **4p SCON4** Concat 18,3, fma soft 19,8, InvXpose 12,8, SplArcIntegrand 5,2,
  PSMTXInverse 3,2, gfn 2,5, ScaledAdd 2,4. **Con sonido (TS)**: igual + HandleReverb (reverb HI de MusyX en la CPU del juego) 3,6 %. **¿Coincide con la Vita?** Sí en lo grueso (T7.12b: matrices ≈ 50 %, fma soft ≈ 9 % en 1v1); el A9 exacto, T9.1.
## Herramientas en el aparato (solo leído; vita-agent-use @ae140b9 y web 25/11/26)
- **vita-agent-use `performance measure/watch`**: % de CPU por núcleo (idleClock), FPS (framebuffers) y memoria; no funciones ni frecuencia
  (src/performance*.c). **libperf** (shoui520/libperf, MIT): contadores PMU del A9 por hilo (6 eventos + ciclos) entre fronteras de la aplicación,
  sin muestreo; `libperf.skprx` en *KERNEL (aprobación, `config plan/apply`) + `libperf.suprx` en el vpk; CSV en ux0:data. **psp2-tooling**
  (Grarak, GPL-3): muestreo de PC por CoreSight por USB, pero pide **módulos de DevKit 3.65 que no se incluyen** y deja el modo desarrollo: no.
- **Protocolo propuesto (T9.1, ≈ 1 h con el usuario):** banco `vita-o3` con pase «P» por **zonas** (lógica = TsksExec+wP_RunObjectFrameFunctions,
  dibujo, PObjDisp solo-GX, tic de MusyX) con `sceKernelGetProcessTimeWide` (sin plugin) y, si el usuario aprueba libperf, ciclos/instrucciones/
  fallos de caché I y D por zona. Pases: calibración de MHz (1 min), sg4_vscom T y TS (2×3000 frames ≈ 5 min), sg4_modo_ver_1v1 T (≈ 6 min),
  sg4_modo_4p_3mc 3000 frames desde el combate (≈ 4 min), menús (1 min), 4 juegos de eventos PMU sobre sg4_vscom (≈ 10 min); vita-agent-use
  `performance watch` en paralelo (carga por núcleo). **Frecuencia real:** `scePowerGetArmClockFrequency` (lo pedido) + bucle calibrado de 10^8
  sumas dependientes (1/ciclo en el A9) frente a sceKernelGetProcessTimeWide + ciclos de libperf ÷ base de tiempo de 1 MHz (las tres deben dar 444).
  Necesita la ISO de SCON4 en ux0 (1,4 GB; ≈ 301 MB libres el 24/11: C propone subirla comprimida).
## Propuesta para la ADR 008
**Decisión 1 — estrategia (recomendada):** primero quitar del núcleo de la simulación lo que solo va a GX, luego abaratar la emulación de coma
flotante con caminos rápidos exactos, todo en C portable (el PC usa el mismo código ⇒ la regresión de 75 lo valida bit a bit). Alternativas:
(b) NEON/float rápido en todo — **prohibido** (FTZ siempre, sin doble, sin redondeo único: cambia el estado); (c) saltar dibujos — fuera del
lockstep (col. 6: `frameCount++` está dentro de fn_80011884), solo como opción para 3-4 jugadores.

| Optimización | Base (i686) | Ganancia estimada | Bits |
|---|---|---|---|
| O1 Matrices solo-GX diferidas: SetupRigid/SharedVtx/Envelope y pobj_load_nrm_tex emiten «carga de matriz» con las entradas copiadas; el cálculo (Concat, ScaledAdd, InvXpose) lo hace el lado GX (PC: exacto en el mismo hilo ⇒ FIFO idéntica; Vita: hilo de render/4.º núcleo, NEON permitido) | 54 % 1v1, 31 % 4p | −40-50 % 1v1, −25 % 4p | estado igual; FIFO de la Vita distinta del PC (no está en las columnas) |
| O2 Lotes exactos (<!-- RKO (26/11/26 18:13) -->en T9.4, con pruebas enteras en vez de banderas: `docs/f9/o2o3.md`): PSMTX*/HSD_Mtx* de estado en VFP/SSE con las banderas acumuladas (FPSCR IDC/UFC/IOC/OFC; MXCSR) leídas una vez y caída a la vía lenta; empate de FMADDS con una prueba entera de la palabra baja | resto de ppcfp.h (≈ 15-25 %) | −10-15 % | iguales (fuzz contra la vía lenta + 75) |
| O3 Una sola `ppcfp_fma_soft` extern (hoy 34 copias, 99 KB) | caché I del A9 | 1-3 % (a medir) | iguales |
| O4 fma de doble con transformaciones sin error y redondeo a impar (Boldo-Melquiond 2008) con prefiltro de rango; caída a la soft | 8 % 1v1, 20-25 % 4p | −5 % 1v1, −12-15 % 4p | iguales (banco de la fma de T7.12b) |
| O5 `gfn_host_of`: tabla directa/caché en vez de búsqueda binaria en 5312 entradas | 3 % | −3 % | iguales |
| O6 -O3 (T7.12b: −5-6 %), modo ARM (−2 %) | — | −5-7 % | iguales |
| O7 MusyX en la simulación (HandleReverb y el synth) con O2 | +5,3 ms/frame en la Vita | −1-2 ms | iguales |
Acumulado estimado 1v1 SCON4 con sonido: ≈ 48 ms → **≈ 15-18 ms**: justo. 4p: ≈ 78 → ≈ 35-40 ms: **no cabe a 60**.
**Palancas aparte:** 4.º núcleo con CapUnlocker (simulación, mezclador, render, y O1/lectura de la ISO); DMR (+16 MiB: memoria, no velocidad);
500 MHz solo con plugins de terceros (+12 %, no recomendado sin medir temperatura).

**Decisión 2 — 3-4 jugadores (la duda del usuario).** Lo que cuesta: escala con los **personajes** (matrices de piel ×2,9 de 1v1 a 4p en G4; la lógica
×2,0), no con la cámara; en SCON4 el 4p es 1,7× su 1v1 (6 personajes, 73 ms) y la **selección de 4 jugadores ≈ 90 ms** (más que el combate). Opciones:
(a) **recomendada:** F9 apunta a 1v1 y 3 contra 3 (3mc ≈ 1,15× el 1v1) a 60; los modos de 3-4 jugadores se dejan **ralentizados** (el juego va a
cámara lenta, la simulación sigue igual y en lockstep) con un aviso, o se ocultan (C), y se decide tras T9.7 con la cifra real; (b) dibujo a 30 en
4p (la cola del mando de 2: el propio bucle del juego, SCENE_LOOP de m_boot.c, ya hace lógica sin dibujo) — ahorra ≈ 30 %, insuficiente solo y
rompe la col. 6; (c) perseguir 5× — no compensa (≈ 20-30 h más sin garantía).

| Id | Qué | h | Dep. | Vita con el usuario |
|---|---|---|---|---|
| T9.1 | Perfil en el aparato: pase P por zonas, calibración de MHz, libperf (si se aprueba), vita-agent-use performance; SCON4 en ux0 | 3 | T9.0 | sí (≈ 1 h) |
| T9.2 | O1 matrices solo-GX diferidas (PC primero: FIFO idéntica, 75 + ven) | 6-8 | T9.1 | no |
| T9.3 | O2+O3 lotes exactos de matrices de estado + fma soft única (fuzz 10^9, autoprueba en el banco) | 5-6 | T9.1 | no |
| T9.4 | O4 fma de doble exacta + O5 gfn_host_of | 3-4 | T9.3 | no |
| T9.5 | O7 MusyX en la simulación; -O3/ARM en el preset | 2-3 | T9.3 | no |
| T9.6 | O1 en el hilo de render/4.º núcleo (con el renderizador de B) y NEON para lo solo-GX | 3-4 | T9.2, render de B | no |
| T9.7 | Medida y lockstep LS en el aparato tras T9.2-T9.5; decide 3-4 jugadores | 2-3 | T9.2-T9.5 | sí (≈ 1 h) |
| T9.8 | (condicional) opción «4 jugadores a 30 imágenes» o ralentizado, fuera del lockstep | 3 | T9.7 | sí |
**Criterio «cabe»** (en el aparato, combate 1v1 de SCON4 con sonido: sg4_vscom, sg4_modo_ver_1v1, sg4_entreno): hilo de la simulación **p50 ≤ 12 ms y
p99 ≤ 14,5 ms** (deja ≈ 2 ms de margen sobre 16,68), < 1 % de frames > 16,68 ms; render y mezclador < 80 % de su núcleo; regresión de 75 IGUAL.
## Riesgos
- O1 debe seguir haciendo en la simulación sus escrituras de estado (`lbl_8024B158`, HSD_PerfCountEnvelopeBlending, pobj_jobj_setup_matrix); solo
  sale la cuenta (y la decisión «copia si no es invertible» de InvXpose va al lado GX). Las cifras son del i686: el A9 puede repartir distinto
  (por eso T9.1 va primero). SCON4 1v1 varía ±15 % con escenario y personajes; el p99 sube con efectos (sg4_4p p99 4,8 ms i686).
## Preguntas para el usuario
1. 3-4 jugadores: (a) ralentizado con aviso, (b) ocultos en la Vita, (c) dibujo a 30 solo ahí (fuera del lockstep). Recomiendo (a) y decidir en T9.7.
2. ¿Libperf en *KERNEL para T9.1? (sí: ciclos y cachés; no: solo tiempos por zona).
3. ¿Vale que la FIFO de GX de la Vita no sea bit a bit la del PC (el estado sí)? Necesario para hacer lo solo-GX con NEON (T9.6).
## Pendientes / LIMPIEZA / confirmaciones
- Corregir la memoria vita-port-herramientas-referencia (CapUnlocker = 4.º núcleo); la fma soft por defecto en Linux (ADR 006) encaja en T9.3.
- LIMPIEZA (filas puestas): **port/gmon.out** (mío: prueba de CMake al configurar con -pg), build/t90/a/{i686-pg,gprof,datos-pg,copia,i686-medida,perf}.
- Sin procesos vivos; sin ventanas ni sonido; red solo lectura (4 READMEs); ni Vita ni Vita3K; ~/.config y partidas sin tocar; TMPDIR propio;
  sin commits. **Un `rm -f /dev/null` se coló en una orden mía** (falló sin permisos; /dev/null intacto): contra la regla, sin efecto. Árbol versionado sin tocar; `git status`: solo `?? port/gmon.out` (mío).
