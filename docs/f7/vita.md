<!-- RKO (07/11/26 18:14) — T7.12b: el port en la PS Vita (spike): base variable, pilas en el hilo, trampolín, FP, banco y lo medido en la Vita real (orquestador, a partir de los informes de A, B, C y R y de RESULTADOS.md) -->
# La PS Vita (T7.12b, spike)

Guía de lo que hace falta para que el C del port corra en la PS Vita, tal como queda tras el spike T7.12b (07/11/26), y lo que
se midió en la Vita real del usuario (HENkaku Ensō, CPU a 444 MHz). El spike solo lleva la **simulación sin imagen ni sonido**
(lo que hace `scon4-core boot ISO` sin ventana); el backend de imagen sobre vitaGL, el sonido y el menú de opciones de la Vita
(ADR 005) quedan para el port de la Vita (objetivo 3).

**Veredicto del spike:** **corrección, OK**: la Vita corre la misma simulación que el PC (lockstep 2996/2996 con las columnas 1-6
iguales). **Velocidad, falta**: el combate 1 contra 1 tarda 28,7 ms por frame (p50) y el de 4 jugadores 78,0 ms, frente a un
presupuesto de 16,68 ms; hace falta optimizar **unas 2× (1v1) y unas 5× (4 jugadores) solo la simulación**, antes de sumar imagen
y sonido.

## 1. Qué cambia respecto a Linux (resumen)

| Pieza | Linux (por defecto) | Vita | Dónde |
|---|---|---|---|
| RAM de consola | memfd en 0x80000000 (identidad, ADR 003) | array `__gmem_ram` del binario (base variable) | `include/guest/gmem.h`, `port/src/guestmem.c`, `gen/dolsyms.S` |
| Variables del DOL | `PROVIDE(n = ABSOLUTE(0x8…))` | símbolos relativos a `.bss` (`.set n, __gmem_ram + off`) | `tools/gen_guest.py --base-variable` |
| Pilas de las corrutinas | ventana 0x81800000-0x82000000 del memfd | bloque `gmem_pilas` en la parte baja de la pila del hilo «scon4-juego» (12 MiB) | `gmem.h`, `port/src/vita/plataforma.c` |
| Llamadas al sistema | directas | por un trampolín que cambia a la pila del hilo si hace falta | `port/src/vita/trampolin.S`, `gen_envoltorios.py` |
| Cambio de contexto | `coro_x86_64.S` | `coro_armv7.S` (AAPCS, guarda el FPSCR) | `port/src/coro*.S`, `port/src/coro.c` |
| Modo NI de Gekko | MXCSR.FTZ | FPSCR.FZ, y DN = 0 siempre | `port/src/os/gos.c`, `coro_ftz` en `coro.c` |
| `fma` | la de glibc (FMA3) | `ppcfp_fma` soft (la de newlib no es fusionada) | `include/guest/ppcfp.h` (`PPCFP_FMA_SOFT`) |
| Entorno, rutas, reloj | variables de entorno, rutas del PC | `ux0:data/scon4/env.txt`, `ux0:data/scon4/…`, `sceKernelGetProcessTimeWide` | `port/src/vita/plataforma.{h,c}` |

Todo lo de la Vita se valida antes en el PC con dos presets que reproducen sus condiciones (§8): **`linux-gcc-base`** (x86-64 con
base variable) y **`linux-gcc-i686`** (32 bits, base variable y fma soft).

## 2. RAM de consola con base variable (`SCON4_GMEM_BASE`)

La Vita no deja elegir la dirección de la RAM (no hay `mmap` en 0x80000000 ni memfd), así que la RAM de consola es un array del
propio binario y una dirección de consola deja de ser un puntero del host (ADR 003, sección «T7.12b»).

- **Opción de CMake `SCON4_GMEM_BASE`** (OFF por defecto; la ponen a ON los presets `linux-gcc-base`, `linux-gcc-i686` y `vita*`):
  define `GMEM_BASE_VARIABLE=1` para todo (juego, HSD, `os/` y `port/`) y llama a `tools/gen_guest.py --base-variable`. Sin la
  opción todo sale como antes: el `dolsyms.ld` de siempre y el DOL sin cambios (las macros nuevas solo están en la rama GCC de
  `gmem.h`).
- **La RAM:** `unsigned char __gmem_ram[0x02000000]` (32 MiB: MEM1 de 24 MiB + 8 MiB que corresponden a la ventana de pilas), en
  `.bss` y alineado a 4 KiB. No se alinea a más: en la Vita, una `.bss` alineada a más de una página sale en un tercer segmento
  LOAD y `vita-elf-create` falla («Layout error: overlapping sections»).
- **Macros de `gmem.h` en modo base:**
  - `DP(T, v)`: comprueba la ventana y devuelve `__gmem_ram + (v & 0x01FFFFFF)`; el alias sin caché 0xC0000000 cae en la misma
    MEM1 (no hay alias mapeado aparte). Las direcciones de la ventana de pilas van a `gmem_pilas` (§3).
  - `GADDR(p)`: `0x80000000 + (p − __gmem_ram)`, con aserto de que `p` está en la RAM (o en `gmem_pilas`).
  - `GP_RAW`/`GA_RAW`: **biyección exacta de 32 bits** (`GA_RAW(GP_RAW(v)) == v` para todo u32), porque el juego guarda en
    punteros también enteros y floats (el bytecode de HSD apila floats con `GP_RAW`). No pliegan el alias. Los valores
    **< 0x10000** («NULL + desplazamiento» del código descompilado, p. ej. `fn_80087B40(NULL)` = 0x44) van y vuelven tal cual.
  - `GADDR` y `GA_RAW` aceptan también **enteros** (campos `DISC_PTR` u32): `__builtin_classify_type` elige la rama en compilación.
  - `GMEM_HOST_BASE` (puntero del host de la dirección física 0) y `gmem_es_ram(p)`; en `guestmem.h`, `gmem_host(u32)` y
    `gmem_guest(const void*)`.
