<!-- RKO (26/09/26 10:10) -->
# ADR 003 — Memoria de consola en el port: `include/guest/gmem.h` (T4.1)

## Decisión
El mismo C del juego compila con MWCC (DOL matching) y con GCC en C (port x86-64) a través de tres cabeceras
mínimas:
- `include/guest/gtypes.h`: s8…u64 y f32/f64. En MWCC son los tipos del SDK; en GCC se construyen sobre `<stdint.h>`
  y usan la misma guarda que `dolphin/types.h`.
- `include/guest/gmem.h`:
  - `DISC_STRUCT` = `scalar_storage_order("big-endian")` en GCC (vacío en MWCC).
  - `DISC_PTR(T)` = `u32` en PC (`T*` en MWCC).
  - `DP(T, v)`, `GADDR(p)` y `DP_SET(lhs, p)` convierten entre dirección de consola y puntero del host. En PC
    comprueban la ventana 0x80000000–0x82000000 (y el alias 0xC0000000–0xC1800000); fuera de ella llaman a
    `gmem_fault` → abort.
  - `SCON4()`: constante en los DOL (`VERSION_SG4JDA`) y `gmem_scon4` en PC (se fija en T4.2 al cargar el DOL).
  - `GMEM_ASSERT_SIZE(T, n)`.
- La RAM de consola se mapea en identidad (T4.2): una dirección de consola es también un puntero del host válido.
  Solo cambian el ancho de los punteros guardados en estructuras y el orden de bytes.

## Verificado (`tools/check.sh`)
1. `gcc -fsyntax-only` en modo port para cada TU de `src/game`, `src/scon4` y `tests/guest`.
2. Aviso de `long` desnudo en el código de juego (mide 32 bits en consola y 64 en x86-64).
3. `gmem_host_test` con ASan+UBSan: lectura BE, DP/GADDR, NULL y aborto fuera de la ventana (en un proceso hijo).
4. MWCC GC/1.3.2 frente a GCC 16:
   - la instancia inicializada `gmem_sample` sale **byte a byte idéntica** en los dos compiladores (relleno, float,
     double, array, puntero de consola, estructura anidada y **bitfields**);
   - las funciones escritas con macros generan **el mismo código** que sin ellas, en G4NJDA y en SG4JDA.

## Hallazgos
- Los bitfields coinciden entre MWCC y GCC con SSO big-endian, incluido el empaquetado sin alinear a 4 detrás
  de un array de u16 (offset 0x2E).
- GCC **no avisa** si una estructura anidada no lleva `DISC_STRUCT` (se queda en little-endian dentro de una BE).
  Solo lo detecta la comparación de bytes con MWCC (comprobado mutando `SampleVec`). Regla: cada estructura de juego
  nueva con datos de consola añade una muestra inicializada a los tests de layout (se generalizará en T4.3 con
  `gen_guest.py`).
- `scalar_storage_order` no existe en C++: las TU que en el DOL son C++ (nombres mangled) se compilan como C en el port.
  Por eso el código de juego se escribe en el subconjunto común de C y C++ (plan, riesgo 2).
- No se puede tomar la dirección de un escalar de una `DISC_STRUCT` (`&s->hp`).

## T4.2: mapeo real (`port/src/guestmem.c`)
- Un memfd de 32 MiB mapeado con `MAP_FIXED_NOREPLACE` en 0x80000000 (MEM1 + pilas de corrutina) y sus primeros
  24 MiB en 0xC0000000 (alias sin caché que comparte páginas: comprobado en `test_dolload`).
- **ASan es incompatible**: su shadow bajo ocupa 0x7FFF8000–0x8FFF6FFF y el mapeo falla con EEXIST (comprobado).
  El preset de depuración del port pasa a ser **UBSan + asertos de ventana de gmem.h**; ASan solo vale para tests
  del host que no mapean la RAM (`gmem_host_test`). Cambio respecto al plan (`linux-gcc-asan` → `linux-gcc-ubsan`).

