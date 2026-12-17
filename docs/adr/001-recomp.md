<!-- RKO (25/09/26 22:20) -->
# ADR 001 — Andamio de recompilación estática (DolRecomp + ModernGekko)

- **Estado:** aceptado (F1 cerrada, hito **L0** alcanzado, 25/09/26).
- **Revisión:** trimestral, o antes si cambia el CPU ABI o el Module ABI de ModernGekko.

## Contexto
Queríamos un ejecutable Linux de SCON4 2.1.0 en días, mientras el decomp (F2+) avanza durante meses, y resolver
dudas empíricas para el diseño. La pila DolRecomp + ModernGekko (runtime basado en Dolphin 2606) tiene menos de
4 meses, lleva mucho código generado por IA, su ABI cambia a menudo y es GPL. Por eso vive **fuera del repo**
(`~/Projects/scon4-recomp`) y con versiones fijadas en `tools/recomp/pins.lock`.

## Decisión
Usarlo como **lanzador Linux (L0) y banco de pruebas** con dos usos: sustituir y enganchar funciones, y hacer pruebas
automáticas. **No es el port nativo**: vídeo, audio, DSP y CARD siguen siendo Dolphin. El port nativo (F4-F8, aurora)
sigue siendo el objetivo.

## Resultados (25/09/26)

| Prueba | Resultado |
|---|---|
| Recompilación (backend C, GCC 16) | 518 592 instrucciones, **0 opcodes desconocidos**, módulo de 66 MB en 4 min 5 s |
| Código de SCON4 (cueva EXI2, Gecko C2/04) | Se ejecuta nativo: `fallback=0`, `smc_failed=0` |
| Avisos SMC (105) | Todos del SDK (Pad `SPECx_MakeStatus`, `__CARDCheckSum`, caché, `OSExceptionInit`): inofensivos |
| `--headless` | Abortaba: el runtime forzaba esperar a los shaders y la barra de progreso usaba ImGui sin contexto. Arreglado con `patches/ModernGekko-0001-headless-no-wait-shaders.patch` |
| Rendimiento inicial | 33 FPS (~55 % de velocidad) con 1 núcleo saturado; Dolphin JIT: 60 FPS con 0,44 núcleos |
| Causa | ~50 % del tiempo en el despachador; el ~98 % de los despachos es la espera activa del frame: `Debug_PadPollRawQueueCount` (0x80011978) → `HSD_PadGetRawQueueCount` |
| Solución | `GameSettings/SG4JDA.ini`: `[Core] StaticRecompIdlePC = 0x800119B4` (sitio de retorno; 0x800119B0 nunca es sitio de dispatch) → **59,9 FPS**, CPU ~57 % |
| Sesión jugada (6 min) | Media 59,3 FPS, mediana 59,9, caídas a 46-53 en el 8,7 % de las muestras; vídeo, menús, trajes, combate y guardado OK |
| Spike de sustitución | `RECOMP_PATCH` sobre `HSD_Rand` (0x801CCDC8, 577 llamadas `bl` directas) reimplementado en C: **se ejecuta** (34 007 llamadas en 40 s) y mantiene 59,9 FPS |

## Consecuencias para el decomp
- **Sí se puede sustituir una función del juego por C propio** dentro del recomp, también en llamadas `bl` directas.
  Esto abre un **segundo oráculo** para validar funciones NONMATCHING en F5: la función decompilada, envuelta como
  mod, corre dentro del juego completo a 60 FPS.
- **Límites observados:**
  - El fragmento de 16 KB que contiene una función parcheada pasa entero a fallback (JIT de Dolphin).
    Muchas funciones parcheadas implican muchos fragmentos en JIT: correcto, pero más lento.
  - Un mod trabaja sobre `CPUState` (registros) y memoria de consola vía `external_read`/`external_write`.
    Una función decompilada necesita un **envoltorio** que traduzca argumentos y retorno, y **no puede llamar a otras
    funciones del juego** (el mod ABI no lo permite).
  - Todo es GPL (DolRecomp GPL-3.0, ModernGekko GPL-3.0/2.0+): compatible con nuestra licencia, pero el módulo
    recompilado deriva del DOL comercial y **no se distribuye** (se genera en la máquina del usuario).
- **Backend LLVM: no usar** (DolRecomp issues #27, #30, #33; #27 es justo un DOL con código inyectado, como SCON4).

## Cómo reproducir
1. Clonar `ExpansionPak/ModernGekko-Template` en `pins.lock:template` con submódulos. Los tres repos de ExpansionPak
   se pueden tomar de `~/Projects/scon4-mirrors`.
2. `git -C lib/ModernGekko apply <repo>/tools/recomp/patches/ModernGekko-0001-headless-no-wait-shaders.patch`.
3. `make check && make tools`.
4. `tools/recomp/run.sh` hace lo demás: extrae la ISO, recompila si falta el módulo, instala `GameSettings` y lanza.

Herramientas: `tools/recomp/bench.sh` (FPS y perf sin input), `tools/recomp/playlog.sh` (FPS mientras se juega) y
`tools/recomp/mods/hsd_rand_spike/` (mod de ejemplo; `run.sh --spike`).