- **Variables del DOL, relativas a `.bss`:** `tools/gen_guest.py --base-variable` genera `gen/dolsyms.S`, que define
  `__gmem_ram` en `.bss` y cada variable del DOL como `.weak n` + `.set n, __gmem_ram + off`. **Por qué un `.S` y no el
  `PROVIDE` del `dolsyms.ld`:** un `PROVIDE` fuera de `SECTIONS` deja el símbolo absoluto (`SHN_ABS`) aunque se escriba
  `__gmem_ram + off`; `ld` de x86-64 en PIE le suma la base, pero `vita-elf-create` no reubica las referencias a símbolos
  absolutos, y **la Vita carga el módulo reubicado** (en el aparato, los datos 1 MiB más arriba): el juego leía otra dirección y
  abortaba (`gmem: puntero fuera de la ventana`, initialize.c:221; crash2, §10). El `.weak` hace de `PROVIDE`: una definición
  fuerte en C la sustituiría, y `tools/check_dolsyms.py` lo caza. El `dolsyms.ld` se sigue generando (con
  `PROVIDE(n = __gmem_ram + off)`), pero sus `PROVIDE` no hacen nada si el símbolo ya está definido.
- **Comprobación:** `tools/check_dolsyms.py EXE dolsyms.ld` (ctest) verifica en modo base que cada variable vale
  `__gmem_ram + off` y **no es absoluta** (tipo `A` de `nm`); para el ELF de la Vita, `NM=arm-vita-eabi-nm`. El banco repite la
  comprobación en el aparato (autoprueba «reubicación», §6).
- **Cuidado (lección de A):** en la Vita `__gmem_ram` cae hacia 0x81xxxxxx-0x82xxxxxx, **dentro** de la ventana
  0x80000000-0x82000000: un puntero del host tomado por dirección de consola no aborta allí. En `linux-gcc-base` (PIE) la RAM
  queda por encima de 4 GB y cualquier truncado a 32 bits revienta, y en `linux-gcc-i686` los punteros miden 4 bytes: por eso
  todo lo que vaya a la Vita pasa antes por esos dos presets.
- **Coste en el PC:** la base variable cuesta un 1-4 % en x86-64 (vscom 2,07 → 2,11 s; modo_4p_4p 35,9 → 37,4 s, una CPU).

Lo que suponía identidad y se arregló en el tramo (en la rama del port o con el mismo texto en MWCC; los dos DOL no cambian):
`SLIB_M_Free` (el pool es dirección de consola: `GADDR(lbl_80222BA8)` en 44 ficheros y `DP(MHeap, pool)`), punteros leídos por
varargs como `u32` (`HSD_SetInitParameter`, `HSD_ForeachAnim`), `seq_ptr_add`, `eh3_at`, `BC_PUSH`, los `(u32)(uintptr_t)` de
seqtrace.c, osreport.c y gos.c, el `GMEM_BASE` de gxdff.c, gxdiag.c, hsdv.c y ventana.c, el `DV()` de `dolvars.h`, y
`memcpy/memset/strlen` redeclarados con `unsigned long` (`GSIZE` en `gtypes.h`: `unsigned long` en MWCC, `__SIZE_TYPE__` en GCC).

## 3. Las pilas, dentro de la pila del hilo «scon4-juego»

**El problema:** el kernel de la Vita comprueba que el SP está dentro de la pila **registrada** del hilo y, si no, mata la
aplicación (stop reason 0x10006, error C2-12828-1). Lo hace en (algunas) llamadas al sistema **y también en entradas
asíncronas** (expulsión del hilo, cambio perezoso de la VFP). Las corrutinas del SO del port (cada hilo del juego es una
corrutina, `port/src/os/gos.c`) tenían su pila en la RAM de consola, fuera de la pila del hilo: crash1 (en `sceIoWrite`) y crash3 (con el
PC en `padr_hook`, código de usuario, al cabo de ~10 min; §10).

**La solución:**
- **La ventana de pilas de consola** [0x81800000, 0x82000000) no se traduce a `__gmem_ram` sino al bloque **`gmem_pilas`** (8 MiB,
  alineado a 4 KiB; `gmem.h`, `GMEM_PILAS_OFF`/`GMEM_PILAS_SIZE`). `DP`, `GADDR`, `GP_RAW`/`GA_RAW` y `gmem_es_ram` lo tienen en
  cuenta (la biyección se mantiene intercambiando las imágenes). Las últimas 8 MiB de `__gmem_ram` quedan sin usar (el tamaño y los
  símbolos del DOL no cambian). La plataforma lo fija con `gmem_fijar_pilas(p)` **antes** de `gmem_init`; en Linux, si nadie lo
  fija, `gmem_init` lo pide al montón (así el lockstep de `linux-gcc-base` valida la traducción). En identidad no hace nada.