## T4.3: símbolos del DOL en el port (`tools/gen_guest.py`)
- **Variables:** `dolsyms.ld` define cada variable del DOL con `PROVIDE(n = ABSOLUTE(0x8…))`. En C basta con
  `extern T n;`, sin definirla: el valor inicial viene del DOL cargado. `tools/check_dolsyms.py` (ctest) falla si una
  TU del port la define, porque entonces PROVIDE cede y la variable viviría en memoria del host.
- **Enlace:** en un **PIE**, ld suma la base de carga incluso a los símbolos absolutos (visto: 0x55…+0x80276FB8).
  Sin PIE en modelo small, `arr[i]` usa desplazamientos R_X86_64_32S, que no llegan a 0x80000000.
  Lo que funciona: **todo el port con `-fPIC` y el ejecutable con `-no-pie`**; los externos van por la GOT y la GOT
  guarda el valor absoluto. El modelo `large` sin PIE también funciona, pero con código más lento.
- **Funciones:** cada función del DOL tiene un stub UNIMPL débil en la sección `gunimpl_stubs`. La versión portada
  (fuerte) lo sustituye al enlazar, y `gfn_is_unimpl` mira si el puntero sigue en esa sección.
  - Modo por `SCON4_UNIMPL`: `strict` (por defecto) aborta con nombre, dirección y traza; `tolerant` devuelve 0, cuenta
    llamadas y deja un informe en `$SCON4_UNIMPL_REPORT` (métrica «UNIMPL alcanzados» de F5).
  - Los stubs usan firma K&R `()`, así que el port compila en `-std=gnu11`: en C23, el valor por defecto de GCC 16,
    `()` significa `(void)`.
- **Nombres:**
  - Los que no son identificadores C pasan a `gsym_<ADDR>`.
  - Los static y los duplicados llevan el sufijo `_<ADDR>`.
  - Los que chocan con libc/libm/libgcc (memcpy, sin, sprintf… 49), `main` o nombres reservados (`__x`, `_X`) llevan
    el prefijo `guest_`: el código portado usa la libc del host para esas funciones.
- Pendiente para F5: generar muestras de layout por estructura del juego (la lección de T4.1) cuando existan
  `include/game/*.h`. La tabla se genera con `symbols.txt` de G4NJDA: SG4JDA comparte layout salvo la cueva EXI2,
  que en el port se implementa como C con `if (SCON4())`.

Nota (T4.7): el ejemplo de `test_guestfn` («HSD_Rand portada» sobre `last_rnd`) solo ilustra el enlace; la semilla
real de HSD_Rand es 0x80276EF8 (`*(0x80276F00)`), no `last_rnd` (ver docs/oracles.md).

<!-- RKO (07/11/26 18:17) — T7.12b: la base variable (la Vita) y la ventana de pilas -->
## T7.12b: base variable (`SCON4_GMEM_BASE`) y ventana de pilas
El mapeo en identidad sigue siendo el modo por defecto en Linux. Para la Vita (ADR 005), que no puede mapear nada en
0x80000000, hay un segundo modo; detalle de uso en `docs/f7/vita.md` §2-§3.
- **Opción de CMake `SCON4_GMEM_BASE`** (OFF por defecto; ON en los presets `linux-gcc-base`, `linux-gcc-i686` y `vita*`) → define
  `GMEM_BASE_VARIABLE=1` para todo y llama a `tools/gen_guest.py --base-variable`. Sin ella, todo sale como antes (dolsyms.ld byte
  a byte igual y los DOL sin cambios: las macros nuevas solo están en la rama GCC de `gmem.h`).
- **La RAM de consola es un array del binario**, `unsigned char __gmem_ram[0x02000000]` en `.bss`, alineado a 4 KiB (más saca la
  `.bss` a otro segmento LOAD y `vita-elf-create` falla). Lo define `gen/dolsyms.S`. Sin memfd ni alias mapeado: `DP` y `gmem_host`
  pliegan 0xC0000000 sobre MEM1. `gmem_init` no mapea nada (tras un `gmem_shutdown`, pone MEM1 a cero).
