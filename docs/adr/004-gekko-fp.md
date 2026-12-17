<!-- RKO (26/09/26 17:45) -->
# ADR 004 — Coma flotante de Gekko en el port: `include/guest/ppcfp.h` (T4.5)

## Decisión
- Las operaciones normales de C (`+ - * /` en float/double, int↔float, double→float) se escriben tal cual: con
  SSE2 y `-ffp-contract=off` coinciden con Gekko (un redondeo IEEE; en simple, el paso por doble de Gekko no
  cambia el resultado para `+ - * /`).
- Donde el asm original tiene una instrucción especial, el C del juego usa su macro:

  | asm | macro | en MWCC | en el port |
  |---|---|---|---|
  | fmadds / fmsubs / fnmadds / fnmsubs | `PPC_FMADDS(a,c,b)`… | intrínseco `__fmadds`… | FMA con un solo redondeo a simple + `Force25Bit(c)` + NaN a la PPC |
  | fmadd / fmsub | `PPC_FMADD`… | `__fmadd`… | `fma()` + NaN a la PPC |
  | fmuls con frC doble | `PPC_FMULS(a,c)` | `a*c` | `Force25Bit(c)` |
  | fres / frsqrte | `PPC_FRES` / `PPC_FRSQRTE` | `__fres` / `__frsqrte` | tablas de estimación de Gekko |
  | fsel | `PPC_FSEL` | `__fsel` | `a >= 0 ? b : c` (NaN → c) |
  | fctiwz | `PPC_FCTIWZ` | `(s32)x` | truncar con saturación |
  | `bl __cvt_fp2unsigned` | `PPC_FP2U` | `(u32)x` | semántica del runtime de MWCC |
  | frsp | `PPC_FRSP` | `(f32)x` | con la rareza de NI (abajo) |

- Semántica y tablas de **Dolphin** (GPL-2.0-or-later, medidas en hardware), traducidas a C.
- **FPSCR.NI = 1 en todo el juego.**
  - `OSInit` llama a `PPCSetFpNonIEEEMode()` sin condiciones (0x80165110 en G4NJDA y SG4JDA).
  - El cambio de contexto FPU del SDK es perezoso, así que un hilo nuevo hereda el FPSCR.
  - En el port, NI = MXCSR.FTZ (como Dolphin: FTZ sin DAZ). `gos_init` lo activa y `coro_create` hereda el MXCSR y la
    palabra de control x87 de quien crea la corrutina.
    <!-- RKO (22/10/26 17:31) — T7.1 -->**Desde T7.1, NI es una variable del SO del port:** ver «Caché del modo NI (T7.1)».

## Verificado
- `tests/guest/ppcfp_host_test.c` (en `check.sh` [3b], con UBSan y también con -O2):
  - `frsqrte`: **57/57 vectores de hardware** de Dolphin;
  - `fmadds` con empate: da 0xBF55BF17, cuando el doble redondeo ingenuo daría 0xBF55BF18;
  - un caso construido donde `Force25Bit` cambia `fmuls`;
  - `fres`: casos especiales y error relativo máximo 1,9e-4, dentro del 1/4096 que garantiza la especificación;
  - bordes de `fctiwz` y `__cvt_fp2unsigned`, propagación de NaN, y el modo NI.
- `tests/guest/ppcfp_mwcc.c` + `tools/check_ppcfp_mwcc.py` (`check.sh` [4]): con GC/1.3.2 cada macro genera su
  instrucción (y `PPC_FP2U` llama a `__cvt_fp2unsigned`).
- `test_coro` (herencia del MXCSR) y `test_gos` (main y los hilos corren con NI).

## Diferencia conocida (aceptada)
Con NI, Gekko decide si un resultado en simple es subnormal ANTES de redondear, y x86 con FTZ DESPUÉS. Una operación
de C normal cuyo resultado exacto caiga en (2⁻¹²⁶·(1−2⁻²⁵), 2⁻¹²⁶) da 2⁻¹²⁶ en el port y 0 en Gekko. Si algún
oráculo lo detecta en una función, ese cálculo se envuelve en `PPC_FRSP(...)`.

## Uso en el DOL (G4NJDA, guía para F5)
| Librería | fmadds | fmsubs | fnmsubs | fmadd | frsqrte | fres | fctiwz | paired-single |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| juego (sin TU asignada + game/) | 1141 | 238 | 149 | 60 | 33 | 0 | 1509 | 0 |
| sysdolphin (HSD) | 201 | 18 | 16 | 1 | 44 | 0 | 44 | 0 |
| musyx | 18 | 0 | 6 | 0 | 5 | 0 | 44 | 34 |
| SDK dolphin | 1 | 0 | 5 | 0 | 5 | 3 | 4 | 239 |