- **El hilo del juego:** en la Vita, `main` crea con `plat_hilo_juego` un hilo **«scon4-juego»** con pila de **12 MiB**
  (`sceKernelCreateThread`; si el kernel no la da, prueba 11, 10 y 9 MiB) y espera a que acabe; el banco entero corre en él.
  `plat_pilas_juego`, llamada desde ese hilo, reparte la parte baja de su pila: 64 KiB de separación, **8 MiB para `gmem_pilas`**,
  64 KiB, **256 KiB de zona del host** (`coro_fijar_zona_host`: de ahí salen las pilas de `coro_create_host`) y, por encima, los
  marcos del host y la zona del trampolín (§4). En Linux, `plat_hilo_juego` llama a la función directamente.
- **Sin páginas de guarda:** la Vita no tiene `mprotect` de usuario; `coro.c` las omite con `__vita__` (y la pila del host sale de
  la zona del hilo, o de `malloc` si no hay zona). Un desbordamiento de una pila de corrutina pisaría en silencio la vecina:
  aceptado.
- **Autoprueba «SP de una corrutina del juego»** (banco): crea una corrutina en la ventana de pilas y comprueba con
  `plat_sp_en_pila_hilo` que su SP está dentro de la pila del hilo; si no, el banco no sigue.
- **Resultado en el aparato:** con este arreglo, el pase 1 completo (14 min) sin caídas y **0 llamadas al sistema cambiadas de
  pila** por el trampolín.

## 4. El trampolín de las importaciones (red de seguridad)

Antes del arreglo de las pilas, la primera defensa fue el trampolín (C), que se queda como red de seguridad:
- **Toda función importada** (los stubs de `.vitalink.fstubs.*`, también los que usa newlib) se enlaza con `-Wl,--wrap=X`. La lista
  sale del propio binario: `port/src/vita/CMakeLists.txt` enlaza primero `scon4-banco-sinenvolver` con los mismos objetos y
  `gen_envoltorios.py OBJDUMP ELF SALIDA` escribe un `__wrap_X` por función («`ip = __real_X; b scon4_trampolin`», `SALIDA.S`) y la
  lista de `--wrap` (`SALIDA.rsp`). En el aparato fueron 59 funciones.
- **`scon4_trampolin`** (`trampolin.S`, modo ARM): si el SP está dentro de la pila del hilo (o el trampolín está apagado), salta
  directo; si no, pasa a una zona reservada **64 KiB por debajo del SP de `main`** al llamar a `plat_pila_hilo_init`
  (`sceKernelGetThreadInfo`), copia 16 palabras de argumentos de pila, llama con r0-r3 y d0-d7 intactos y vuelve al SP de antes.
  Cuenta los cambios (`plat_pila_hilo_cambios`).
- **Fuera del envoltorio:** solo `sceClibMemcpy/Memmove/Memset/Memcmp/Memchr` (las rutinas de memoria de newlib): código de usuario
  que no entra en el kernel y que se llama cientos de veces por frame.
- **`plat_pila_hilo_init` lo primero en `main`**, en el hilo principal y antes de crear corrutinas. Hay una carrera con el hilo
  principal (el trampolín es global): el principal avisa justo antes de bloquearse en `sceKernelWaitThreadEnd` y el hilo del juego
  espera a verlo (y 100 ms más) antes de arrancar; al terminar, lo apaga.
- **`plat_salir(código)` en TODA salida** (apaga el trampolín y llama a `sceKernelExitProcess`), nunca `sceKernelExitProcess` a
  secas: los finalizadores de la libc (`psvDebugScreenFinish`) corren en el hilo principal, con el SP fuera de la pila del hilo del
  juego, y el trampolín los mandaba a la zona de una pila ya liberada (data abort al salir con START tras el pase 1). `plat_relanzar`
  también lo apaga.
- **Coste:** en el pase de tiempo de 6000 frames hecho antes del arreglo de las pilas, 112 036 llamadas cambiaron de pila
  (~19 por frame): despreciable. Con el hilo «scon4-juego», 0.

## 5. Coma flotante en el Cortex-A9

- **La `fma()` de la newlib de VitaSDK no es fusionada.** En `libm.a`, `lib_a-s_fma.o` es `vmla.f64` (multiplicar, redondear,
  sumar, redondear) y `fmaf` redondea dos veces pasando por doble; la versión de VFPv4 está vacía (el A9 no la tiene). Con la
  `ppcfp.h` de antes, la Vita no habría dado la simulación del PC.
