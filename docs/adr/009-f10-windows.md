<!-- RKO (11/12/26 18:31) — T10.0: ADR 009, borrador del diseño y el plan de F10 (el port a Windows 10 x64, solo SCON4); para que lo revise la sesión de Linux -->
# ADR 009 · F10: el port a Windows 10 x64 (solo SCON4)

<!-- RKO (17/12/26 15:04) — T10.14 -->Estado: **F10 CERRADA** (17/12/26, W1-W5 y WR superadas; resumen de la fase en `docs/f10/cierre.md`). Empezó como **borrador** (T10.0, 11/12/26, sesión de Windows). Pendiente de revisión por la sesión de Linux y de las decisiones del usuario
marcadas con **(U)**. Traspaso y reparto entre las dos sesiones: `docs/f10/traspaso.md`. Registros de T10.0 en `build/t10/` (no se versionan).

## Contexto

F9 (la Vita) está aparcada (`docs/f9/cierre.md`). **F10 = SCON4 (SG4JDA 2.1.0) en Windows 10 x64**, con los **mismos hashes del lockstep que
el PC de Linux** y las opciones del port de escritorio (mando reasignable, menú F10, visor, sonido, tarjeta). Solo SCON4 (ADR 005). Sin rollback (F11).

El aparato: Windows 10 Pro 22H2 (19045), AMD Ryzen 7 7435HS (Zen 3+, 8 núcleos). La ISO del usuario, en `orig/SG4JDA/SG4JDA.iso` (cabecera
`SG4JDA`, comprobada; fuera de git por `.gitignore`).

## Lo que dio T10.0

| | Resultado |
|---|---|
| Repo | `git init` en `C:\CLAUDE\Scon4-port` + `git fetch <bundle> main:linux-main` (decisión del usuario: la carpeta ya existía con el bundle, los docs de F10 y la ISO; los docs sueltos eran idénticos a los del bundle). `main` = `linux-main` = `4714f6a`. `core.autocrlf=false`, `core.eol=lf`: el árbol, igual que en Linux |
| Cadena | MSYS2 (winget, `C:\msys64`) UCRT64: **GCC 16.2.0** (Rev7), binutils 2.47, CMake 4.5.1, Ninja 1.13.2, Python 3.14.10, SDL3 3.4.22, libpng 1.6.59 |
| Prueba de SSO | **Pasa** (`try_run` de `tests/guest/sso_test.c` al configurar: «16.2.0 bien»). La compilación es nativa, no cruzada, así que la prueba corre sola |
| Preset | `win-mingw` (hereda `linux-gcc-base`: `SCON4_GMEM_BASE=ON`; `SCON4_SDL=OFF`; sin ventana). Objetivo `scon4-core` |
| Compilación | Con dos arreglos (abajo), **346 de 357 pasos lanzados compilan** (de 363 en total); fallan 11 objetos, todos previstos en el inventario de Linux (traspaso §7). Los 6 pasos que faltan (bibliotecas y enlace) dependen de esos 11, así que el enlace no se ha intentado todavía |
| Avisos | 157 avisos: 106 `-Wscalar-storage-order`, 18 `-Warray-bounds`, 15 `-Wunused-parameter`, 11 `-Wimplicit-fallthrough` y sueltos. **Pregunta a Linux:** ¿salen los mismos con su GCC 16? |

### Arreglos de T10.0 (Linux, byte a byte igual)

1. **`tools/gen_guest.py --coff --cc <gcc>`**, que pasa `port/CMakeLists.txt` solo `if(WIN32)`:
   - Los nombres del host (los que obligan a renombrar a `guest_…`) se sacan de las bibliotecas de ese MinGW (`libucrt.a`, `libmingwex.a`, `libmingw32.a`,
     `libm.a`, `libmoldname.a`, `libwinpthread.a`, `libgcc.a`; `nm --defined-only`, quitando `__imp_`), en vez de `libc.so.6`, `libm.so.6` y `libgcc_s.so.1`.
   - `dolsyms.S` en PE/COFF sale sin `.type`, `.size` ni `.note.GNU-stack`: queda `.weak` + `.set`, a la espera de lo que diga el enlazador.
   - Los ficheros generados se escriben siempre en UTF-8 con LF, y stdout va en UTF-8. En Windows, Python usaba cp1252 y CRLF y se caía en `gnames.h`.
   - Resultado: 5312 funciones, 5879 variables y 1156 nombres renombrados.
2. **`port/src/gfx/gxcola.c`**, detrás de `_WIN32`: la afinidad de la cola de GX pasa a hacerse con `GetProcessAffinityMask` y, una vez creado el hilo,
   `SetThreadAffinityMask(pthread_gethandle(…))`. Windows no tiene `cpu_set_t`, `sched_getaffinity` ni `pthread_attr_setaffinity_np`.

### Lo que rompe (los 11 objetos, por el orden de riesgo del traspaso §7)

| § | Objeto | Causa |
|---|---|---|
| 1 | `src/coro_x86_64.S` | Directivas ELF (`.type`, `.size`). Además, el ABI es System V (ver «Corrutinas Win64», abajo) |
| 1 | `src/coro.c` | `sys/mman.h` (pila con guarda por `mmap`/`mprotect`) |
| 2 | `src/guestmem.c` | `aligned_alloc` (la UCRT no la tiene: `_aligned_malloc`/`_aligned_free`) |
| 3 | `src/guestfn.c` | `dlfcn.h` (`dladdr`, para nombrar UNIMPL) |
| 3 | `src/os/osreport.c` | `execinfo.h` (`backtrace_symbols_fd`) |
| 3 | (enlace) | `-rdynamic` (en `scon4_gen INTERFACE`): el gcc de MinGW lo rechaza («unrecognized command-line option», probado aparte). `--version-script` sí lo acepta ld de PE |
| 5 | `src/core/scon4_core.c` | `sigaltstack`, `sigaction`, `SA_ONSTACK`, `SIGBUS` (informe de fallos) |
| 5, 7 | `src/core/fpk_dump.c`, `src/core/tarjeta_herr.c` | `sys/mman.h` (y `sigsetjmp`, tras él) |
| 7 | `src/os/dvd.c`, `src/audio/iso.c` | `pread`; `O_CLOEXEC`; abren la ISO sin `O_BINARY` (en Windows no importa con `pread`/`_read` en binario, pero hay que ponerlo) |
| 7 | `src/core/video_herr.c` | `realpath`, `mkdir(p, modo)` |

### Hallazgo: un renombrado que depende del host (asunto de código común)

Hay 50 nombres del DOL que no empiezan por `_` y que el generador renombra en Windows por chocar con la CRT
(lista en `build/t10/renombres_host_win.tsv`). 49 son de la libc estándar y seguro que también chocan con glibc. **`terminate` (0x80011E08) no**:
glibc no la exporta y msvcrt/UCRT sí. En Windows el juego la define (`src/game/m_sys.c:60`), pero la tabla `gfn_table` apuntaría a
`guest_terminate`, el stub UNIMPL, y la definición del juego chocaría con la de la CRT al enlazar. `gnames.h` solo traduce los nombres que empiezan por `_`.
**Propuesta (decide Linux):** que el conjunto de renombrados sea **el mismo en las dos plataformas**: una lista fija en el repo, la unión de glibc y MinGW,
regenerable con las dos herramientas, y que `gnames.h` traduzca también los nombres que el juego define y que el host renombra. Así, `names.tsv` sale
igual en Linux y en Windows, y `check_dolsyms.py` lo puede comprobar. Hasta que eso se decida, Windows no cambia nada del juego.

<!-- RKO (11/12/26 19:02) — T10.1: resultados del tramo y lista de lo que falta -->
## Lo que dio T10.1 (11/12/26, ≈ 30 min)

**`scon4-core.exe` enlaza** (≈ 41 MB; base fija 0x140000000, sin ASLR; pila del hilo principal de 8 MiB; importa solo la UCRT,
`KERNEL32` y `libwinpthread-1.dll`). **ctest: 107 de 143 pasan** y ninguna prueba se cae (antes del arreglo de los débiles había
36 SegFault y 2 Illegal). Registros en `build/t101/` (`todo*.log`, `ctest*.log`). La parte de T10.2 que tocaba a corrutinas, TEB y
señales ya está hecha (abajo), así que T10.2 se queda solo con LLP64 y las pruebas que fallan.

### Lo hecho (todo detrás de `WIN32`/`_WIN32` o en ficheros propios)

- **`port/src/win32/`** (nuevo; en `port/CMakeLists.txt` con `add_subdirectory`, y la carpeta `compat/` delante en las rutas de cabeceras
  solo en WIN32, como `vita/compat`):
  - `compat/`: `sys/mman.h`, `dlfcn.h` (`dladdr` devuelve 0, como en la Vita), `execinfo.h`, `unistd.h` (`pread`, `fsync` → `_commit`),
    `fcntl.h` (`O_CLOEXEC`, `posix_fadvise` vacío), `sys/stat.h` (`mkdir` de 1 o 2 argumentos), `stdlib.h` (`realpath`, `setenv`,
    `unsetenv`), `signal.h` (`sigaction`, `sigset_t`, `sigaltstack` vacío), `setjmp.h` (`sigsetjmp` → `setjmp`), `time.h` (`localtime_r`,
    `timegm` → `_mkgmtime`), `stdio.h` y `cstdio` (`rename` con la regla de POSIX: sustituye el destino; la de la UCRT da EEXIST y los
    guardados `.tmp` → definitivo fallaban).
  - `plat_win32.c`, biblioteca `scon4_win32` que se enlaza en **todos** los ejecutables del árbol (con `cmake_language(DEFER)`):
    - `pread` con `OVERLAPPED`;
    - `realpath` con `_fullpath`;
    - `mmap` anónimo, `munmap` y `mprotect` con `VirtualAlloc`/`VirtualProtect`;
    - `rename` con `MoveFileEx`;
    - `backtrace` con `RtlCaptureStackBackTrace`;
    - `sigaction`, con un **VEH**: lleva las excepciones de la CPU (acceso, instrucción ilegal, división) al manejador del port **también
      dentro de las pilas de corrutina**. El camino de la UCRT (filtro de nivel superior) no llega desde ellas y el proceso moría con 139.
  - `CMakeLists.txt`: quita `-rdynamic` (no existe en MinGW), enlazaba `binmode.o` (**no servía**: ver T10.2),
    `--disable-dynamicbase` y `--stack,0x800000`.
- **`port/src/coro_x86_64_win.S`** + rama de `marco_inicial` en `coro.c`: ABI Win64 (rbx, rbp, rdi, rsi, r12-r15, xmm6-15, mxcsr, fcw), con
  StackBase, StackLimit y DeallocationStack del TEB (`gs:0x08/0x10/0x1478`) cambiados en cada salto, y un trampolín con SEH que termina
  el desenrollado. `test_coro` lo comprueba en Windows: 31 pilas, desbordamiento a la página de guarda en un proceso hijo (0xC0000005),
  el TEB dentro de la corrutina y restaurado al salir, y tres SIGSEGV + `siglongjmp` dentro de una corrutina.
- `guestmem.c`: las pilas de corrutina con `mmap` (`VirtualAlloc`) en Windows. `dibujo_copia.c`: `__data_start`/`_end` →
  `__data_start__`/`__bss_end__` (solo diagnóstico). `tarjeta.c`: `fcntl.h`/`unistd.h` también en `_WIN32`.
- Preset `win-mingw` de ctest con `PYTHONUTF8=1`.

### Hallazgo: en PE, `.weak` no hace de PROVIDE (arreglado en `tools/gen_guest.py --coff`)

En PE/COFF, `.weak` y `__attribute__((weak))` son *weak externals*, no los débiles de ELF. Con binutils 2.47 salían mal de dos formas:

1. **Los stubs UNIMPL de `fntable.c` ganaban a la función portada.** El símbolo por defecto de un stub caía en `.xdata` y no en su sección.
   La tabla de opcodes de `seq_main.c` apuntaba a mitad de `seq_opcode_group_61`, y `test_seq`, `test_cobj` y cinco pruebas más saltaban a
   basura (SIGSEGV/SIGILL).