`fctiwz` y `fmadds` son lo más frecuente: el decompilador tiene que marcar cada `fmadds` del asm con `PPC_FMADDS`,
porque con `-fp_contract on` MWCC contrae `a*c+b` y el port no (compila con `-ffp-contract=off`). Los paired-single
del SDK/MusyX (PSMTX/PSVEC) se reescriben en C en el port con estas mismas macros.

<!-- RKO (22/10/26 17:31) — T7.1: caché del modo NI (decisión D6 de docs/f7/verificacion.md y punto 21 de la ADR 006) -->
## Caché del modo NI (T7.1)
Estado: **aceptada** el 22/10/26 (T7.1). Sustituye a «En el port, NI = MXCSR.FTZ» de la Decisión.

### Regla nueva
- **FPSCR.NI es estado del SO del port**: la variable `int gos_fp_ni` de `port/src/os/gos.c` (0 o 1; 0 al arrancar el
  proceso). `PPC_GET_NI()` (ppcfp.h) la lee y **solo `PPC_SET_NI(on)` la cambia**.
- `PPC_SET_NI` ya no está en ppcfp.h sino en gos.c, y pone a la vez el **«flush to zero» del host**, que siguen necesitando
  las operaciones de C en simple (`+ - * /`) para dar el 0 de Gekko:
  - x86-64: MXCSR.FTZ (bit 15), sin DAZ, como antes y como Dolphin;
  - AArch64: FPCR.FZ (bit 24); ARM con VFP (la Vita): FPSCR.FZ (bit 24);
  - otra arquitectura: `#error`.
  - Las dos ramas de ARM compilan (`arm-vita-eabi-gcc` da `vmrs`/`vmsr`; `clang --target=aarch64-linux-gnu`, `mrs`/`msr`),
    pero no se han ejecutado. **Pendiente para la Vita:** en ARM, FZ también lee como 0 las entradas subnormales
    (FTZ + DAZ), y Gekko no; hay que contrastarlo con las pruebas de ppcfp.
- Así **ppcfp.h ya no tiene instrucciones de x86** (ADR 005): lo propio de cada arquitectura está en la capa del port.
- **Una sola variable para todo el SO, no una por hilo:**
  - El SDK fija NI una vez, en `OSInit` → `PPCSetFpNonIEEEMode` (0x80165110), antes de crear hilos.
  - En el DOL, fuera de ahí, solo escriben el FPSCR `__OSFPRInit` (al arrancar), el cambio de contexto de la FPU
    (`OSLoadFPUContext`) y los manejadores de error de `OSError` (`PPCMtfpscr`), que el port no usa.
  - Las corrutinas siguen heredando de quien las crea el FTZ del host (coro.c, sin cambios), así que el FTZ coincide con
    la variable en todos los hilos.
  - Límite: un `PPC_SET_NI` con otro valor cuando ya hay hilos cambiaría la variable para todos, pero el FTZ solo en el
    hilo que llama. El juego no lo hace. Si algún día hiciera falta NI por hilo, la variable pasaría a `HostThread`
    (gos.c) y se cambiaría en `switch_to`.
  - <!-- RKO (22/10/26 17:57) — T7.1 (rev-ni) -->Límite: en Linux, un manejador de señal arranca con el MXCSR por
    defecto (0x1F80, sin FTZ), y `siglongjmp` no lo restaura. Si el código sale de un manejador así, la variable sigue en
    1 y el FTZ queda a 0. scon4-core no lo hace: sus manejadores solo escriben el informe y vuelven a lanzar la señal. El
    arnés de ppcdiff sí lo hace cuando el lado C falla o agota el tiempo (`on_sig` → `siglongjmp`), pero corre con
    NI = 0, así que no le afecta. Con NI = 1, el arreglo es volver a poner el modo tras el salto
    (`PPC_SET_NI(PPC_GET_NI())` en `run_c`). Antes de T7.1, ese mismo salto pasaba NI a 0 sin avisar.
  - Al restaurar un estado (rollback), NI se pone con `PPC_SET_NI` y no copiando el entero, para que el FTZ del hilo
    que restaura lo acompañe.
- **Rollback (ADR 005):** `gos_fp_ni` es un entero sin punteros del host, junto a `now`, `RunQueueBits`… de gos.c; entra
  en la estructura serializable del SO (L3). El FTZ de cada corrutina ya va en su marco guardado, en la pila de la
  corrutina, dentro de la RAM de consola.