- **`PPCFP_FMA_SOFT`** (B; `include/guest/ppcfp.h`, solo la rama GCC; la rama `__MWERKS__` no cambia): una `ppcfp_fma`
  correctamente redondeada, escrita en el proyecto, que no depende del FPSCR ni del MXCSR. Se **activa sola** con `__vita__` o con
  `__arm__` sin `__ARM_FEATURE_FMA` (forzarla a 0 ahí da `#error`). En Linux, por defecto sigue la `fma()` de glibc (código máquina
  idéntico al de antes); para probar la soft, `-DPPCFP_FMA_SOFT=1`. Partes:
  - ruta entera de 128 bits (pares de u64) con un solo redondeo al más cercano;
  - con NI, copia el FTZ de x86 medido con una sonda (decide «diminuto» después de redondear, ±0 con el signo del resultado, sin
    leer a cero las entradas subnormales);
  - atajos en doble cuando un solo redondeo de C ya es el de la fma (producto exacto, o b = ±0), con rangos que nunca tocan un
    subnormal (así el FZ de ARM no cambia nada), y un atajo entero para a o c = ±0;
  - **vía f32**: `PPC_FMADDS/FMSUBS/FNMADDS/FNMSUBS` son macros con `_Generic`; con los tres operandos `f32` calculan
    `(f64)a*c ± b` directamente (un redondeo de C ya es la fma). El 100 % de las `PPC_FMADDS` del juego tienen operandos `f32`.
  - Coste: en ARM un `PPC_FMADDS` pasa de ~480 a 96 instrucciones estáticas; en x86 la soft va un 21-25 % más rápida que la `fma`
    de glibc. **Decisión del usuario (07/11/26): la fma soft por defecto también en Linux, en un tramo aparte** con la pasada de
    lockstep 75×4 (pendiente en la ADR 006).
- **Pruebas:** `tests/guest/ppcfp_fma_test.c` (contra la `fma` de glibc con MXCSR.FTZ = NI; 500 M de casos por NI sin
  diferencias; hash y 320 bordes en `tests/guest/ppcfp_vectors.h` para comparar en otra arquitectura) y `ppcfp_host_test` con la
  soft (`tools/check.sh` [3b]). Con `-DPPCFP_FMA_TEST_EMBED` deja `ppcfp_fma_autotest`, que el banco ejecuta en el aparato.
- **FPSCR:** el modo NI de Gekko es **FPSCR.FZ** (bit 24; `PPC_SET_NI` en gos.c), y `coro_ftz` en ARM pone además **DN = 0
  siempre** (bit 25, «NaN por defecto»): la Vita arranca con DN = 1 (FPSCR = 0x03000000 en el aparato) y entonces todo NaN que sale
  de una operación sería 0x7FC00000, cuando Gekko y x86 propagan el de la entrada (0xFFFFFFFF del juego salía 0x7FC00000 en el
  montón). Cada corrutina guarda su FPSCR (`coro_armv7.S`) y una nueva hereda el de quien la crea. En el aparato, tras `gos_init`:
  FPSCR = 0x6100009D (FZ = 1, DN = 0, al más cercano).
- **Opciones de compilación:** `-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard`, `-ffp-contract=off` (heredado) y **nada de
  `-ffast-math`** ni `-funsafe-math-optimizations` (GCC metería NEON en float, que siempre vacía a cero y no es IEEE). `neon-vfpv4`
  no: el A9 no la tiene. GCC emite `vmla`/`vmls` de VFPv3 aun con `-ffp-contract=off`: no son fusionadas (dos redondeos), así que
  el resultado IEEE es el mismo.
- **Lo que sigue distinto del PC (aceptado, ADR 004 §T7.12b):** el FZ de ARM lee a cero las **entradas** subnormales (DAZ) en
  operaciones de C plano y en la conversión float→doble. En el PC, con FTZ+DAZ emulado, solo cambia la columna 7 (montón) de
  modo_historia en 190 frames sueltos; en el aparato, la columna 7 de chr_vs_kak_nej desde el frame 2627 (§9). Las columnas 1-6
  salen iguales. Medido en el aparato con la autoprueba `fp`: vacía 00000000, daz 00000000 (DAZ), **tiny 00800000** («diminuto»
  decidido después de redondear, como el PC), nan ffffffff (con DN = 0) y decae 80eeabc8.
- **libm:** de la newlib solo entran `nan`, `nanf` y `trunc`/`truncf` (exactas, aritmética entera); lo demás es la libm de MSL
  portada (T5.73).

## 6. El banco de medida (`scon4-banco`)

`port/src/vita/banco.c`: lo mismo que `scon4-core boot ISO` sin ventana (la variante **sin0** del lockstep, verificacion.md §4.1)
con un guion de mando de T5.80 durante N frames, más el tiempo de cada frame lógico y las autopruebas. Compila también en Linux
(stdout en vez de pantalla; sin menú ni cadena) para probarlo en el PC.

**Carpeta de datos** (`ux0:data/scon4/` en la Vita; en Linux, el primer argumento):

| Fichero | Qué es |
|---|---|
| `env.txt` | `VAR=valor` por línea (`#` = comentario): la Vita no tiene variables de entorno; el banco hace `setenv` con cada una al arrancar (`plat_entorno_cargar`), así las lecturas de `getenv` del port siguen igual. Lo normal: `SCON4_UNIMPL=tolerant`, `SCON4_UNIMPL_MAX_CALLS=100000000`, `SCON4_VITA_MHZ=444`, `SCON4_VITA_DN=0` |
| `escenarios.txt` | un pase por línea: `nombre iso frames T\|L [heap]`. **T** = tiempo (sin `SCON4_PAD_LOG`: la medida limpia); **L** = lockstep (`SCON4_PAD_LOG` con `SCON4_PAD_HEAP=heap`, comparado en el aparato con la referencia) |
| `G4NJDA.iso` | la ISO |
| `esc/<nombre>.tsv` | la tabla de mando: `build/t580/rev/esc/<nombre>/real.tsv` |
| `ref/<nombre>.frames` | (pase L) el `SCON4_PAD_LOG` de referencia del PC: `build/t580/rev/esc/<nombre>/real.frames` |
| `res/<nombre>.<pase>.<variante>.*` | lo que escribe: `.resumen.txt`, `.tiempos.tsv` (frame, escena, µs), `.log` (stdout + stderr), `.unimpl.tsv` y, en L, `.frames`. `<variante>` = la build (`o2t`, `o3t`, `o2a`, `pc`) |