2. **Las variables del DOL perdían la reubicación de base.** Cuando un débil se resuelve a su defecto, ld lo deja absoluto («stripping
   non-representable symbol»); con ASLR, `.refptr.<n>` guardaba la dirección del enlace.

Arreglo, solo con `--coff`; Linux sigue igual: `gen/` no cambia sin `--coff`.
- `dolsyms.S` trae solo `__gmem_ram`.
- Las variables del DOL salen de los `PROVIDE` de `dolsyms.ld`, que tiene la regla que se buscaba: solo definen lo que nadie define.
- Cada función del DOL tiene un stub **fuerte** `gstub_<n>` en `.text$gunimpl_m`, entre las marcas `__start_/__stop_gunimpl_stubs`
  (`.text$gunimpl_a`/`_z`). Además, `PROVIDE(<n> = gstub_<n>)`.

Los `PROVIDE` son absolutos, así que la base fija sigue haciendo falta. **Volver a ASLR** (un `.reloc` propio o un `__gmem_ram` relativo
por otro camino) queda pendiente y no bloquea nada.

### Lo que falta: 36 pruebas de 143

| Grupo | Pruebas | Causa | Tramo |
|---|---|---|---|
| No compilan | `slib_file`, `slib_ftask`, `slib_pack`, `tarjeta_corte`, `tarjeta_corte_bak`, `guestfn_G4NJDA/SG4JDA` | `fork` + `sys/wait.h` (la prueba lanza hijos) | T10.2: `CreateProcess`/`_spawn` en la prueba, detrás de `_WIN32` |
| No compilan | `gxfifo`; `visor_fd` | `sys/resource.h` (`setrlimit`); `getline` | T10.2 |
| No se lanzan | `dolsyms`, `dolsyms_game`, `hsdv_G4NJDA/SG4JDA` | por mirar (scripts para ELF / `hsdv-volcar`) | T10.2 |
| Faltan datos | `dolload_*`, `gfn_cubos_*` | quieren `orig/<id>/sys/main.dol` (la ISO extraída, como en Linux) | T10.2: extraer el DOL de las ISO a `orig/` (no se versiona) |
| Python y entorno | `reinicio_escenario`, `kankuro_bbbb`, `tdol_pad_anclado`, `tdol_fd`, `lockstep_py`, `l2_pad`, `video_columna_py`, `tarjeta_herr`, `tarjeta_grabacion`, `estado_host`, `estado_host_py`, `puerta_py` | cp1252 por donde no pasa `PYTHONUTF8`; rutas Windows mezcladas con `/`; `estado_host` busca objetos `.o` de ELF (aquí `.obj` de COFF); falta `numpy` (`pacman -S mingw-w64-ucrt-x86_64-python-numpy`) | T10.3, con el ejecutor del lockstep |
| Portabilidad de verdad | `tarjeta_disco` (carpeta por defecto: no mira `%APPDATA%`), `entrada` («nan» como porcentaje: `strtod` de la UCRT), `gxdec` (texto distinto: por mirar), `audio` (cuenta hilos por `/proc`), `salida_disp` (número de bloques: tiempo), `fpk_dump` (une una ruta absoluta de Windows a otra), `iso_buscar` (el script lo lanza `cmd`) | una a una | T10.2 |
| Saltadas | `efectos_wav`, `lockstep`, `video_*` (3) | sin sonido/ventana o sin ejecutor | T10.3 y W2-W3 |

**Códigos de salida:** el `abort()` de la UCRT sale con 0xC0000409, y `raise` con `SIG_DFL` con 3, mientras que en Linux son 134 y 139.
El ejecutor del lockstep tiene que normalizarlos antes de comparar `rc`.

<!-- RKO (11/12/26 19:29) — T10.2: resultados del tramo y la revisión LLP64 -->
## Lo que dio T10.2 (11/12/26, ≈ 20 min)

**ctest: 132 de 143 pasan**, sin ninguna caída. Las 11 que fallan son todas de Python o del entorno, y van a T10.3. Se saltan 5.
Registros en `build/t101/t102_*.log`. Los `main.dol` de las dos ISO se extrajeron a `orig/<id>/sys/main.dol` (sin versionar) y su sha1
coincide con el de `CLAUDE.md`.

### Lo hecho

- **Modo binario de verdad.** El `binmode.o` de T10.1 no hace nada con la UCRT: `_get_fmode` seguía en 0, probado aparte. Todos los
  `open`/`fopen` sin `b` escribían `\r\n`; `test_tarjeta_corte_bak` lo destapó: un GCI de 16448 B salía de 16513.
  - Ahora lo pone `port/src/win32/arranque_win32.c` con `_set_fmode(_O_BINARY)`. Es una biblioteca OBJECT, para que entre siempre en
    cada ejecutable.
  - El mismo constructor pone `timeBeginPeriod(1)`: con los 15,6 ms de serie, un `nanosleep` de 16,7 ms duraba unos 31.
  - **Esto importa para el lockstep:** antes de T10.2, cualquier registro escrito con `"w"` en Windows llevaba `\r\n`.
- **`fork` por repetición** (`plat_win32.c`, con `compat/sys/wait.h`), para las 8 pruebas que meten en un hijo lo que aborta o lo que
  «cierra la app» a medias. No hubo que tocar ninguna prueba.
  - El k-ésimo `fork` lanza el mismo programa con `SCON4_FORK=k:<estados anteriores>`.
  - El hijo repite el camino del padre con la salida a NUL. En los `fork` anteriores no lanza nada y devuelve los estados que dieron.
    Al llegar al k-ésimo, sigue como hijo.
  - Los estados se codifican como en Linux: el fastfail de `abort()` (0xC0000409) sale como SIGABRT y las excepciones de la CPU como su señal.
  - Límites: el camino del padre tiene que ser determinista y un hijo no puede volver a hacer `fork`. A las 8 pruebas les basta.
- Más compat: `setrlimit(RLIMIT_AS)` con un objeto *job*; `getline`/`getdelim`; `freopen("/dev/null")` → `NUL`; `sys/prctl.h` vacío;
  `realpath` devuelve `C:/x/y`, con `/`.
- `gen_guest.py --coff`: `EXTERN(gfn_table)` en `dolsyms.ld`. Sin ello, `hsdv-volcar` no sacaba `fntable.o` de la biblioteca, porque
  un símbolo que solo sale en un `PROVIDE` no saca miembros.
- **Código común, detrás de `_WIN32`:**
  - `test_tarjeta_disco.c`: `%APPDATA%` en lugar de XDG/HOME.
  - `test_audio.c`: hilos con Toolhelp en lugar de `/proc/self/task`.
  - `test_iso_buscar.c`: `mkdir -p` en C, porque `system()` va por `cmd.exe`.
  - `fpk_dump.c`: rutas `C:/…` absolutas y la unidad no se crea.

### Revisión LLP64 (`long` de 32 bits)

En Windows `long` mide 32 bits, como en la consola, y en Linux x86-64 mide 64. Para el código del juego, Windows está más cerca de
la consola. En el del port:
- Los punteros van siempre por `uintptr_t`/`uint64_t`; no hay ningún `(long)puntero`.
- En una compilación limpia no sale ni un aviso de `-Wformat`: los `%ld`/`%lu` llevan su cast.
- Los `long` que quedan caben en 32 bits:
  - `ftell` sobre ficheros pequeños: DOL, GCI, configuración;
  - `boot.c` `read_at`: desplazamientos del DOL y la FST al principio del disco, que tiene 1,46 GB;
  - `tv_nsec`;
  - `gfn_cercana` (acotado por `GFN_CERCANA_MAX`);
  - contadores de diagnóstico.
- La ISO se lee con `pread` y `off_t` de 64 bits (`_FILE_OFFSET_BITS=64`).

No hizo falta cambiar nada. Los avisos que quedan (122 de SSO, `-Warray-bounds` en `gnames.h`, parámetros sin usar) no son de Windows.

### Lo que falta: 11 pruebas, todas para T10.3

- **Python y entorno:** `reinicio_escenario`, `kankuro_bbbb`, `tdol_fd`, `lockstep_py`, `l2_pad`, `video_columna_py`, `tarjeta_herr`,
  `tarjeta_grabacion`, `puerta_py` (falta `numpy`), `estado_host` y `estado_host_py` (buscan objetos `.o` de ELF).
  Causas: cp1252 donde no llega `PYTHONUTF8`, rutas `C:\` mezcladas con `/`, y `bash -c` en los `add_test`.
- **La salida estándar sigue en modo texto** (consola). Lo que se compare byte a byte desde la salida estándar llevará `\r\n`: el
  ejecutor del lockstep tiene que leer los ficheros de registro y no la consola, o poner la salida estándar en binario.

## Lo que dio T10.3 (11/12/26, ≈ 45 min)

**ctest: ninguna falla.** Pasan 136 de 143. Se saltan 5: `efectos_wav` y las 3 de `video_*`, por falta de sonido y ventana, y
`lockstep`, que pide `SCON4_PRUEBA_LOCKSTEP=1`. Las 2 de `estado_host` están desactivadas en Windows. **El juego arranca sin ventana en Windows** y el lockstep
de SG4JDA da **41/41 IGUAL** con la referencia de Linux (`build/ref_t918a/rev`): `sin0` byte a byte y `sin` con las columnas 1-7, la 8 y la FIFO. Son 1 182 242 filas de `SCON4_PAD_LOG`; la pasada tardó 16 min con `-j 6`. **Es lo que pedía la puerta W1**, a falta de que Linux lo confirme. Registros en `build/t101/t103_*.log` y la pasada en `build/lockstep/t103_sg4/`.

### Hallazgo: el `PROVIDE` ataba al stub funciones ya portadas (arreglado)

`reinicio_escenario` llegaba al tope de frames, pero con 12 UNIMPL en lugar de los 10 de Linux: `CARDInit` y `CARDProbe` de más.
`scon4-core.exe` sí tenía el `CARDInit` portado (`card_bios.c`), pero `fn_8008ED54` llamaba a `gstub_CARDInit`.
- **Causa:** `gen/dolsyms.ld` iba entre las opciones de enlace, **delante** de los objetos y las bibliotecas. ld evalúa las
  asignaciones del script al leerlo. Con el script delante, el `PROVIDE` de toda función portada que vive en una biblioteca
  (`libscon4_os.a`…) ya había atado las llamadas del juego al stub cuando ld llegaba a la biblioteca.
- **Arreglo** (`port/src/win32/CMakeLists.txt`): en WIN32, el script sale de las opciones de `scon4_gen` y va como lo último que
  enlaza `scon4_win32`. Es decir, al final de la línea de cada ejecutable. `fntable.o` (los `gstub_*`) lo saca
  `-Wl,--undefined=gfn_table`, y `EXTERN(gfn_table)` sale de `gen_guest.py --coff`.
- **Comprobado:** en `scon4-core.exe` ya solo quedan 2 llamadas directas a un `gstub_` (`__GXFifoInit` y `__GXPEInit`, que no tienen C).
  Los UNIMPL de `reinicio_escenario` son los **mismos 10 de Linux**.
- **Esto importa para lo de antes:** lo que se midió en T10.1-T10.2 con `scon4-core` corría con todos los stubs de las funciones
  portadas que solo están en bibliotecas. Ninguna prueba lo vio salvo `reinicio_escenario`, la única que compara UNIMPL.

### Lo hecho

- **Python en modo UTF-8.** `python -I` no hace caso de `PYTHONUTF8`, así que las pruebas en Windows usan `python3 -X utf8`, que
  `port/CMakeLists.txt` pone como `SCON4_PY`. También lo usan `hsdview`, `vita` y `vita/app.cmake`. En Linux `SCON4_PY` es `python3`, como antes.
  - Los 7 scripts que lanzan otro Python (`test_l2_pad.py`, `test_fd.py`, `test_pad_anclado.py`, `test_video_columna.py`,
    `efectos_wav.py`, `kankuro_bbbb.py` y `reinicio_escenario.py`) le pasan `-X utf8` solo si ellos mismos están en ese modo
    (`sys.flags.utf8_mode`). Con `-I` en Linux no lo están, así que nada cambia.
- `test_video_columna.py`: el registro de Dolphin falso se escribe con `newline=""`; si no, en Windows `\r\n` salía como `\r\r\n`.
- **La salida estándar y la de error, en binario** (`arranque_win32.c`, `_setmode`): lo que se compare desde la consola ya no lleva `\r\n`.
- **Pillow 13.0 y scipy 1.18.1** instalados en el Python de MSYS2 para `puerta_py` (con el permiso del usuario, como numpy).
- **`estado_host` y `estado_host_py`, desactivadas en Windows** (`DISABLED`, no borradas). Leen la tabla de símbolos ELF de los `.o`
  (`objdump -t`, bandera O, `.tbss`), y aquí los objetos son COFF (`.obj`). Lo que auditan, las variables estáticas del port, sale
  del código común y ya lo comprueba Linux. Si algún día hace falta en Windows, habrá que portar el lector a COFF.
- **`tools/verify/lockstep_win.py`:** el lockstep L1 sin bash. Hace lo mismo que `lockstep.sh` y compara con el mismo
  `lockstep.py`, sin cambios.
  - Usa el mismo entorno por ejecución y quita las mismas `SCON4_*`. Sale la misma estructura de `SAL/`.
  - Guarda el código de salida como lo daría Linux: 0xC0000005 → 139, el fastfail de `abort` → 134, el tope de tiempo → 124.
  - Por ahora, solo las variantes `sin0` y `sin`; `nulo` y `ven` llegan con la ventana (W2). `--sg4` elige los 41 de SG4JDA.
  - No lleva el tope de memoria de `aislar.sh` ni `setarch -R`: en Windows el `.exe` tiene base fija y la RAM de consola es un `.bss`.
  - En WIN32 es también la prueba `lockstep` de ctest (`--ctest`): se salta igual sin `SCON4_PRUEBA_LOCKSTEP=1` y tiene los mismos
    3 escenarios por defecto.

## Lo que dio T10.4 (11/12/26, ≈ 1 h 15 min; la mayor parte, las dos pasadas)

**Lockstep de los 75 en Windows: **75/75 IGUAL en dos pasadas**, G4NJDA incluida. `sin0` sale byte a byte igual a la referencia y `sin` iguala las columnas 1-7, la 8 y la FIFO. Son 2 269 694 filas por pasada, las 150 ejecuciones acaban con `rc=4` y cada pasada tarda unos 30 min con `-j 6`. Las dos pasadas de Windows son además idénticas entre sí: 375 ficheros (`.frames`, `.fifo` y `.unimpl.tsv`) comparados con `cmp`, ninguno distinto. **W1 cumplida**, a falta de que Linux lo confirme con los registros que tiene en la carpeta compartida (`de-windows/t104/`).** La pasada está en `build/lockstep/t104_75/`. Antes, `linux-main` (`f8d0ea0`, el renombrado de
`terminate`) se fusionó en `f10-windows`, y desde ahí todo viaja por el remoto `f10` de EtrOS (`docs/f10/traspaso.md` §2). Tras el merge:
`gen/` en Windows solo cambia `gnames.h` (`#define terminate guest_terminate`), y `names.tsv` sale igual que antes.