- **Quién llama a `PPC_SET_NI`:** `gos_init`, `OSInit` (osinit.c), `scon4-core` (main) y el intérprete de ppcdiff
  (`mtfsb0`/`mtfsb1 29`, `mtfsf`, `mtfsfi`). El asm interpretado y el C del port leen el mismo NI.
- **Pruebas que no enlazan el port:** `tests/guest/ppcfp_host_test.c` define su `gos_fp_ni` y un `PPC_SET_NI` que solo cambia
  la variable. Así comprueba que las macros dependen de NI y no del MXCSR.
- **Pruebas del port:**
  - el FTZ del host lo prueba ahora `test_gos` (variable y FTZ iguales en main, en los hilos y en el host tras `gos_init`);
  - `test_coro` comprueba la herencia del entorno de coma flotante con el modo de redondeo.
    <!-- RKO (22/10/26 17:57) — T7.1 (rev-ni) -->Lo mira en la palabra de control x87 (`fegetround`) y en el MXCSR (1/3
    en simple: hacia abajo da 0x3EAAAAAA). El `fegetround` de glibc en x86-64 solo lee la palabra x87 (`fnstcw`). Sin
    la segunda comprobación, un `coro_create` que no heredara el MXCSR pasaba `test_coro`, aunque `test_gos` lo seguía
    detectando.

### Por qué
- **El coste.** El `stmxcsr` de cada `PPC_FRSP`/`PPC_FMADDS` era la mayor parte del tiempo de la simulación. El perfil de
  vscom antes del cambio: `PSMTXConcat` 56 %, `PSMTXInvXpose` 15 %, `HSD_MtxScaledAdd` 7 %.
- **Lo que hace ahora el compilador.** Con la variable, carga NI una vez por función en lugar de una por operación. En
  scon4-core, los `stmxcsr` pasan de 3268 a 3, que son `coro_create`, `coro_switch` y `PPC_SET_NI`.

### Verificado (T7.1, en `build/t71/ni`: árboles privados «antes» = HEAD ae66807 y «despues», mismo preset `linux-gcc`)
- **Hashes de `SCON4_PAD_LOG`** (columna 6 en cada frame y columna 7 con `SCON4_PAD_HEAP=60`), a 36 000 frames, en 23
  ejecuciones:
  - los 21 guiones de `tools/pad/`, los de SCON4 con la ISO SG4JDA;
  - la partida real p889;
  - la ejecución sin mando (`SCON4_UNIMPL_MAX_CALLS` = 2 000 000, como `tools/frontier.sh G4NJDA 2000000`).
  - Resultado: **los 23 `.frames` son idénticos byte a byte**, con los mismos stubs y las mismas líneas PAD-ESCENA. Con
    mando, todos llegan a combate (escena 6).
  - <!-- RKO (22/10/26 17:57) — T7.1 (rev-ni), en build/t71/rev-ni -->**Qué ven y qué no ven estos hashes.** La
    revisión forzó el desajuste en un árbol privado:
    - variable a 0 con el FTZ a 1: idénticos en vscom, p889 y sg4_4p, este con el montón en cada frame;
    - FTZ a 0: en vscom cambia el hash del montón desde el frame 300 (165 de 599);
    - con el FTZ a 0, variable a 1 contra variable a 0: cambia desde el frame 180.

    Así que las macros sí reciben subnormales, pero mientras el FTZ esté puesto, el valor de la variable solo se nota en
    la franja que redondea a 2^-126, y los hashes del juego no lo ven. La coherencia entre la variable y el FTZ la
    vigilan `test_gos` (`ni_ok`, con 5 fallos en cada desajuste forzado) y `ppcfp_host_test`.
  - La revisión repitió la comparación con el binario de HEAD en otros escenarios, todos idénticos (columnas 6 y 7,
    stubs y PAD-ESCENA): `build/t566/pad/play/p_cut.tsv` y `build/t566/pad/entreno.tsv` (36 000 frames), vscom con
    `SCON4_PAD_HEAP=1` (54 000 frames) y sg4_4p con `SCON4_PAD_HEAP=1` (36 000 frames).
- **ctest 45/45**, con el preset y con UBSan.
- **Pruebas de ppcfp y del intérprete:**
  - `ppcfp_host_test`, con UBSan a -O1 y también a -O2;
  - el intérprete de ppcdiff (`test_interp`): 6698 comprobaciones, 0 fallos, igual que antes.