- **Variables propias:** `SCON4_VITA_MHZ` (reloj de la CPU, 444 por defecto; 333 es el de serie de las aplicaciones),
  `SCON4_VITA_DN` (el DN antes del juego; desde que `coro_ftz` lo pone a 0, solo se ve en la línea «al arrancar»),
  `SCON4_BANCO_SALIR=1` (salir al acabar sin esperar a START: Vita3K) y, en el PC, `SCON4_BANCO_X86_DAZ=1` (MXCSR.DAZ: el FZ de
  ARM en x86, para experimentos).
- **La medida:** el gancho `gos_visor_frame` de os/pad.c, una vez por frame lógico; del final de un gancho al principio del
  siguiente = la simulación + el render a la FIFO (que se descarta) + la fila del mando. Lo que hace el propio gancho (pantalla,
  fichero, `sceKernelPowerTick` cada 60 frames para que la Vita no se duerma en los pases largos) queda fuera. El resumen da
  media, p50, p95, p99 y máx por escena, y los frames de más de 16,683 ms (un frame a 59,94 Hz).
- **El pase L no mide la simulación:** el hash FNV-1a de 24 MiB por frame que pide `SCON4_PAD_HEAP=1` lo domina (~283 ms por frame
  en la Vita). Los tiempos buenos son los del pase T.
- **Autopruebas al arrancar** (en pantalla y al principio del `.log`), en este orden:
  1. **reubicación**: cuatro variables del DOL (`lbl_8024B198`, `lbl_80276D64`, `lbl_80222BA8`, `DefaultThread_80244BD0`) están
     en `__gmem_ram + (dirección − 0x80000000)`; si no, el banco para.
  2. **fma soft** (`ppcfp_fma_autotest`): «tabla 0 mal de 320; hash NI=0 48ccfad3771aa047 OK, NI=1 0ff395c643ef2520 OK». Si sale
     MAL, la Vita no daría la simulación del PC. Tarda 12,7 s en el A9.
  3. **pila del hilo**: límites y zona del trampolín, y cuántas llamadas han cambiado de pila.
  4. **coro** (`prueba_coro.c`): 1000 idas y vueltas, registros callee-saved machacados por el otro lado, FPSCR heredado y propio
     («FZ heredado 1 propio 0»), alineación de la pila, fin de corrutina y **llamadas al sistema desde una corrutina** (reloj,
     `sceIoGetstat`, `sceIoWrite`): si el trampolín fallara, la Vita caería aquí y no en el pase.
  5. **fp** (`prueba_fp.c`): vacía, daz, tiny, nan y decae con NI (§5). Sale «DISTINTO DE GEKKO» en la Vita por el DAZ: es lo
     esperado.
  6. **SP de una corrutina del juego** dentro de la pila del hilo (§3).
  7. El FPSCR al arrancar, tras preparar el entorno, tras `gos_init` y en el hilo del juego, y un **vigilante** que cuenta los
     frames en que cambia el entorno FP del hilo (0 en todos los pases).
- **Menú (Vita):** arriba/abajo elige, **X** ejecuta un pase, **TRIÁNGULO** ejecuta desde ahí hasta el final en cadena (el banco se
  relanza con `sceAppMgrLoadExec` entre pases, `-e N -c`; **O** durante la cuenta de 5 s la para), **START** sale. Un pase no se
  repite en el mismo arranque (el juego no se reinicia): al acabar, START sale. Salida 4 = tope de frames (lo normal).
- **Pase L en el aparato:** compara las columnas 1-6 (frame, cola, fila, escena, botones, hash de `.data`..`.bss`) y la 7 (hash del
  montón) por separado, con el primer frame distinto de cada grupo. Comprobado con mutaciones (un byte de la columna 6 y otro de la
  7 salen en su frame). En el PC hace lo mismo `build/t712b/c/comparar.py` (más los tramos de la columna 7; está en build/, no en el
  repo).

## 7. Compilar, subir y ejecutar

**Compilar** (VitaSDK en `~/vitasdk`, instalado con vdpm; el preset pone `VITASDK=$HOME/vitasdk`):

```
export VITASDK=$HOME/vitasdk PATH=$HOME/vitasdk/bin:$PATH
cd port
cmake --preset vita && cmake --build --preset vita      # → build/port-vita/src/vita/scon4-banco.vpk
cmake --preset vita-o3 && cmake --build --preset vita-o3  # -O3 Thumb-2 (TITLEID SCON40002)
cmake --preset vita-arm && cmake --build --preset vita-arm  # -O2 en modo ARM (TITLEID SCON40003)
```

| Preset | Opciones | TITLEID / nombre | Variante |
|---|---|---|---|
| `vita` | `-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -mthumb -O2 -DNDEBUG`, `SCON4_GMEM_BASE=ON`, sin SDL | SCON40001, «SCON4 banco o2t» | `o2t` |
| `vita-o3` | igual con `-O3` | SCON40002 | `o3t` |
| `vita-arm` | igual con `-marm` | SCON40003 | `o2a` |