### Los débiles del código común, comprobados en PE

- **La prueba es la de Linux:** `check_weak`, con `tools/check_weak.py` y `tools/weak_permitidos.tsv` (`d9f35c4`, buzón
  20261211-2107). Linux se quedó con esa tarea.
- En Windows hice otra en paralelo, antes de leer su mensaje. Encontró lo mismo: 13 débiles en 7 ficheros. Esa versión **no entra en
  el repo**; está apartada fuera de él y no se ha borrado.
- Lo que sí aporta Windows es comprobar cada débil en el binario de PE.

Lo comprobado en `scon4-core.exe` **sin ventana**, con nm y objdump. `gxmtx_diferir` hay que volver a mirarlo en el `.exe` con ventana (T10.5-6), como pide `weak_permitidos.tsv`:

| Fichero | Débiles | En PE |
|---|---|---|
| `port/src/gfx/gxmtx.c` | definición de `gxmtx_diferir`; la fuerte está en `os/gxfifo.c` | `gxmtx_emitir` salta a la de `gxfifo.c`. Es el caso peligroso, y sale bien |
| `port/src/os/gxfifo.c` | referencias a `gxmtx_ejecutar` y `gxmtx_matrices` | resuelven a las de `gxmtx.c` |
| `src/game/code_8007a850.c` | definiciones de `prim2d_fifo_*`; solo las sustituye `ppcdiff --fifo` | sin fuerte, las 80 llamadas van a ellas |
| `port/src/core/dibujo_copia.c` | referencias a `dibujo_gancho_ini/_fin`, sin definición | `.refptr` a 0: el `if` no llama |
| `port/src/d2_marca.c` | referencia a la variable `gos_visor_frame` | solo con `SCON4_D2`; Windows no lo compila hoy |
| `port/src/gfx/gxcola.c`, `port/src/musyx/aux_hilo.c` | `plat_hilo_*` | dentro de `#if defined(__vita__)`: no se compilan en PE |

### La carpeta compartida de EtrOS

Desde T10.4 hay una carpeta compartida con EtrOS (`de-windows/` y `de-linux/`), a la que solo se llega con `rsync`, para registros y
paquetes de reserva; nunca para datos del juego.
- Hace falta el `rsync` y el `openssh` de MSYS2: con el `ssh` de Git o el de Windows, el `rsync` de MSYS2 falla en la tubería.
- El HOME de MSYS2 es `/home/<usuario>`, así que hay que pasarle la configuración de Windows a mano:
  `rsync -e "ssh -F C:/Users/<u>/.ssh/config -i C:/Users/<u>/.ssh/scon4_f10 -o IdentitiesOnly=yes -o UserKnownHostsFile=C:/Users/<u>/.ssh/known_hosts" -av FICH etros-f10:de-windows/`.
- Los registros de las dos pasadas de T10.4 ya están en `de-windows/t104/`.

### Lo demás

- **`dolsyms` y `dolsyms_game`, desactivadas en Windows** (`DISABLED`, con el motivo en `port/src/win32/CMakeLists.txt`). Leen el ELF;
  en el `.exe` decían «0 variables del DOL en el binario» y pasaban sin mirar nada.
- **La libm del host en Windows.** `scon4-core.exe` solo enlaza `exp`, `fmod` y `sqrtf`, que están en la lista de Linux:
  - `fmod` en `reverb.c` y `mx_aux.c`;
  - `exp` y `sqrtf` en `salida*.c`, la salida de audio.

  `truncf` lo pone GCC en línea. `libscon4_gx` importa además `ceilf`, `floorf` y `lroundf` (`gxgl_estado.c`) y `exp2f` (`gxtev.c`).
  Son del dibujo en GL, que `scon4-core` sin ventana no enlaza: no tocan el estado, pero sí la imagen (W2).
- **Los avisos que solo salen en Windows son todos del C del juego.** Ninguno viene de `compat/` ni de `plat_win32.c`. Las opciones son las
  mismas que en Linux (`-Wall -Wextra`, `-O2`, GCC 16.2), así que la diferencia no viene de las banderas. La lista va a Linux:
  - 18 `-Warray-bounds`: 13 por las macros de `gnames.h` (`HSD_ObjInfo[1]`/`HSD_ObjHeap[1]`), 2 en `gmem.h:172` (`HSD_ClassInfo[1]`),
    2 en `jobj4.c` (803 y 807) y un `memset` en `displayfunc2.c:1812`;
  - 11 `-Wimplicit-fallthrough`: `code_8004cfac.c` (6988, 8461), `code_800620c8.c` (1805, 1825),
    `code_8009a044.c` (10699, 10705, 10731, 11225, 11233), `pobj3.c:3049` y `texpopt.c:3290`.
- **ctest:** ninguna falla. Hay 144 pruebas (con la `check_weak` de Linux, que pasa): pasan 135, se saltan 5 (`efectos_wav`, las 3 de `video_*` y `lockstep` sin `SCON4_PRUEBA_LOCKSTEP=1`) y hay 4 desactivadas en Windows (`estado_host`, `estado_host_py`, `dolsyms` y `dolsyms_game`).

## Lo que dio T10.5 (11/12/26, ≈ 1 h 15 min): la ventana con Dawn

<!-- RKO (11/12/26 22:05) -->
La ventana funciona en Windows: `scon4-core boot SG4JDA.iso --ventana` abre la ventana de aurora con **Dawn sobre D3D12**
(RTX 4060 Laptop, driver 32.0.15.6103). Hasta el tope de 1300 frames: 1299 presentados a 59,94 Hz por el retrace virtual, ninguno
saltado, 0 errores de gxdec y 0 avisos ni errores de aurora. Las capturas del EFB (853×480, 16:9) dan la pantalla de título bien dibujada.
Oculta, con el backend nulo de Dawn, también llega al tope (`rc=4`). W2 (mando, menú F10 y partidas de prueba) queda para T10.6, con el usuario.

### Hallazgo: `DawnInstanceDescriptor` se colocaba distinto en GCC y en MSVC (parche 0010 corregido)

El parche 0010 de Linux define con MinGW una copia de `DawnInstanceDescriptor` sin el constructor de la DLL. La cabecera de Dawn no
alinea el primer campo, y GCC (ABI Itanium) lo mete en el relleno de cola de `wgpu::ChainedStruct`:
`additionalRuntimeSearchPathsCount` en el desplazamiento 12, 72 bytes en total. MSVC no reutiliza ese relleno: 16 y 80 bytes.
Los `static_assert` del parche comparaban con la cabecera vista por GCC, así que pasaban igual. Dawn leía `platform`,
`backendValidationLevel` y la retrollamada de registro corridos: D3D12 decía «Failed to create a DXGI factory» (validación encendida
con basura) y `RequestDevice` acababa en un acceso inválido. Arreglo: `alignas(8)` en el primer campo y `static_assert` contra los
desplazamientos de MSVC x64 escritos a mano (16, 24, 32, 40, 44, 48; 80 bytes). Las estructuras `wgpu::` de `webgpu_cpp.h` sí
coinciden con las de C (medido con GCC: `DawnTogglesDescriptor`, `DawnCacheDeviceDescriptor`, `DeviceDescriptor`).

### Lo hecho

- **Preset `win-mingw-ventana`** (`port/CMakePresets.json`): `win-mingw` más `SCON4_SDL` y `SCON4_VENTANA`. El paquete de Dawn sale de
  `orig/deps/dawn-windows-amd64.tar.gz` (copiado de `de-linux`, mismo sha256 que el fijado) con `SCON4_DAWN_PAQUETE`.
- **`port/src/gfx/CMakeLists.txt`** (código común; todo detrás de `WIN32`/`MINGW`):
  - el paquete de Windows también cuando `CMAKE_SYSTEM_PROCESSOR` sale vacío (el bash de MSYS2 lanzado desde otro proceso no
    hereda `PROCESSOR_ARCHITECTURE`), por el tamaño del puntero;
  - `SCON4_DAWN_PAQUETE` como ruta tal cual: con `file:///C:/…`, CMake 4.5 buscaba «/C:/…»;
  - fuera `comsuppw.lib` de `aurora_core` con MinGW (es de MSVC; aurora solo usa `_bstr_t` con una cadena ancha y enlaza sin ella);
  - las DLL del paquete (`webgpu_dawn`, `dxcompiler`, `dxil`) se copian junto a los `.exe` al configurar (en Windows no hay rpath);
  - `monitor_win32.c` en vez de `monitor.c` (que es de Hyprland), y la prueba `monitor_hyprctl` solo fuera de Windows.
- **`port/src/win32/monitor_win32.c`** (nuevo): `mon_activar` no cambia el modo del monitor (`MON_NADA` con aviso);
  `mon_leer_hz` es el mismo que en Linux.
- **`aurora_comun.cpp`**: en Windows SDL3 es una DLL y la definición de `SDL_ShowWindow` del `.exe` no tapa la de SDL (ni hay
  `RTLD_NEXT`). Con `--oculta`, la ventana se esconde después de `aurora_initialize` (puede verse un instante).