- **`ppcdiff_all.py` (-j 3):** la misma tabla que antes, línea a línea. Son 77 validadas y 1 con diferencias: el falso
  positivo conocido de `seq_opcode_group_27`.
- **ppcdiff con `--hard-floats`** (2000 casos) de `psDispSub`, `fn_80105AA0`, `HSD_ForeachAnim`, `fixGeneratorJObj`,
  `HSD_MtxScaledAdd`, `fn_8007A6FC`, `fn_8007A81C` y `fn_8007A67C`:
  - 0 DISTINTOS e idénticos a los de antes;
  - lo mismo con NI = 1. El arnés de ppcdiff corre con NI = 0, así que para esta pasada se añadió un constructor
    `PD_NI=1`, solo en las copias privadas.
  - <!-- RKO (22/10/26 17:57) — T7.1 (rev-ni) -->Matiz de la revisión: en 5 de las 8 funciones (las que tienen casos en
    que fallan los dos lados: `fn_80105AA0`, `HSD_MtxScaledAdd`, `fn_8007A6FC`, `fn_8007A81C` y `fn_8007A67C`), el
    primer fallo del lado C por señal deja el FTZ del host a 0 (ver el segundo «Límite»). Al salir, el arnés tiene NI = 1
    con FTZ = 0, así que esa pasada no comprobó todos los casos en el modo del juego. Con
    `PPC_SET_NI(PPC_GET_NI())` tras el `siglongjmp` (probado en privado con `HSD_MtxScaledAdd`), sale NI = 1 con
    FTZ = 1 y las mismas cifras.

### Rendimiento
Tiempo por campo de VI = frame lógico, sin imagen.
- **Cómo se midió:**
  - `SCON4_FRAMETIME` es un parche de medida solo en los árboles privados (`build/t71/ni/ftpatch.py`, el de T5.74);
  - sin `SCON4_PAD_LOG`, 36 000 frames, `nice -n 10`, `setarch -R` y una sola CPU (`taskset -c 12`);
  - antes y después, alternados y de uno en uno;
  - dos pasadas, que difieren < 2 %. La tabla da la segunda.
- **Condiciones:** Ryzen 7 5800X3D, escritorio en reposo (carga ≈ 2), GCC 16.2.1, `RelWithDebInfo` (-O2) sin `-march`.

| Escenario | Antes: media / p99 (ms) | Después: media / p99 (ms) | Factor (media / p99) |
|---|---:|---:|---|
| vscom | 1,145 / 2,764 | 0,623 / 1,498 | ×1,84 / ×1,85 |
| entreno | 1,999 / 2,568 | 1,100 / 1,422 | ×1,82 / ×1,81 |
| sg4_vscom (SG4JDA) | 0,962 / 2,161 | 0,526 / 1,211 | ×1,83 / ×1,78 |
| chr_vs_gar_jir | 1,831 / 4,139 | 1,016 / 2,288 | ×1,80 / ×1,81 |
| partida real p889 | 1,881 / 5,111 | 1,034 / 2,761 | ×1,82 / ×1,85 |
| sin mando | 1,987 / 4,487 | 1,089 / 2,385 | ×1,83 / ×1,88 |

- **Factor del cambio solo: ×1,8.** El ×2,55 de T5.74 llevaba además `-march=x86-64-v3`, que pone en línea el `fma()` de
  ppcfp.h (sin v3 es una llamada a la libm).
  - Con v3, en un árbol privado, el factor es **×2,3-2,5**: vscom 0,477 / 1,154 ms.
  - Con v3, los `.frames` son idénticos a los de antes en vscom, sg4_vscom, chr_vs_gar_jir, sg4_4p, p889 y sin mando.
  - Adoptar v3 en el preset es otra decisión: el binario no arrancaría en CPU sin AVX2/FMA.
- **Los picos de ~23 ms no cambian**: son las cargas síncronas del DVD, no la coma flotante. Siguen siendo 1-15 campos de
  más de 16,6 ms por ejecución.
- **Perfil después del cambio** (vscom, 12 000 frames): `PSMTXConcat` 42 %, `PSMTXInvXpose` 10 %, `HSD_MtxScaledAdd` 6 %,
  el `fma` de la libm 5 % y `gfn_by_guest` 4 %. El siguiente margen está en las matrices.

<!-- RKO (07/11/26 18:18) — T7.12b: la fma soft (PPCFP_FMA_SOFT) y la coma flotante medida en el Cortex-A9 de la Vita -->
## T7.12b: la fma soft y el Cortex-A9 (la Vita)
Detalle y pruebas en `docs/f7/vita.md` §5.
- **La `fma()` de la newlib de VitaSDK no es fusionada** (`lib_a-s_fma.o` = `vmla.f64`, dos redondeos; `fmaf` redondea dos veces
  pasando por doble). Con ella la Vita no daría la simulación del PC.