- El build preset solo construye `scon4-banco.vpk-vpk`: las pruebas de Linux (`test_*`, `scon4-core`) ni se compilan. El ELF sin
  quitar símbolos (para leer volcados) queda en `build/port-vita/src/vita/scon4-banco`.
- `-rdynamic` no existe en arm-vita-eabi: `port/src/vita/CMakeLists.txt` lo quita de `scon4_gen`. Sin él (y sin `dladdr`), los
  avisos de UNIMPL dan la dirección del host y no el nombre de quien llama. `port/src/vita/compat/` pone `dlfcn.h` (Dl_info/dladdr)
  y `execinfo.h` delante de los de VitaSDK.
- debugScreen (el texto en pantalla) se compila desde `$VITASDK/share/gcc-arm-vita-eabi/samples/common/` sin copiarlo al repo
  (vitasdk/samples, CC0; su `debugScreenFont.c` es de PSPSDK, BSD). Si algún día se distribuye un .vpk, hay que incluir ese aviso.
- **En Linux** (para probar el banco o validar el modo de la Vita): `cmake --build ../build/port-linux-gcc-base --target scon4-banco`
  (está fuera de «all») y `scon4-banco DIR -e N`.

**Subir** (FTP de VitaShell: en la Vita, VitaShell → SELECT; puerto 1337). Los datos van a `ux0:data/scon4/` y el .vpk a cualquier
sitio (por ejemplo `ux0:data/`), y se instala en VitaShell (ponerse encima → X → instalar). Con `curl` desde el PC:

```
F=ftp://IP_DE_LA_VITA:1337
curl -sS --ftp-create-dirs -T env.txt "$F/ux0:/data/scon4/env.txt"     # igual con escenarios.txt, esc/*.tsv, ref/*.frames y la ISO
curl -sS -T scon4-banco-o2t.vpk "$F/ux0:/data/scon4-banco-o2t.vpk"
curl -sS "$F/ux0:/data/scon4/res/"                                     # listar; bajar con curl -sS -o … "$F/ux0:/data/scon4/res/X"
```

(El guion del tramo está en `build/t712b/orq/subir_vita.sh`.) **Traer de vuelta** `ux0:data/scon4/res/` entera y, si la
aplicación cayó, el volcado (§10).

## 8. Validar el modo de la Vita en el PC

| Preset | Qué reproduce | Notas |
|---|---|---|
| `linux-gcc-base` | x86-64 con `SCON4_GMEM_BASE=ON` (PIE: la RAM queda por encima de 4 GB) | caza punteros del host truncados a 32 bits y la traducción de `gmem_pilas` |
| `linux-gcc-i686` | 32 bits (`-m32 -msse2 -mfpmath=sse -DPPCFP_FMA_SOFT=1`), base variable, `coro_i386.S`, sin SDL3 (no hay lib32-sdl3) | punteros de 4 bytes y `size_t` de 32 como la Vita, y la fma soft (la `fma` de glibc i386 no ve el MXCSR.FTZ). Necesita lib32-glibc y lib32-gcc-libs. Unas 3 veces más lento que x86-64 |

```
cd port && cmake --preset linux-gcc-base && cmake --build ../build/port-linux-gcc-base -j8   # o linux-gcc-i686
cd ../build/port-linux-gcc-base && ctest -j4                                                 # 73/73 (i686: 67/67, sin las de SDL3)
BIN_SIN=build/port-linux-gcc-base/scon4-core tools/verify/lockstep.sh --variantes sin0 ESCENARIO…
```

Al cerrar T7.12b: identidad 75/75 IGUAL byte a byte frente a T5.80; base 74/75 (el que falta, sg4_modo_4p_coop, solo en la columna
7 y por una causa previa: un local sin iniciar, ADR 006); i686 42/42 IGUAL (faltan 33 por tiempo). Más en verificacion.md, «Hecho en
T7.12b».

## 9. Lo medido en la Vita real (07/11/26)

Vita del usuario, HENkaku Ensō, CPU a 444 MHz, `vpk` o2t salvo donde se dice. Tiempos en ms por frame lógico (pase T).

**1 contra 1** (pase 2: chr_vs_kak_nej T 6000; 142,4 s, 5995 muestras):

| Escena | n | media | p50 | p95 | p99 | máx | > 16,683 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 0 (arranque) | 72 | 5,26 | 0,47 | 13,88 | 42,28 | 187,40 | 4,2 % |
| 3 (menús) | 435 | 17,72 | 17,54 | 17,97 | 28,69 | 409,51 | 71,3 % |
| 5 (selección) | 1438 | 15,53 | 20,23 | 24,08 | 24,73 | 161,09 | 57,9 % |
| **6 (combate)** | 4050 | 27,07 | **28,70** | 31,55 | 33,17 | 146,74 | 95,2 % |

**Variantes de compilación** (mismo pase, combate):

| Variante | p50 | p95 | p99 | total |
|---|---:|---:|---:|---:|
| o2t (-O2 Thumb-2) | 28,70 | 31,55 | 33,17 | 142,4 s |
| o2a (-O2 ARM) | 28,20 | 30,99 | 32,57 | 139,6 s |
| o3t (-O3 Thumb-2) | **27,09** | 29,79 | 31,54 | 134,3 s |