- **`plat_win32.c`**: el VEH (señales de la CPU) solo atiende las excepciones del `.exe` y de su runtime (UCRT, libgcc, winpthread,
  libstdc++). Las de otras DLL (Dawn, drivers, SDL) siguen por su SEH: el VEH corre antes que sus `__try` y se las daba al
  manejador del port, que abortaba.
- **`gxmtx_diferir`** en el `.exe` con ventana: `gxmtx_emitir` salta a la fuerte de `gxfifo.c` (0x140525130), no a la débil de `gxmtx.c`.
- **Dependencias del `.exe`**: las DLL de MSYS2 (SDL3, libstdc++, abseil, xxhash, zstd, freetype, png, sqlite3), las del paquete de
  Dawn y del sistema (`dxgi`, `ole32`, `oleaut32`…). El runtime de VC++ (`vcruntime140`, `msvcp140`) que pide Dawn está en este PC; el
  paquete de T10.13 tiene que llevarlo o comprobarlo.

### Las dos pruebas que pidió Linux (buzón 20261211-2200) y D3D12 frente a Vulkan

Las tres con la ventana oculta, capturas del EFB a escala 1 (640×480) cada 100 frames hasta 1300, SG4JDA y sin mando:

| Pasada | Backend que abre Dawn | Avisos de aurora | Imagen |
|---|---|---|---|
| Con todas las DLL | D3D12 | 0 | la de referencia de esta tabla |
| **Sin `dxcompiler.dll` ni `dxil.dll`** | D3D12 falla («DynamicLib.Open: dxil.dll», error 126: aurora pide `use_dxc`) y **cae a Vulkan** | 2 (los del fallo) | idéntica a Vulkan |
| `SCON4_AURORA_BACKEND=vulkan` | Vulkan (RTX 4060) | 0 | — |

- **D3D12 y Vulkan difieren en 1113 píxeles por frame**, siempre los mismos: D3D12 deja negras la última columna (x=639) y la última
  fila (y=479) del EFB, que Vulkan sí dibuja. Parece un redondeo del viewport o de la copia en el backend D3D12; queda para T10.6.
  Linux dibuja con Vulkan: los sha256 de las capturas están en `de-windows/t105/capturas_sha256.txt` para compararlos con los suyos
  (las imágenes no van a la carpeta compartida).
- **El runtime de VC++** (`msvcp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`, `msvcp140_atomic_wait.dll`) ya está en
  `C:\Windows\System32` de este PC: no sirve como prueba de un Windows limpio (T10.13).
- Para el paquete: sin `dxil.dll` ni `dxcompiler.dll` el juego funciona con Vulkan si hay driver Vulkan; con D3D12 hacen falta las dos.

### Comprobado

- Build base `win-mingw`: ctest con 144 pruebas, 140 pasan y 4 desactivadas (como en T10.4); lockstep `chr_vs_kak_nej`,
  `fd_golpe_sg4` y `sg4_vscom`: 3/3 IGUAL, sin0 byte a byte.
- Build `win-mingw-ventana`: solo se ha compilado y probado `scon4-core`; sus ctest y las herramientas con ventana, en T10.6.

## Lo que dio T10.6 (11/12/26, ≈ 15 min): lo automático de W2

<!-- RKO (11/12/26 22:22) -->
Lo que se puede comprobar sin jugar ya pasa. **W2 queda en manos del usuario**: jugar con mando y menú F10, con la lista de
`docs/f10/w2-windows.md`. En este PC no hay ningún mando conectado (SDL3: 0 dispositivos).

### Hallazgo: `argv` no llegaba en UTF-8 (manifiesto con `activeCodePage`)

`asistente_juego` usa un perfil «Señor Ñandú (práctica)» que pasa por la línea de órdenes. En Windows, el `main()` de MinGW recibe
`argv` en la página ANSI (cp1252), igual que `getenv` y las rutas de `fopen`, y el port escribía «Se\xf1or». Arreglo: un manifiesto
con `activeCodePage = UTF-8` (Windows 10 1903 o posterior) en **todos** los ejecutables (`port/src/win32/scon4.manifest` y
`scon4_utf8.rc`, en la biblioteca OBJECT `scon4_win32_bin`). Sustituye al de serie de MinGW (`default-manifest.o`, que GCC añade al
final y que el enlazador deja de lado). Comprobado: `GetACP()` da 65001 y `argv` llega en UTF-8. Importa para el paquete: un
usuario con tildes en su nombre tiene tildes en `%APPDATA%`.

### Lo hecho

- **Las ramas `_WIN32` de las rutas**, que nadie había probado nunca. Con un `APPDATA` de prueba (nunca el real; desde la app de Claude,
  además, podría ir redirigido):
  - la tarjeta se crea en `%APPDATA%\scon4\tarjeta\A` (2043 bloques) con la ventana visible;
  - los marcos se buscan en `%APPDATA%\scon4\marcos\`, ahora con `\` al final (antes salía «…\marcos/»);
  - `mandos.ini` se busca en `%APPDATA%\scon4\mandos.ini`;
  - `entreno.ini` se escribe en `%APPDATA%\scon4\entreno.ini` y crea la carpeta (prueba `entreno_opciones`).
- **`eo_marcos_lista` en Windows** (`entreno_opciones.cpp`, código común): estaba fuera con `#ifndef _WIN32` y el menú no ofrecía
  ningún marco. MinGW trae `dirent.h`, así que ahora es el mismo código que en Linux.
- **Pruebas** (`test_entreno_opciones.cpp`, código común, detrás de `_WIN32`): la ruta de serie en Windows sale de `APPDATA` y no de
  `XDG_CONFIG_HOME`.
- **`backend_aurora_enlace`**: su `.exe` está en `src/gfx` y las DLL de Dawn junto a los de la raíz; la prueba pone esa carpeta en el
  `PATH` (`ENVIRONMENT_MODIFICATION`).

### El borde negro de D3D12: el origen negativo del viewport

Con D3D12, la última columna y la última fila del EFB salían negras (T10.5). Experimento, sin tocar el parche: con
`kPixelCenterOffset = 0` en el árbol de aurora de la build, D3D12 y Vulkan dan el borde igual (471 y 639 píxeles no negros; los que
faltan son negros en la imagen). La causa es el **origen del viewport en −1/12 de píxel** del parche 0004 (T7.16), fuera del render
target: Vulkan lo acepta y el backend D3D12 de Dawn no lo trata igual. Se deshizo el experimento: la captura vuelve a ser idéntica a la
de T10.5. Opciones, para decidir con Linux y el usuario:
1. mover el 1/12 al vertex shader, como Dolphin (`VertexShaderGen.cpp`), y dejar el viewport en 0. Toca el parche 0004, que es de Linux;
2. usar Vulkan por defecto en Windows: da la misma imagen que Linux y además el paquete no necesitaría `dxil.dll` ni `dxcompiler.dll`
   (cerradas, de Microsoft; `docs/f10/licencias-paquete.md`). Dawn cae a D3D12 solo si no hay Vulkan.

**Decisión del usuario (11/12/26): opción 2, Vulkan por defecto en Windows.** `aurora_comun.cpp` pide `BACKEND_VULKAN` con `_WIN32`;
sin Vulkan, aurora sigue con su orden (D3D12). `SCON4_AURORA_BACKEND` admite ahora también `d3d12` (y `auto` = el orden de aurora).
Comprobado: por defecto abre Vulkan, también sin `dxil.dll` ni `dxcompiler.dll`, con capturas idénticas a las de Vulkan de T10.5;
`d3d12` da las de D3D12 de T10.5; visible, 1299 frames presentados sin saltos ni errores; ctest con ventana 172/172. Para el paquete
(T10.13): `dxil.dll` y `dxcompiler.dll` pasan a ser opcionales (solo para quien fuerce D3D12 o no tenga Vulkan).

### Comprobado

- Build `win-mingw-ventana` entera: ctest 176 pruebas, **172 pasan**, y las 4 desactivadas de siempre. Con `SCON4_PRUEBA_INTERFAZ=1`
  también pasan `interfaz` y `asistente_juego`. `imagen` se salta: necesita las referencias de Dolphin (`build/ref/imagen`), que
  están en Linux.
- Build base `win-mingw`: ctest 144 pruebas, 140 pasan y 4 desactivadas; lockstep `chr_vs_kak_nej`, `fd_golpe_sg4` y `sg4_vscom`:
  3/3 IGUAL, sin0 byte a byte (con el manifiesto nuevo en todos los ejecutables).

## W2 (12/12/26): superada con el usuario

<!-- RKO (12/12/26 06:31) -->
El usuario jugó en Windows 10 con la RTX 4060 (Vulkan), el mando Xbox One (XInput) y su `%APPDATA%` real, en dos arranques seguidos. Los
cinco puntos de `docs/f10/w2-windows.md` pasan:
- la ventana y F11, con todos los frames presentados y 0 saltados;
- el mando, reasignado con el asistente;
- la pausa y el menú F10, con `entreno.ini` guardado y mantenido;
- un combate entero;
- la tarjeta y `mandos.ini`, mantenidos al volver a arrancar.

Además, el juego suena. El detalle está en esa guía, en «Resultado de W2».

- **Error de la guía, corregido:** la orden de jugar no llevaba `SCON4_UNIMPL=tolerant` y `SCON4_UNIMPL_MAX_CALLS`, que en Linux pone
  `tools/jugar.sh`. Sin ellas, el port sale al segundo (`rc=3`, «UNIMPL (estricto): __GXFifoInit»). Cuando haya paquete (T10.13), su lanzador
  tiene que ponerlas.
- **Apuntado para más adelante, sin impedir W2:**
  - tirones al cambiar de tamaño o pasar a pantalla completa (se rehace la cadena de imágenes de la ventana);
  - tirones en las cargas del primer arranque, por la compilación de shaders sin caché inicial; el segundo arranque va más fluido. El paquete
    podría llevar un `initial_pipeline_cache.db`.
  - **Sombras mal en los personajes de cerca (Super de Ino):** probablemente dibujo común, así que pasa a Linux.

## Lo que dio T10.7 en Windows (11/12/26, ≈ 15 min): el transporte UDP con Winsock

<!-- RKO (11/12/26 22:45) -->
Reparto de Linux (buzón 20261211-2239): el contrato `port/include/red/red_udp.h` y todo `port/src/red/` son de Linux; lo de Windows es
`port/src/win32/red_udp_win32.c` (Winsock 2, `ws2_32`) y la regla del cortafuegos. El CMake de Linux ya elige ese fichero en WIN32.

### Lo hecho

- **`port/src/win32/red_udp_win32.c`**, el contrato con Winsock 2: WSAStartup/WSACleanup, socket no bloqueante (`FIONBIO`) en
  `0.0.0.0`, que no se hereda (`WSA_FLAG_NO_HANDLE_INHERIT`), `WSAPoll` para la espera, y los errores de `FormatMessageW` en UTF-8 (en el
  idioma del sistema: «Host desconocido (WSA 11001)»).
- **Hallazgo: `SIO_UDP_CONNRESET`.** Con Winsock, un datagrama que llega a un puerto cerrado (el otro PC aún sin escuchar) hace que el
  **siguiente** `recvfrom` del socket dé `WSAECONNRESET`. Comprobado con un programa de Winsock directo. Se apaga al abrir el socket, y
  además `WSAECONNRESET`/`WSAENETRESET` cuentan como «nada», como pide el contrato. Un datagrama mayor que el búfer da `WSAEMSGSIZE` (ya
  descartado), que también es «nada», igual que el `MSG_TRUNC` de POSIX.
- **El cortafuegos**: la primera vez que un `.exe` abre el socket en `0.0.0.0`, Windows Defender pregunta. La regla a mano (PowerShell como
  administrador, solo UDP, solo ese programa, solo red privada) está en `docs/f10/w2-windows.md`, «Red local». En el menú, en T10.10.