- **`PPCFP_FMA_SOFT`** (solo la rama GCC de `ppcfp.h`; la de `__MWERKS__` no cambia): todas las macros pasan por `ppcfp_fma(a, c, b)`.
  Con `=1`, una fma correctamente redondeada escrita en el proyecto (ruta entera de 128 bits con pares de u64; NI como el FTZ de x86,
  decidido después de redondear y sin DAZ; atajos en doble que nunca tocan un subnormal y atajo entero para los ceros) y la **vía
  f32** (`_Generic`: con los tres operandos `f32`, `PPC_FMADDS` y familia calculan `(f64)a*c ± b`, que ya es la fma). Se activa sola
  con `__vita__` o con `__arm__` sin `__ARM_FEATURE_FMA` (`#error` si se fuerza a 0 ahí). En Linux, por defecto `=0`: la `fma()` de
  glibc, con el `.text` idéntico al de antes. Validada con 500 M de casos por NI contra glibc, mutaciones, lockstep 10/10 byte a
  byte con la soft forzada en Linux, mslchk (18 funciones, 0 distintos) y en el aparato (`ppcfp_fma_autotest`: hash y 320 bordes).
  En x86 la soft va un 21-25 % más rápida que la `fma` de glibc. **Decisión del usuario (07/11/26):** usarla también por defecto en
  Linux, en un tramo aparte con la pasada de lockstep 75×4.
- **i686:** la `fma` de glibc para i386 no ve el MXCSR.FTZ; el preset `linux-gcc-i686` lleva `-DPPCFP_FMA_SOFT=1` (y SSE2, sin x87).
- **FPSCR en ARM:** NI = FZ (bit 24, lo de T7.1) y además **DN = 0 siempre** en `coro_ftz` (la Vita arranca con DN = 1 y daría el NaN
  por defecto 0x7FC00000 en vez de propagar el de la entrada, como Gekko). Medido en el aparato: FPSCR 0x03000000 al arrancar y
  0x6100009D tras `gos_init`.
- **Lo pendiente de T7.1, medido en el A9** (autoprueba `fp` del banco con NI): el FZ de ARM **sí lee a cero las entradas
  subnormales** (DAZ: «daz» = 0), y en la conversión float→doble también. «Diminuto» en `(float)doble` sale **después** de
  redondear (tiny = 0x00800000), como en x86: en ese caso la Vita coincide con el PC (la «diferencia conocida» con Gekko de arriba
  es la misma). El NaN se propaga (con DN = 0) y el caso de modeldyn.c:13100 da lo mismo que el PC.
- **Consecuencia del DAZ (aceptada por el usuario el 07/11/26, condicionada a columnas 1-6 iguales):** solo cambia el montón
  (columna 7 de `SCON4_PAD_LOG`) cuando los datos traen floats subnormales (claves de animación en model2.c `mc_interp`/
  `fn_8006CA48`, `MATH_atan2`, el suavizado de modeldyn.c). Emulado en el PC con FTZ+DAZ: modo_historia distinto solo en la
  columna 7, en 190 frames sueltos. En la Vita real: chr_vs_kak_nej con las columnas 1-6 iguales en los 2996 frames y la 7 distinta
  desde el 2627. Arreglarlo exacto no es barato (habría que tratar cada carga de un float que pueda ser subnormal); si un día hace
  falta lockstep exacto PC↔Vita (juego en red por retardo), empezar por las curvas de animación de model2.c y `MATH_atan2`.
- **Otras diferencias de C plano entre x86 y el VFP** (sin efecto en lo medido): el NaN generado (0/0, inf − inf) es negativo en x86
  y positivo en ARM (las macros ya fijan el de Gekko); las conversiones fuera de rango (`(s32)f` con NaN) son UB y difieren (el
  juego usa `PPC_FCTIWZ`/`PPC_FP2U`; `-fsanitize=float-cast-overflow` no saltó en 10 escenarios).
- **Opciones:** `-ffp-contract=off`, sin `-ffast-math`/`-funsafe-math-optimizations` (GCC metería NEON, que siempre vacía a cero),
  `-mfpu=neon` (VFPv3), no `neon-vfpv4`. GCC emite `vmla`/`vmls` de VFPv3 aun con `-ffp-contract=off`: no son fusionadas, el
  resultado IEEE es el mismo.