-O3 gana un 5-6 % y el modo ARM un 2 %: ninguna cambia el veredicto.

**4 jugadores** (pase 3: modo_4p_4p T 8000; 455,4 s):

| Escena | n | p50 | p95 | p99 | máx |
|---|---:|---:|---:|---:|---:|
| 5 (selección) | 1616 | 36,65 | 60,54 | 61,15 | 161,04 |
| **6 (combate)** | 5361 | **77,98** | 82,58 | 84,79 | 170,99 |

**Frente al PC** (5800X3D, `-O2`, el mismo banco): combate 1v1 p50 0,79 ms → la Vita es **≈ 36×** más lenta; 4 jugadores 2,11 ms →
**≈ 37×**. Dentro del 30-60× que estimaba la ADR 005.

**Lo que dice:**
- Presupuesto a 59,94 Hz: **16,68 ms**. Solo la simulación, sin imagen ni sonido, ya se pasa: en 1v1 falta ≈ 1,7× en p50 y ≈ 2× en
  p99; con 4 jugadores, ≈ 4,7× en p50. Es decir, **hay que optimizar unas 2× (1v1) y unas 5× (4 jugadores) la simulación**, y
  luego dejar sitio a la imagen (vitaGL) y al sonido.
- **Los menús cuestan ≈ 17,5 ms por frame, constantes** (escena 3, en todos los pases): huele a un coste fijo por frame que no es
  la simulación de combate. Lo primero que mirar al optimizar.
- Dónde se va el tiempo (perf en el PC; en la Vita no hay perfilador): en i686, `PPC_FMADDS` 43 %, `ppcfp_fma_soft` ~11 %,
  `HSD_MtxScaledAdd` 8 %, `PSMTXConcat` 8 %, `PPC_FMSUBS` 6 %, `PSMTXInvXpose` 5 %, `gfn_host_of` 1,4 %; en x86-64,
  `PSMTXConcat` 39 % y `PSMTXInvXpose` 10 %. El juego hace ~100 000 `PPC_FMADDS` por frame en 1v1 y ~305 000 con 4 jugadores. Por
  orden: la fma soft en 32 bits, las matrices (`PSMTXConcat`, `PSMTXInvXpose`) y la búsqueda de `gfn_host_of` en cada `GFNCALL`.

**Lockstep en el aparato** (pase 1: chr_vs_kak_nej L 3000, heap 1; vpk con el hilo «scon4-juego», 850 s):
- **2996/2996 filas: columnas 1-6 IGUALES**. La columna 7 (montón) difiere solo en los frames **2627-2996** (370 filas): la
  diferencia de ARM (DAZ), **aceptada** por el usuario con la condición de que las columnas 1-6 salgan iguales (decisión del
  07/11/26). En Vita3K la 7 difería ya desde el frame 256: el A9 real se parece más a Gekko que el emulador.
- Antes del arreglo de las pilas, el mismo pase llegó al frame 2289 con las columnas 1-7 iguales.
- Los pases T (2, 3 y las variantes, ~13 min) y el pase 1 completo (14 min) sin caídas.

## 10. Leer una caída (psp2dmp)

Cuando una aplicación cae, la Vita guarda un volcado `ux0:data/psp2core-<…>-eboot.bin.psp2dmp` (un ELF core comprimido con gzip,
con notas MODULE_INFO, THREAD_INFO y THREAD_REG_INFO de SceCoredump). Se baja por FTP y se lee contra el ELF **con símbolos** de la
misma build (`build/port-vita/src/vita/scon4-banco`): stop reason, PC, LR, SP y los registros de cada hilo parado, el módulo y el
segmento en que cae cada dirección, y `arm-vita-eabi-addr2line` del PC, del LR y de las direcciones de código que haya en la pila.

En el tramo se escribió un lector propio, `build/t712b/orq/herr/leer_core.py CORE ELF` (Python 3 con pyelftools; está en build/,
no es una herramienta del repo). El formato de las notas se sacó leyendo vita-parse-core (Python 2), que no se copió. Lo que
salió:

| Caída | Qué decía el volcado | Causa | Arreglo |
|---|---|---|---|
| crash1 (15:03) | stop 0x10006 en `sceIoWrite`, SP en la pila de una corrutina (`__gmem_ram`) | el kernel comprueba el SP en las llamadas al sistema | trampolín (§4) |
| crash2 (15:29) | aserto de `GADDR` en initialize.c:221 | la Vita reubica el módulo (+0x100000 los datos) y las variables del DOL eran absolutas | `gen/dolsyms.S` relativo (§2) |
| crash3 (16:11, frame 2290 del pase 1, ~10 min) | stop 0x10006 con el PC en `padr_hook` (código de usuario), SP en una corrutina | el kernel comprueba el SP también en entradas asíncronas | pilas dentro de la pila del hilo (§3) |
| al salir con START (tras el pase 1) | data abort en el hilo principal dentro de `scon4_trampolin` | finalizadores de la libc con el trampolín activo y su zona en la pila ya liberada | `plat_salir` en toda salida (§4); comprobado en la Vita real el 07/11/26 18:10 (START en el menú: sale limpio, sin volcado nuevo) |

## 11. Vita3K, aislado y sin ventana