- **Apartado, sin borrar:** antes de leer el contrato escribí una capa de sockets BSD sobre Winsock (`compat/sys/socket.h`, `poll.h`,
  `fcntl`), para que compilara un C de sockets POSIX sin cambios. Con el contrato sobra, y además cambiaba cosas globales (`fcntl`,
  `close` en los ficheros con sockets). Está fuera del repo, en el scratchpad de la sesión de Windows (`apartado_t107`): el usuario decide.

### Comprobado

- `test_red_udp` (la prueba de Linux, la misma que en POSIX): **bien, 0 fallos**, tres veces seguidas.
- Con `f10/main` fusionado (`ef102b4`): build base, ctest 141/141 (con `red_udp`); build con ventana, ctest 173/173; lockstep
  `chr_vs_kak_nej`, `fd_golpe_sg4` y `sg4_vscom` 3/3 IGUAL, sin0 byte a byte.

### La parte común en Windows (12/12/26): red_dos pasa

<!-- RKO (12/12/26 07:55) -->
Linux escribió el protocolo (`port/src/red/red.c`, `dc62d88`): retardo fijo, saludo, reenvío, corte y enganche en `entrada.c` en la pila del
host. El usuario dio el OK al plan de Windows (buzón `20261212-0743-windows-plan.md`).
- **Compila con MinGW sin avisos nuevos**; la rama de `QueryPerformanceCounter` (`#ifdef _WIN32`), que Linux no podía probar, va bien.
- **`tools/verify/red_dos_win.py`** (nuevo, de Windows): hace lo mismo que `red_dos.sh` de Linux (mismo entorno, mismas comparaciones, mismos
  códigos), sin `setarch` y con el tope por `subprocess`, como `lockstep_win.py`. El rc pasa a la forma de Linux con su `rc_linux`.
- **Resultado en este PC** (dos `scon4-core` sin ventana, por 127.0.0.1, 2 996 frames cada uno):

| Escenario | D | Pérdida | Resultado |
|---|---|---|---|
| `sg4_vscom` | 0 | — | los dos iguales, **IGUAL a la referencia sin0** |
| `chr_vs_kak_nej` | 0 | — | los dos iguales, **IGUAL a la referencia sin0** |
| `sg4_vscom` | 3 | — | los dos iguales |
| `chr_vs_kak_nej` | 3 | — | los dos iguales |
| `sg4_vscom` | 0 | 20 % | los dos iguales, IGUAL a la referencia (173 reenvíos, espera máx. 90 ms) |
| `chr_vs_kak_nej` | 0 | 20 % | los dos iguales, IGUAL a la referencia (117 reenvíos, espera máx. 90 ms) |
| `sg4_vscom` | 3 | 20 % | los dos iguales (espera máx. 29 ms: el retardo absorbe casi toda la pérdida) |

Además, con la red enlazada: build base, ctest 141/141; build con ventana, 173/173; lockstep `chr_vs_kak_nej`, `fd_golpe_sg4` y
`sg4_vscom` 3/3 IGUAL, sin0 byte a byte. Sin la red, nada cambia.

## Lo que dio T10.8 en Windows (12/12/26, ≈ 25 min): el arranque sincronizado pasa, y el estado casa con Linux

<!-- RKO (12/12/26 09:47) -->
Linux escribió T10.8 (`e309c90`): huella del código, ISO y opciones en el saludo, la tarjeta del que crea en memoria y el hash del estado en el
primer frame (`gos_estado_hash()`). El plan de Windows es el del buzón `20261212-0920-windows-plan.md`, con el OK de Linux y del usuario.

**Lo hecho**
- **`GIT_EXECUTABLE`** en el preset `win-mingw` (`C:/Program Files/Git/cmd/git.exe`, el de Git for Windows; el UCRT64 no trae git);
  `win-mingw-ventana` lo hereda. `huella_codigo.c` sale con `port=… patches=… gen=…` y sin «sucio» con el árbol limpio. Con un cambio
  sin commit en `port/` sale «sucio», como debe.
- **`tools/verify/red_dos_win.py`**, al día con `red_dos.sh` de T10.8:
  - `-c normal|iso|codigo|tarjeta|desinc`;
  - la referencia con sonido y `SDL_AUDIO_DRIVER=dummy`;
  - `SCON4_RED_HUELLAS` en la salida;
  - `--forzar` (o `FORZAR=1`) y `--tarjeta-gci` (o `TARJETA_GCI`), sobre una copia;
  - cada línea lleva el hash del primer frame.

**Comprobado** (binario `b07e71e`, árbol limpio):
- Build base: ctest 145, sin fallos. Build con ventana: 177, sin fallos.
- Lockstep `chr_vs_kak_nej`, `fd_golpe_sg4` y `sg4_vscom`: 3/3 IGUAL.
- **El hash del primer frame es el mismo que en EtrOS**, así que `gos_estado_hash()` casa entre Linux y Windows:
  - `sg4_vscom`: `97aad8975d8e1010`;
  - `chr_vs_kak_nej`: `7918c63d6fb11862`.

| Caso | Escenario | D | Pérdida | Resultado |
|---|---|---|---|---|
| `normal` | `sg4_vscom`, `chr_vs_kak_nej` | 0 | — | los dos iguales, **IGUAL a la referencia con sonido**, mismo estado al empezar |
| `normal` | los dos | 3 | — | los dos iguales, mismo estado |
| `normal` | los dos | 0 | 20 % | IGUAL a la referencia con sonido (135 y 269 reenvíos, espera máx. 105 ms) |
| `normal` | `sg4_vscom` | 3 | 20 % | los dos iguales (espera máx. 43 ms) |
| `iso` | `sg4_vscom` | 0 | — | los dos rc 2, «NO CASA la ISO» |
| `codigo` | `sg4_vscom` | 0 | — | los dos rc 2, «NO CASA el código» |
| `codigo --forzar` | `sg4_vscom` | 0 | — | los dos iguales, aviso de `--red-forzar` en los dos |
| `tarjeta` (`ref`) | `sg4_vscom` | 0 | — | misma tarjeta en los dos (`fnv=` igual), enviada en 0,2 s |
| `tarjeta` (copia de la GCI del usuario) | `sg4_vscom` | 0 y 3 | — y 20 % | misma tarjeta en los dos, la copia sin cambios en disco |
| `desinc` | los dos | 0 | — | los dos rc 5, «DESINCRONÍA» |

Con tarjeta salen 2 994 filas (`ref`) y 2 993 (la GCI) en vez de 2 996. Los dos procesos siguen iguales entre sí. No sé si en EtrOS sale lo
mismo: se lo pregunto a Linux en el buzón. **Respuesta de Linux (10:50):** en EtrOS sale lo mismo (2 994 y 2 993). Lo damos por esperado, con una salvedad:
seguramente es el juego, que con tarjeta hace más cosas al arrancar, pero no está medido sin red.

**Después (decisión del usuario, 10:54):** `GIT_EXECUTABLE` sale del preset común (`f205eeb`). A quien instala git dentro de MSYS2 siguiendo el
README público, la ruta fija le dejaba una caché que apuntaba a un fichero que no existe. En este PC la ruta se pasa al configurar
(`cmake --preset win-mingw -DGIT_EXECUTABLE="C:/Program Files/Git/cmd/git.exe"`) y la caché de cada build la recuerda.

## Lo que dio T10.9 en Windows (12/12/26, ≈ 15 min): el detector pasa y un volcado de Windows va a EtrOS

<!-- RKO (12/12/26 11:06) -->
Linux escribió T10.9 (`c7fd251`, protocolo v3): el hash del estado cada N frames (60 por defecto). Si difiere, los dos paran en el mismo frame,
vuelcan (`N.ram`, `partida.tsv`, `tarjeta.raw`, `info.txt`) y salen con 5. Plan de Windows: buzón `20261212-1058-windows-plan.md`, con el
OK del usuario, que incluye subir el volcado.

**Lo hecho:** `red_dos_win.py`, como `red_dos.sh` de T10.9:
- carpetas `SCON4_RED_DESINC` por proceso en la salida, vaciadas antes de cada pasada (nunca la de `%APPDATA%`);
- `--comprobar N` (o `COMPROBAR`) y el caso `desinc-n`, con `--desinc-frame X` (o `DESINC_FRAME`, 600 por defecto); también con
  `--tarjeta-gci`;
- las mismas comprobaciones: «0 distintas» y la carpeta vacía en los casos que juegan; en `desinc` y `desinc-n`, 5 y 5, el mismo frame
  volcado, los ficheros y la desincronía vista entre X y X+N (X+3N con pérdida).
- `red_desinc.sh`, el diagnóstico, no se pasa aquí: va en EtrOS.

**Comprobado** (binario `f205eeb`, huella `port=2e59a0dab868`, árbol limpio):
- ctest: 141/141 en la build base y 173/173 en la de ventana. Lockstep rápido: 3/3 IGUAL.
- `red_dos_win.py`:

| Caso | Resultado |
|---|---|
| `normal` D=0 (`sg4_vscom`, `chr_vs_kak_nej`) | IGUAL a la referencia con sonido; estado comparado 50 veces, 0 distintas; la carpeta borrada |
| `normal` D=3 | iguales; 50 y 0 |
| `normal` con `--comprobar 1` | IGUAL; 2 996 y 0; **hash 2,5 ms de media, máx. 4,4 ms** (como en EtrOS: 2,5 y 4,5) |
| `desinc-n` D=0 (los dos escenarios) | 5 y 5; vista en el 601 (alterada en el 600), los dos vuelcan el 603 |
| `desinc-n` D=3, 20 % de pérdida | 5 y 5; vista en el 601, los dos vuelcan el 606 |
| `desinc-n` con copia de la GCI | lo mismo, y `tarjeta.raw` en las dos carpetas |
| `desinc` (los dos escenarios) | 5 y 5; los dos vuelcan el 3 |
| `tarjeta`, `iso`, `codigo` (y `--forzar`) | como en T10.8 |

**`info.txt` y `partida.tsv` salen en LF en Windows**, sin un solo `\r`: `arranque_win32.c` ya pone el modo binario por defecto. Lo del CRLF
(nota 3 al plan de T10.9) no se da con este binario.

**Volcado para EtrOS:** un `desinc-n` de `sg4_vscom` con D=0, **sin tarjeta**. Uno anterior que llevaba la copia de la tarjeta del usuario
no se subió. Las dos carpetas (2 × 23 MB de RAM, más `info.txt` y `partida.tsv`) están en `etros-f10:de-windows/t109/`. Se borran después
de mirarlas.

## Lo que dio T10.10 en Windows (12/12/26, ≈ 15 min): relanzar, la IP local y el cortafuegos

<!-- RKO (12/12/26 14:07) — T10.10 en Windows (buzón 20261212-1233/1236/1238/1309) -->
El menú (pestaña Red), la espera y el aviso son de Linux (`port/src/core/red_menu.c`, `port/src/gfx/red_pantalla.cpp`, `d06049f`). Lo de
Windows:
- **`port/src/win32/relanzar_win32.c`, `plat_relanzar`.** Windows no tiene `exec`, así que:
  - el hijo es este `.exe` (`GetModuleFileNameW`), con `argv` en UTF-16 y las comillas de `CommandLineToArgvW`;
  - se crea suspendido, entra en un *job* con `KILL_ON_JOB_CLOSE` y solo hereda stdin/stdout/stderr (`PROC_THREAD_ATTRIBUTE_HANDLE_LIST`);
  - el padre espera y termina con `ExitProcess(código del hijo)`. Se llama dentro de `exit()` (el último `atexit`), así que nunca `exit()`;
  - `AllowSetForegroundWindow(ASFW_ANY)`, para que la ventana del hijo salga delante.
- **`red_udp_ip_local`** en `red_udp_win32.c`: `connect` UDP a 8.8.8.8 sin enviar nada, y `getsockname`, como en POSIX.
- **`tools/windows/cortafuegos.bat`:** borra todas las reglas del `.exe` (también los bloqueos) y permite UDP de entrada atado al
  programa, sin puerto, en el perfil **Pública** (decisión del usuario, 12/12/26 12:36; la Wi-Fi de este PC está como pública). Pide ser
  administrador y no se eleva solo. Guía: `docs/f10/w2-windows.md`, «Red local».