- **Una dirección de consola ya no es un puntero del host:**
  - `DP(T, v)` = `__gmem_ram + (v & 0x01FFFFFF)` tras el aserto de ventana;
  - `GADDR(p)` = `0x80000000 + (p − __gmem_ram)` con aserto de que `p` está en la RAM;
  - `GP_RAW`/`GA_RAW`: **biyección exacta de 32 bits** (el juego guarda en punteros enteros y floats: el bytecode de HSD apila
    floats con `GP_RAW`), sin plegar el alias; los valores < 0x10000 («NULL + desplazamiento») van y vuelven tal cual;
  - `GADDR` y `GA_RAW` aceptan también enteros (campos `DISC_PTR`), con `__builtin_classify_type`;
  - nuevos: `GMEM_HOST_BASE`, `gmem_es_ram(p)` y `gmem_guest(const void*)` (en los dos modos).
- **Variables del DOL relativas a su sección:** `gen/dolsyms.S` define cada una como `.weak n` + `.set n, __gmem_ram + off`. Un
  `PROVIDE(n = __gmem_ram + off)` del `dolsyms.ld` sale absoluto (`SHN_ABS`): x86-64 en PIE lo reubica, pero `vita-elf-create` no,
  y la Vita real carga el módulo en otra dirección (el juego leía basura). `tools/check_dolsyms.py` comprueba en este modo que
  cada variable vale `__gmem_ram + off` y no es absoluta (`NM=arm-vita-eabi-nm` para la Vita). Ya no hace falta `-fPIC`/`-no-pie`:
  en `linux-gcc-base` el binario es PIE y la RAM queda por encima de 4 GB, así que cualquier puntero del host truncado revienta.
- **Ventana de pilas aparte (`gmem_pilas`):** las direcciones [0x81800000, 0x82000000) (las pilas de las corrutinas del SO del
  port) se traducen a un bloque de 8 MiB que fija la plataforma con `gmem_fijar_pilas(p)` antes de `gmem_init`. En la Vita es la
  parte baja de la pila real del hilo del juego, porque su kernel mata la aplicación si el SP no está en la pila registrada del hilo
  (también en entradas asíncronas); en Linux, si nadie lo fija, sale del montón (así el lockstep valida la traducción); en
  identidad, `gmem_fijar_pilas` no hace nada. Las últimas 8 MiB de `__gmem_ram` quedan sin usar. Sin páginas de guarda en la Vita
  (no hay `mprotect`).
- **Verificado:** `linux-gcc-base` 74/75 escenarios IGUAL a T5.80 (sg4_modo_4p_coop solo en la columna 7, por un local sin
  iniciar previo) y 14/14 en la revisión; `linux-gcc-i686` 42/42; GP_RAW/GA_RAW biyectivas con 16 M de valores en 64 y 32 bits;
  ctest 73/73 (i686 67/67); la Vita real, 2996/2996 con las columnas 1-6 iguales. Coste en x86-64: +1-4 %.
- **Regla nueva:** en la Vita `__gmem_ram` cae dentro de la ventana 0x80000000-0x82000000, así que allí un puntero del host tomado
  por dirección de consola no aborta. Todo cambio que afecte a punteros se valida en `linux-gcc-base` y `linux-gcc-i686`. Y un
  puntero que se pasa por varargs se lee con `va_arg(ap, void*)` (o el llamador pasa `GADDR(p)`), nunca como `u32`.

## Alternativas descartadas
- Conversión manual de endianness en cada acceso (`BE32(x)`): invasiva, rompe el matching y es fácil olvidarla.
- Port little-endian convirtiendo los datos al cargar: exige conocer el tipo de cada byte de los `.dat`/`.seq` →
  inviable antes del 100 %.