Vita3K (el emulador del sistema, `vita3k-git`) sirve para la prueba funcional antes de subir nada: instala el .vpk, arranca la ISO,
corre el juego, escribe todos los ficheros y da el mismo informe de UNIMPL que el PC.

- **Siempre con el envoltorio aislado** `build/t712b/c/vita3k.sh [ARGUMENTOS…]` (en build/): `env -i` sin `WAYLAND_DISPLAY` ni
  `DISPLAY` y con un `XDG_RUNTIME_DIR` propio y vacío (no puede conectar con el compositor: ninguna ventana), SDL y Qt en
  `offscreen`, Vulkan sin superficie, `HOME`, `XDG_*` y pref-path propios con su `config.yml` (sin Discord ni actualizaciones),
  `-w` para no reescribirlo. Instalar y ejecutar: pasarle el `.vpk` con `--frontend sdl --app-args "-e, N"` (`-r TITLEID` valida
  contra el pref-path por defecto antes de leer `-c`). Un primer `vita3k --help` sin aislar vació el `~/.cache/Vita3K/vita3k.log`
  del usuario.
- **En qué NO se parece a la Vita real:**
  - **No comprueba el SP** contra la pila del hilo: las caídas crash1 y crash3 no salen en Vita3K.
  - **No reubica el módulo** como el aparato: crash2 tampoco sale.
  - **La coma flotante no es la del A9:** la columna 7 difiere desde el frame 256 (en el aparato, desde el 2627); el FPSCR de serie
    es 0x03000010 (en el aparato, 0x03000000).
  - **Los tiempos no valen** (JIT sobre x86): el combate de 4 jugadores sale a 12,4 ms en Vita3K y a 78 ms en el aparato. La fma
    soft tarda 2,4 s en Vita3K y 12,7 s en el A9.
  - **Ficheros:** no trunca al abrir con «w» (el banco borra sus salidas antes de cada pase) y guarda en un búfer del host lo
    escrito por un descriptor (la comparación del final del pase L vio 2935 de 2996 filas aunque el fichero acaba completo).
  - **Cae al salir** cuando el proceso termina desde el hilo secundario (SIGSEGV del emulador, también con `plat_salir`): fallo de
    Vita3K, no del banco; los resultados ya están escritos.

## 12. Trampas encontradas (lecciones)

1. **Una libm de sistema puede no tener fma de verdad:** la de newlib en ARMv7 sin VFPv4 es `vmla.f64` (dos redondeos), sin aviso.
   Desensamblar la libm antes de fiarse.
2. **La Vita reubica el módulo:** nada de símbolos absolutos para lo que vive en el binario; `vita-elf-create` no reubica
   referencias a `SHN_ABS`. Comprobar con `check_dolsyms.py` (`NM=arm-vita-eabi-nm`) y con la autoprueba del banco.
3. **El kernel mata la aplicación si el SP no está en la pila registrada del hilo**, en llamadas al sistema y en entradas
   asíncronas: las pilas de las corrutinas tienen que vivir dentro de la pila de un hilo creado con pila grande. Un trampolín
   en las importaciones no basta.
4. **`plat_salir` en toda salida**, nunca `sceKernelExitProcess` a secas (finalizadores de la libc en el hilo principal).
5. **La Vita arranca con FPSCR.DN = 1:** ponerlo a 0 para la semántica de NaN de Gekko (lo hace `coro_ftz`).
6. **`vita-elf-create` admite dos segmentos LOAD como mucho:** nada alineado a más de 4 KiB en `.data`/`.bss`.
7. **`-rdynamic` no existe** en arm-vita-eabi, ni `dladdr`: UNIMPL sin nombres.
8. **La newlib de VitaSDK no tiene `%zu`** en `printf` (sale «zu filas …»): `%u`/`%lu` con cast.
9. **En la Vita un puntero del host tomado por dirección de consola no aborta** (la RAM cae dentro de la ventana): validar antes con
   `linux-gcc-base` y `linux-gcc-i686`.
10. **Prototipo con el tipo de retorno equivocado** (`f32` declarado `void`, `fn_80067444`): inocuo en x86-64 y en ARM hard-float,
    pero en i386 llena la pila del x87 y todo float sale NaN; lo encontró i686, no la Vita.
11. **Vita3K no es referencia de la Vita real** en SP, reubicación, coma flotante ni tiempos; y se lanza siempre aislado.
12. **Mantener despierta la Vita** en pases largos (`sceKernelPowerTick`), o el reposo automático los corta.
13. **El pase de lockstep no mide la velocidad** (el hash del montón por frame lo domina): medir con el pase T.

## 13. Pendiente (ver la ADR 006)

- Optimizar la simulación para la Vita: la fma soft en 32 bits, `PSMTXConcat`/`PSMTXInvXpose`, `gfn_host_of` y el coste fijo de
  ≈ 17,5 ms por frame de los menús.
- `%zu` en entrada.c, anclada.c y guestmem.c.
- UNIMPL sin nombres en la Vita.
- `gos_host_call` pide 8 MiB de pila (`GOS_HOST_PILA`) y la zona del host del hilo de la Vita tiene 256 KiB: hay que resolverlo
  antes de llevar a la Vita el camino con imagen (el banco no lo usa).
- Vita3K cae al salir desde el hilo secundario (fallo del emulador).
- El port de la Vita en sí (objetivo 3, ADR 005): backend de imagen sobre vitaGL, sonido, menú de opciones propio.