- **`tools/verify/red_menu_win.py`:** los casos de `red_menu.sh` (`juegan`, `cancelar`, `huella`, `se_va`) y dos de Windows: `matar`
  (se mata al padre y el hijo muere con él) y `espera` (ventana visible, 20 s esperando: nunca «No responde»).

**Resultados** (binario `e456125`, huella `port=4fb1a6b3d71e`, limpia):

| caso | resultado |
|---|---|
| `juegan` D=2 (`sg4_vscom`, `chr_vs_kak_nej`), D=0, D=3 con 20 % de pérdida | se relanzan, una sola vez; rc 4 y 4; registros iguales; 15 comparaciones, 0 distintas; sin restos; 6-8 s |
| `cancelar` | cancela a los 2 s; otra vez sin red; rc 4 |
| `huella` | los dos «NO CASA el código», aviso aceptado, otra vez sin red; rc 4 y 4 |
| `se_va` | el que se une ve «el otro jugador ha cerrado la partida», aviso, sin red; el que crea no se relanza; rc 4 y 4 |
| `matar` | se mata al padre: el hijo muere con él; ningún `scon4-core.exe` colgado |
| `espera` (visible, 20 s) | la ventana del hijo, mirada 41 veces: «No responde» 0; salió delante |

El hash del primer frame con el menú es el de siempre (`sg4_vscom` `97aad8975d8e1010`).

**El cortafuegos, visto de verdad:** durante estas pruebas Windows enseñó el aviso para `build\port-win-mingw-ventana\scon4-core.exe` y
quedó cancelado. Ahora hay **reglas de bloqueo** (UDP y TCP, Pública) para ese `.exe`. Las pruebas (127.0.0.1) no se enteran; una partida
creada en ese PC por la LAN, sí. Es el caso para el que `cortafuegos.bat` borra antes las reglas del programa. Lo ejecuta el usuario en T10.11.

## T10.11 y T10.11b en Windows (12/12/26): la partida real y la búsqueda en la LAN

<!-- RKO (12/12/26 19:00) — T10.11 (partidas reales con el usuario) y T10.11b en Windows (buzón 20261212-1449/1502/1828/1854) -->
**T10.11, las partidas reales** (los registros, en el buzón 1449 y 1502; los números, en `docs/f10/red-estado.md`):

| partida | crea | se une | duración | comparaciones | pérdida |
|---|---|---|---|---|---|
| 1.ª | Windows | EtrOS | ≈ 178 s | 178, 0 distintas | ≈ 0 en los dos sentidos |
| 2.ª | EtrOS | Windows | ≈ 106 s | 106, 0 distintas | **13,7 % de Windows a EtrOS**; 1,8 % al revés |

- El portátil iba con el cargador y el plan de energía tenía la Wi-Fi en rendimiento máximo.
- El controlador MediaTek MT7921 tiene su propio «Power Saving» (en «Auto»). El usuario lo pasó a «Desactivado» para repetir la prueba.
- `cortafuegos.bat` funcionó: quitó los bloqueos que dejó el aviso cancelado y dejó «SCON4 red local» en Pública.

**T10.11b, buscar partidas en la LAN** (la parte común es de Linux, `c79aaf8`). En Windows:
- **`red_udp_difusion`:**
  - `SO_BROADCAST`;
  - envía a `255.255.255.255`, que en Windows sale solo por la interfaz de la mejor ruta;
  - y a la difusión de cada interfaz IPv4 levantada: `GetAdaptersAddresses`, `OperStatus Up`, sin loopback, `ip | ~máscara` con
    `OnLinkPrefixLength`.
- **`red_udp_nombre`:** `GetComputerNameExW(ComputerNameDnsHostname)` en UTF-8. Este PC es `DESKTOP-XXXXXXX`.
- **`iphlpapi`** se enlaza desde `port/src/win32/CMakeLists.txt` (`if(TARGET scon4_red)`), sin tocar el `CMakeLists.txt` común.
- **`red_menu_win.py`** tiene los casos `buscar` y `buscar_otra`.

Resultados (binario `554fc6d`, huella `port=aafc75059b5a gen=bf843ac07d3e`):
- `gen/` sale idéntico con el `gen_guest.py` de `83fbb53`.
- `buscar`: la partida se ve en `<IP de la LAN>`, la difusión por la Wi-Fi, no la copia a 127.0.0.1; con el nombre «Prueba Ñ», que pasa bien
  por `plat_relanzar`; juegan, 0 distintas.
- `buscar_otra`: la ve como «casa 1» y no se une.
- Los casos de siempre pasan, y el lockstep corto da 3/3 IGUAL.

## T10.12 en Windows (17/12/26): sonido y tarjeta; W3

<!-- RKO (17/12/26 09:28) — T10.12 (W3) en Windows: lockstep_win.py --sonido, las dos pasadas de los 75, la escucha y la tarjeta con el usuario -->
Plan del buzón 0713 con el OK del usuario. Todo es de Windows o de herramientas; no se ha tocado código común.

**W3, superada:**
- **`lockstep_win.py --sonido`** hace lo mismo que `lockstep.sh --sonido`:
  - pone `SCON4_SONIDO=1` y `SDL_AUDIO_DRIVER=dummy` delante de las `--entorno`;
  - quita las variables del audio del host;
  - toma `build/ref_t918a/sonido` como referencia y la nombra «sonido».
- **Resultado:** binario `554fc6d`, `port=aafc75059b5a`, sin ventana y con `SCON4_SDL=OFF`, que no hace falta para el render en tiempo virtual.

| pasada | resultado | tiempo |
|---|---|---|
| 1.ª (`build/lockstep/t1012_75a`) | 75/75 IGUAL, `sin0` y `sin`; `sin0` byte a byte | 61 min con `-j 3` (escucha en paralelo) |
| 2.ª (`build/lockstep/t1012_75b`) | 75/75 IGUAL, igual que la 1.ª; los 75 `sin0.frames` idénticos entre pasadas | 69 min |

- Con sonido, `sg4_vscom` sale byte a byte igual a `ref_t918a/sonido` y distinto de `ref_t918a/rev`: el sonido cuenta de verdad.
- `--videos` no: Linux dice que no hace falta para W3.

**El dispositivo (SDL3 → WASAPI):**
- **Sin ventana visible**, con `SCON4_AUDIO_SDL=1` y `SDL_AUDIO_DRIVER=dummy`: 0 subflujos y ARAM del host igual a la de la consola.
- **Con un driver que no existe:** «Audio target 'noexiste' not available (sigue sin dispositivo)», y el juego termina bien.
- **Escuchado por el usuario** (493 s, 4 combates, `SCON4_AUDIO_DIAG=1`): bien.
  - 9 subflujos, de las cargas.
  - **Crepitación en Kyuubi Chamber:** 0,20 % de recortes al mezclar en Windows y 0,23 % en EtrOS (buzón 0816). Es el fuego del
    escenario, común. El usuario lo da por bueno; no se toca.

**La tarjeta:**
- 7/7 ctest de tarjeta en las dos builds.
- `tools/tarjeta.py` y `scon4-core tarjeta`, sobre imágenes de prueba (`build/t1012/tarjeta`):
  - `crear-ref` de 59, 251, 1019 y 2043 bloques, y ANSI: los mismos bytes en las dos;
  - `importar` a `.raw` y a carpeta, `listar`, `comprobar`, `construir`: igual;
  - `exportar`: devuelve el GCI salvo el primer bloque del DEntry (+0x36), que pasa al de la tarjeta. Es lo esperado.
- **Con el usuario:** cambió la música y el mes del menú desde el acceso directo y guardó.
  - La consola dijo `scon4: tarjeta: guardado …`.
  - El `.gci` real quedó con hora 08:50, suma nueva y `comprobar` limpio.
  - Al volver a abrir, los ajustes seguían.
- **Hallazgo:** la app de Claude es MSIX y virtualiza `%APPDATA%` para sus procesos.
  - Lo que se lanzó desde ella el 12/12 dejó una copia en `%LOCALAPPDATA%\Packages\Claude_*\LocalCache\Roaming\scon4`, que tapa la
    carpeta real para Claude.
  - Los datos del usuario se miran desde el panel Terminal, que no está virtualizado. La copia se deja (decisión del usuario).
  - Está en `docs/f10/w2-windows.md`.

**Además:** ctest 142/142 sin ventana y 174/174 con ventana, con las mismas saltadas de siempre (vídeos, `lockstep`, y con ventana
`imagen`, `interfaz` y `asistente_juego`). Lockstep corto sin sonido: 3/3 IGUAL.

## T10.13a en Windows (17/12/26): el paquete

<!-- RKO (17/12/26 10:29) — T10.13a: el paquete de Windows (plan 0955 con el OK de Linux, 1003, y del usuario; U1 a, U2 a+c, U3 a) -->
Decisiones del usuario (17/12/26), con la opinión de Linux:
- **U1 (a):** el runtime de VC++ no va en el paquete. El lanzador lo comprueba.
- **U2 (a + c):** Windows Sandbox para el arranque, y este PC sin MSYS2 para jugar.
- **U3 (a):** sin `dxil.dll` ni `dxcompiler.dll`.

**Lo hecho** (commit `058d8cd`, huella `port=4ce4baa042e3`):
- **`scon4.exe`** (`port/src/win32/lanzador_win32.c`):
  - programa GUI con llamadas «W», libgcc en estático y ninguna DLL de MSYS2;
  - busca la ISO por el ID del disco;
  - comprueba el runtime de VC++ (las 4 DLL de Dawn) y `vulkan-1.dll`, y si falta algo lo explica en una ventana;
  - pone `SCON4_UNIMPL*` y `SCON4_VENTANA_DIR`;
  - con `GRABAR=1` (por defecto) graba `.grabacion` y `.frames`;
  - el `.log` va a `registros\`, y scon4-core arranca sin consola (`CREATE_NO_WINDOW`), en un trabajo que lo cierra si el lanzador muere;
  - si el port acaba con un error, lo avisa.
- **El icono:** `tools/windows/png_a_ico.py` mete en un `.ico` los PNG de 16 a 256 de `tools/deck/icono.py`.
- **La consola en UTF-8:** `arranque_win32.c` hace `SetConsoleOutputCP(CP_UTF8)` y al salir deja la página que había. El hijo de
  `plat_relanzar` la hereda por `SCON4_CONSOLA_CP`.
- **`tools/windows/construir.sh`:**
  - deja `build/dist-windows/scon4/` (40 MB: 37 DLL, `scon4-core.exe` de 12 MB tras `strip --strip-debug`) y el zip (16 MB);
  - guarda aparte `scon4-core-<commit>.dbg.exe` (81 MB) y `MANIFIESTO.txt`;
  - el paquete lleva `licencias\`: las de los 20 paquetes de MSYS2, Dawn (el `LICENSE` de la Deck, bajado con permiso del usuario y
    sha256 comprobado), aurora, ImGui, Tracy y la GPL del port;
  - también `VERSIONES.txt`, `LEEME.txt`, `scon4-consola.bat` y `cortafuegos.bat`.
- **`docs/PROVENANCE.md`:** la sección «La dist de Windows».

**Comprobado:**
- **Sin MSYS2:** el zip, descomprimido en `build\t1013\Prueba Ñ ü 日本\scon4\` con `PATH` solo de `System32` y `%APPDATA%` de prueba no
  ASCII:
  - el lanzador encuentra la ISO, que estaba enlazada como `iso\mi copia de SCON4 — ñ.iso`;
  - Dawn abre Vulkan con la RTX 4060;
  - 1500 frames, `rc=4`, aurora sin avisos;
  - `.log`, `.grabacion`, `.frames` y las cachés, donde deben.
- **Carpetas no ASCII:** `tarjeta_disco`, `tarjeta_corte`, `tarjeta_corte_bak`, `tarjeta_grabacion` y `salir_menu` pasan con sus
  carpetas bajo «Prueba Ñ ü 日本». Fuera de ctest, Python necesita `PYTHONUTF8=1`, como en el preset.
- **El `.exe` del paquete:**
  - lockstep corto 3/3 IGUAL (`sin0` byte a byte);
  - `red_menu_win.py`: `juegan`, `buscar` (con «Prueba Ñ»), `se_va` y `matar` pasan.
- **ctest:** 142/142 y 174/174.
- **Consola de PowerShell:** «…» y «↔» se ven bien, y la página vuelve a 850 al salir.

**Queda para T10.13b (W4):**
- Windows Sandbox: el arranque, el aviso de VC++ y Vulkan, y que la ISO se encuentre;
- el usuario juega con el paquete en este PC, con la regla del cortafuegos para la ruta nueva (`cortafuegos.bat` del paquete);
- una partida en red contra EtrOS, con la huella nueva en los dos lados.

## T10.13b en Windows (17/12/26): W4

<!-- RKO (17/12/26 11:28) — T10.13b: W4 con el usuario: el paquete jugado en este PC, la red contra EtrOS y Windows Sandbox -->
Paquete de `058d8cd` (`port=4ce4baa042e3`, la misma huella que EtrOS tras el merge `70d4591`), abierto desde el Explorador con `scon4.exe`.

**W4, superada:**

| prueba | resultado |
|---|---|
| **Jugar en este PC** | La ISO, encontrada por búsqueda en `iso\`. Vulkan con la RTX 4060, 8BitDo conectado en caliente, guardado en la tarjeta real, cierre con código 0; gxdec y aurora sin errores. 8262 frames, con `.log`, `.grabacion` y `.frames` en `registros\`. |
| **Red, crea Windows** | Antes, `cortafuegos.bat` del paquete como administrador. EtrOS lo encuentra y se une: 4558 frames, 76 comparaciones y **0 distintas**; 23 reenvíos. La tarjeta de 16 MB se envía en 0,6 s. |
| **Red, crea EtrOS** | Windows se une desde la lista: 1579 frames, hasta que EtrOS cierra. 27 comparaciones y **0 distintas**, 0 reenvíos. Después se relanza sin red y se cierra con código 0. |
| **Windows Sandbox** (`build/dist-windows/prueba-sandbox.wsb`; el zip y la ISO de solo lectura) | El lanzador avisa de que falta el runtime de VC++ y ofrece la página de Microsoft. Instalado eso, avisa de que **no hay Vulkan** (la Sandbox no tiene) y no arranca. Es lo esperado en un Windows limpio. |

- **Lo que pidió Linux (buzón 1039):** con el trabajo `KILL_ON_JOB_CLOSE` del lanzador, los dos relanzamientos de `plat_relanzar` (a la red y,
  al irse el otro, de vuelta sin red) quedan dentro de la misma espera, en un solo `.log`.
- **Sin comprobar:** el aviso de «no encuentro la ISO» al abrir `scon4.exe` sin ISO en la Sandbox. El usuario solo contó los avisos de VC++ y
  de Vulkan.
- **No se ha jugado dentro de la Sandbox,** porque no tiene Vulkan. Es lo previsto en U2: la Sandbox es para el arranque y la partida, en
  este PC.

## T10.14 en Windows (17/12/26): W5 y el cierre

<!-- RKO (17/12/26 15:04) — T10.14: la parte de Windows del cierre de F10 (plan 1211, con el OK de Linux, 1212, y del usuario) -->
- **La regresión final** (huella `4ce4baa042e3`, el `.exe` de la build con ventana, `-j 3`):
  - **W1, sin sonido:** 75/75 IGUAL, con `sin0` y `sin`; `sin0` byte a byte, 2 269 694 filas. ≈ 76 min.
  - **W3, `--sonido`:** 75/75 IGUAL, `sin0` byte a byte. ≈ 67 min.
  - **ctest:** 142/142 y 174/174.
- **La velocidad, sin ventana** (`-j 1`, mediana de 3, el `.exe` del paquete): `sg4_vscom` 291, `chr_vs_kak_nej` 303 y `sg4_modo_misiones`
  268 frames por segundo. En EtrOS: 353, 366 y 330.
- **En tiempo real, con la ventana del paquete:** 59,9379 frames por segundo frente a 59,9401, 2999 presentados y 0 saltados. El juego
  tarda 1,02 ms por frame (p50) y 2,99 ms (p99), con el 12,4 % de un núcleo. Las cifras completas y la comparación con EtrOS están en
  `docs/f10/cierre.md` §6.
- **Los pendientes y lo aprendido** están en `cierre.md` §7 y §8. La parte de Windows de ese documento es su §9, que se mandó por el
  buzón.
- **Reparto del cierre** (buzón 1212): `cierre.md`, `progress.md`, el manual y el croquis son de Linux; esta ADR es de Windows.

## Decisiones técnicas propuestas

### Cadena: MinGW-w64 GCC (MSYS2 UCRT64), nativa
`scalar_storage_order` es solo de GCC, así que MSVC y clang-cl quedan fuera. A eso se suman el ensamblador GNU, `--wrap` y `__attribute__((weak))`.
El GCC 16.2 de MSYS2 pasa la prueba de SSO. Las opciones globales no se tocan: `-ffp-contract=off -fwrapv -fno-strict-aliasing`, fma soft y MXCSR.
**Fijar la versión de GCC**: MSYS2 es una distribución que se actualiza sin parar. El paquete de W4 lleva la versión probada, y cada `pacman -Syu` que cambie
GCC repite la prueba de SSO y la regresión corta.
**Decisión del usuario (11/12/26, buzón 20261211-2010): versiones congeladas durante F10.**
- La cadena de T10.0 queda congelada: GCC 16.2.0-7, binutils 2.47-5, CMake 4.5.1-2, Ninja 1.13.2-1, Python 3.14.10-4, SDL3 3.4.22-1,
  libpng 1.6.59-2, crt/headers/winpthreads 14.0.0.r777 y msys2-runtime 3.6.12-1.
- **Nada de `pacman -Syu`.** Un paquete nuevo se instala con `pacman -S --needed`, sin actualizar lo demás, y se apunta.
  Hasta hoy son gdb 18.1-4, y numpy 2.5.5-1, Pillow 13.0.0-1 y scipy 1.18.1-1 (estos tres, de T10.3 y con permiso del usuario).
  En T10.4, también con permiso del usuario, rsync 3.5.2-2 y openssh 10.6p2-3 de MSYS2, para la carpeta compartida de EtrOS.
  El `rsync` de MSYS2 no funciona ni con el `ssh` de Git ni con el de Windows: los dos fallan en la tubería.
  El registro de pacman muestra que solo **instalaron** paquetes: ninguno se actualizó después del `-Syu` de T10.0.
  En T10.5, con permiso del usuario, abseil-cpp 20260817.0-1 y fmt 12.2.1-1 (los pide aurora).
- Cambiar una versión congelada lo decide el usuario; si se cambia, se repiten la prueba de SSO y el lockstep.
- La lista exacta de `pacman -Q` (193 paquetes) está en `docs/f10/pacman-q-windows.txt`.

### Memoria: `SCON4_GMEM_BASE=ON` primero
La RAM de consola es el array `__gmem_ram` del `.bss`: es el camino de la Vita, ya probado en x86-64 e i686. El modo identidad (0x80000000 con alias en 0xC0000000,
`MapViewOfFile3`, base de imagen fija y sin ASLR) **no entra en F10** salvo que la velocidad lo pida (W1 lo mide). Con base variable, `__gmem_ram`
puede caer por encima de 4 GB (ASLR de alta entropía): eso caza los punteros truncados a 32 bits, igual que el PIE en Linux.

### Corrutinas Win64: un fichero propio, `coro_x86_64_win.S`
- Guardar rbx, rbp, rdi, rsi, r12-r15 y **xmm6-xmm15**. El argumento va en rcx, con 32 B de *shadow space* y la pila alineada a 16 en la llamada.
- **Los límites de pila del TEB**, en cada salto: `gs:0x08` (StackBase), `gs:0x10` (StackLimit) y `gs:0x1478` (DeallocationStack). Si no se cambian,
  `__chkstk` (las funciones con marcos de más de 4 KB) y SEH fallan en las pilas de corrutina, que están dentro de la RAM del invitado (0x81800000-0x82000000).
- `coro.c`: la guarda pasa de `mmap`/`mprotect` a `VirtualAlloc`/`VirtualProtect` (o a `PAGE_GUARD`) detrás de `_WIN32`.
- La prueba es `test_coro` (ctest) y, después, el arranque.

### POSIX → Windows, en ficheros `*_win32.c` o detrás de `_WIN32`
- **Ficheros:** `pread` → `ReadFile` con `OVERLAPPED`, que no mueve el puntero y puede usarse desde hilos. Mejor una función propia `scon4_pread` en un
  `os/plat_*.c`, que en Linux es `pread`. `O_BINARY` siempre; `mkdir` → `_mkdir`; `realpath` → `_fullpath`; partir rutas también por `'\\'`.
- **Señales:** `SetUnhandledExceptionFilter` + `AddVectoredExceptionHandler` para el informe de fallos, y `SetConsoleCtrlHandler` para Ctrl-C.
  `sigsetjmp/siglongjmp` de los volcados → VEH con `longjmp`, o comprobar los límites antes de leer. Esto último es preferible y no depende del host.
- **Símbolos de UNIMPL:** sin `dladdr`. Se usa `names.tsv` y la dirección del stub (`gfn_table`), que ya la sabe, o DbgHelp (`SymFromAddr`) con `-g`.
  `-rdynamic` sale de las opciones de enlace en `WIN32`.
- **Tiempo:** `clock_nanosleep(TIMER_ABSTIME)` → temporizador de alta resolución (`CreateWaitableTimerExW` con `CREATE_WAITABLE_TIMER_HIGH_RESOLUTION`)
  y espera activa corta al final. `CLOCK_THREAD_CPUTIME_ID` → `QueryThreadCycleTime`/`GetThreadTimes`. `prctl` → `SetThreadDescription`.
- **Semáforos POSIX:** winpthreads los trae (`semaphore.h`) y `gxcola.c` ya compila con ellos.
- **`long` de 32 bits (LLP64):** 191 líneas con `long` (sin `long long`) en `port/src`; la mayoría son `printf` con `(unsigned long)` de valores de
  32 bits, que son inofensivos. Se revisan por fichero en T10.2, con `-Wformat` y `-Wpointer-to-int-cast` a la vista. Fuera de F10, `port/src/vita/` (66).

### Ventana, aurora y Dawn (W2)
Falta el paquete de Dawn para Windows x64 con su sha256 en `port/src/gfx/CMakeLists.txt`, que ahora da FATAL_ERROR fuera de linux-x86_64.
Hay que probar los parches de `patches/aurora/`. SDL3 y libpng salen de MSYS2. El `dlsym(RTLD_NEXT,"SDL_ShowWindow")` de la ventana oculta
(`aurora_comun.cpp:51`) se rediseña: una bandera propia antes de crear la ventana (`SDL_WINDOW_HIDDEN`) en vez de interceptar. Fuera en Windows:
`monitor.c` (Hyprland) y `vblank.c` (DRM, que ya cae al reloj).

### El lockstep en Windows
Ahora `tools/verify/lockstep.sh` es bash de Linux (`flock`, `setarch -R`, `systemd-run`, `timeout`). Propuesta: **`tools/verify/lockstep_win.py`**, un ejecutor mínimo
en Python que, por cada escenario de `build/ref_t918a/rev/lote_real.txt` (los sg4_*), corre `scon4-core` sin ventana con el mismo entorno
(`SCON4_PAD_LOG`, la fila del guion…). Deja la salida con la misma estructura de `SAL/` y llama a **`tools/verify/lockstep.py` sin cambios** para comparar.
Python de MSYS2 o el de Windows, sin bash. Las referencias ya están en `build/ref_t918a/{rev,sonido}`, con 75 escenarios, 41 de ellos sg4_*.
**(U)** ¿Hace falta la G4NJDA en Windows para los 75, o basta con los 41 sg4_*? Propuesta: basta con los sg4_*.

## Verificación (puertas)

- Cada tramo: `cmake --preset win-mingw` + compilación limpia, y los ctest que apliquen en Windows.
- **W1** (corregida el 11/12/26, decisión del usuario): el lockstep sin ventana en Windows con **los 75 escenarios IGUAL** frente a
  `build/ref_t918a/rev`, G4NJDA incluida. Cuentan las columnas 1-6 de `SCON4_PAD_LOG` y el `rc` normalizado como en Linux. El registro
  se lee en binario, sin traducir los finales de línea. Con el `.exe` y sin depuración. `lockstep_win.py` comprueba más que eso:
  `sin0` byte a byte y `sin` con las columnas 1-7, la 8 y la FIFO. Linux, por su parte, vuelve a pasar 75/75 IGUAL y `check.sh` con cada cambio común que llegue.
<!-- RKO (11/12/26 21:13) — decisión del usuario (11/12/26): red local por retardo en F10, tras T10.6, como base del rollback de F11 -->
- **WR** (red local): una partida de SCON4 entre EtrOS (Linux) y el PC con Windows por la LAN, por retardo, jugada por el usuario de principio
  a fin sin desincronías (el detector de T10.9 a cero), y el lockstep de los 75 igual que antes (la red apagada no cambia nada).
- **W3**: `--sonido` IGUAL frente a `build/ref_t918a/sonido`.
- Después de cada actualización de GCC: la prueba de SSO (automática al configurar) y la regresión corta.

## Plan de tramos (propuesta; horas orientativas)

| Tramo | Contenido | h | Depende de | Puerta |
|---|---|---|---|---|
| T10.0 | Cadena, repo, primer intento de compilar, esta ADR | 4 | — | hecho 11/12/26 |
| T10.1 | Capa de plataforma (`port/src/win32/`), fuera `-rdynamic`/`dladdr`/`execinfo`, débiles de PE → `PROVIDE`, y además corrutinas Win64 + TEB + VEH. Primer enlace de `scon4-core` | 3 | T10.0 | hecho 11/12/26: enlaza, ctest 107/143 |
| T10.2 | Las pruebas que fallaban, menos las de Python (fork por repetición, modo binario, temporizador a 1 ms, `%APPDATA%`, DOL extraído…); `long` LLP64 revisado | 3 | T10.1 | hecho 11/12/26: ctest 132/143, solo fallan las de Python |
| T10.3 | Las 11 pruebas de Python y entorno; arranque sin ventana y el ejecutor del lockstep en Windows; primeros sg4_* | 3-4 | T10.2 | hecho 11/12/26: ctest sin fallos (136 + 5 saltadas + 2 desactivadas), lockstep SG4JDA 41/41 IGUAL (sin0 byte a byte, sin) |
| T10.4 | Los 75 IGUAL (W1 corregida); los encargos de Linux de T10.3: los débiles comprobados en PE, `dolsyms` fuera, libm, avisos y versiones congeladas | 3-4 | T10.3 | **W1**: 75/75 IGUAL ×2, hecho 11/12/26 |
| T10.5-6 | Dawn para Windows, aurora, ventana, mando SDL3, menú F10, rutas `%APPDATA%\scon4\` | 6-8 | W1 | **W2** (con el usuario); T10.5 (la ventana con Dawn/D3D12) hecho 11/12/26; T10.6 lo automático hecho 11/12/26; **W2 superada con el usuario 12/12/26** (`docs/f10/w2-windows.md`, «Resultado») |
| T10.7 | **Red local (R0):** las entradas por UDP en cada frame, retardo fijo de 2-3 frames, enganche en `PADRead`; sockets POSIX en Linux, Winsock en `port/src/win32/` | 4-5 | W2 | — (Windows: `red_udp_win32.c` y el cortafuegos, 11/12/26; la parte común de Linux pasa `red_dos` en Windows, 12/12/26) |
| T10.8 | **Red local (R1):** arranque sincronizado (versión del binario, hash de la ISO, opciones; las dos partidas desde el mismo estado) | 2-3 | T10.7 | — (Linux, `e309c90`; en Windows pasan todos los casos y el hash del primer frame es el de EtrOS, 12/12/26) |
| T10.9 | **Red local (R2):** detector de desincronías: hash de la RAM de consola cada N frames; si difieren, volcado en los dos lados y diagnóstico con las herramientas del lockstep (Linux) | 2-3 | T10.8 | — (Linux, `c7fd251`; en Windows pasan todos los casos, hash 2,5 ms de media, y el volcado de Windows está en `de-windows/t109/` para `red_desinc.sh`, 12/12/26) |
| T10.10 | **Red local (R3):** menú mínimo «Crear partida / Unirse por IP» en el menú F10; regla del cortafuegos de Windows | 2-3 | T10.9 | — (Linux, `d06049f`; en Windows `plat_relanzar`, la IP local y `cortafuegos.bat`, perfil Pública; pasan todos los casos de `red_menu_win.py`, 12/12/26) |
| T10.11 | **Red local (R4):** prueba real EtrOS ↔ PC con Windows (y la Deck) en la LAN del usuario, jugada por él | 1-2 | T10.10 | **WR** (con el usuario): <!-- RKO (12/12/26 19:19) -->**superada 12/12/26**: EtrOS ↔ Windows y EtrOS ↔ Deck, 0 distintas; la pérdida Windows → EtrOS de la 2.ª (13,7 %) sin explicar, su repetición se deja (usuario) |
| T10.11b | <!-- RKO (12/12/26 19:19) -->**Red local:** buscar las partidas de la LAN desde la pestaña Red (sin escribir la IP; anticipo de la lista del online). Petición del usuario | 1-2 | T10.10 | hecho 12/12/26 (Linux `c79aaf8`, Windows `554fc6d`, merge `5a24f8c`); probado con el usuario EtrOS ↔ Deck ↔ Windows |
| T10.12 | Sonido (SDL3) y tarjeta; `--sonido` IGUAL | 3 | WR | **W3**: <!-- RKO (17/12/26 09:28) -->**superada 17/12/26**: `--sonido` 75/75 IGUAL ×2 (`sin0` byte a byte); escucha y tarjeta con el usuario; crepitación de Kyuubi Chamber = el escenario (común, aceptada) |
| T10.13 | Paquete: zip con el `.exe` y las DLL de UCRT64 (SDL3, libpng, zlib, libgcc, winpthread) y su licencia en `docs/PROVENANCE.md`; prueba en un Windows limpio | 3 | W3 | **W4**: el usuario juega. <!-- RKO (17/12/26 10:29) -->Partido en a y b (plan 0955). **T10.13a hecho 17/12/26** (`058d8cd`): lanzador, UTF-8, `construir.sh`, licencias; probado sin MSYS2 y con rutas no ASCII. <!-- RKO (17/12/26 11:28) -->**T10.13b hecho 17/12/26: W4 superada** (jugado con el paquete; red contra EtrOS en los dos sentidos, 0 distintas; Sandbox: avisos de VC++ y de Vulkan) |
| T10.14 | Cierre de F10: `docs/f10/cierre.md`, velocidad medida y pendientes. <!-- RKO (12/12/26 19:23) -->**Limpieza del manual y del croquis** (petición del usuario, 12/12/26: hay mucho elemento redundante) | 2-3 | W4 | **W5**. <!-- RKO (17/12/26 15:04) -->**Hecho 17/12/26** (Windows: regresión final 75/75 sin y con sonido, velocidad; Linux: `cierre.md` y limpieza) |

### Red local por retardo (T10.7-T10.11)
<!-- RKO (11/12/26 21:13) -->Decisión del usuario (11/12/26): aprovechar la colaboración Linux-Windows para un **juego en red local por retardo** (2 jugadores,
solo SCON4), **después de T10.6** (hace falta ventana y mando en Windows) y **antes del paquete**, para que el zip de F10 lo lleve. Es la base de F11:
hereda el transporte, el protocolo de entradas, el arranque sincronizado, el detector de desincronías y el menú (semilla de los menús en línea de
la ADR 005). F11 añadirá guardar/restaurar el estado, la predicción y la resimulación. Lo que se busca encontrar aquí, donde depurar es fácil:
estado de juego fuera de la RAM de consola (hilos, relojes, semillas de la hora) y el cortafuegos. Reparto: el C común y el detector, Linux; Winsock
y el cortafuegos, Windows; la prueba real, el usuario. Sin red, todo como antes (el lockstep no la toca). Orientativo: 11-16 h.

## Riesgos principales

1. **Corrutinas y TEB**: un fallo solo aparece con marcos grandes (`__chkstk`) o con excepciones, lejos del salto. Hay que probarlo con una función de más de 4 KB de pila dentro de una corrutina.
2. **Renombrados según el host** (`terminate`, arriba): divergencia callada de la tabla de funciones. Se resuelve antes de W1, con Linux.
3. **La CRT de UCRT frente a glibc en lo que toque la simulación**: la libm (`sin`, `cos`, `pow`… si alguna llega al estado) puede dar otros bits.
   El port ya usa su propia matemática de MSL para lo que importa (`msl_math.c`), pero hay que comprobar que **nada de la simulación llama a la libm del host**.
   Pregunta para Linux: ¿hay una lista de las funciones de la libm del host que llegan al estado?
4. **MSYS2 se mueve**: un `pacman -Syu` puede cambiar GCC. Se mitiga con la prueba de SSO al configurar y fijando la versión del paquete (W4).
5. **Velocidad**: sin medir. El Zen 3+ debería ir sobrado si Linux va a 60 en la Deck (Zen 2).
6. **Débiles de PE** (T10.1): arreglado con `PROVIDE`, pero cualquier `__attribute__((weak))` nuevo en código común volverá a portarse mal en
   Windows sin avisar. Pregunta para Linux: ¿se puede comprobar en `check_dolsyms.py`, o prohibir `weak` fuera de `gen/`?

## Preguntas para la sesión de Linux

1. El renombrado de `terminate` y la propuesta de una lista común de nombres del host (código común: lo decide e integra Linux).
2. ¿Los 106 `-Wscalar-storage-order` salen también con GCC 16 en Linux?
3. ¿Qué funciones de la libm del host llegan al estado de la simulación (riesgo 3)?
4. Revisar los dos arreglos de T10.0 (`gen_guest.py` y `gxcola.c`). En Linux no deberían cambiar nada: `gen/` byte a byte igual, 75/75 IGUAL.
5. Revisar T10.1. Lo que toca código común está todo detrás de `_WIN32`/`WIN32` o de `--coff`: `coro.c`, `guestmem.c`, `dibujo_copia.c`,
   `tarjeta.c`, `test_coro.c` (solo `(void)argc, (void)argv` fuera de `_WIN32`), `gen_guest.py` y `port/CMakeLists.txt`. En Linux, `gen/`
   tiene que salir byte a byte igual y el resultado tiene que ser 75/75 IGUAL.
6. T10.2 toca cuatro ficheros comunes, todos detrás de `_WIN32`: `test_tarjeta_disco.c`, `test_audio.c`, `test_iso_buscar.c` y `fpk_dump.c`.
   Además añade `EXTERN(gfn_table)`, solo con `--coff`.
7. T10.3 toca código común **sin** `_WIN32` en un caso: los 7 scripts de Python que lanzan otro Python añaden `*UTF8` a la orden,
   y `UTF8` está vacía si el padre no está en modo UTF-8, que es lo que pasa en Linux con `-I`. `port/CMakeLists.txt` cambia
   `python3` por `${SCON4_PY}`, que en Linux vale `python3`, y la prueba `lockstep` lleva un `if(WIN32)`. `gen_guest.py --coff` ya no
   escribe `EXTERN(gfn_table)`: ahora lo hace el enlace de WIN32. En Linux, `ctest` tiene que salir igual y `gen/`, byte a byte.
8. ¿El `PROVIDE`/`.weak` delante de las bibliotecas le pasa también al enlace de ELF? Allí el stub es débil y la definición fuerte
   de una biblioteca ya extraída gana. Pero una función portada que **solo** esté en una biblioteca que nadie más saca se queda en el
   stub. Es lo que arreglan las listas `--undefined` de `SCON4_CARD_EXI` y las demás. En Windows ahora basta con el orden.
