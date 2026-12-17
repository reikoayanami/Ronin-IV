<!-- RKO (26/09/26 11:15) -->
# Estado de la RAM en el entry del DOL (Dolphin 2606, HLE) — T4.2

Volcados: `tools/oracle/gdb_dump.py orig/<v>/<v>.iso dumps/<v>_entry_mem1.raw` (stub GDB de Dolphin en headless,
con usuario aislado `build/dolphin-user`; el stub arranca parado en el entry 0x80003154 con r1=0x81566550).
Tarda unos 4 min por versión (`TCP_NODELAY` es imprescindible: sin él tarda 4 veces más). No se versionan (`dumps/` está en `.gitignore`).

`port/tests/test_dolload` (ctest y `tools/check.sh` [5]) compara la carga del port con el volcado:
**las secciones del DOL (2 246 752 B) y el bss coinciden byte a byte en G4NJDA y SG4JDA.**
El resto de diferencias (~107 KB en 12 regiones) es lo que preparan el IPL y el apploader. Esto es lo que tendrá que
reproducir el port (T4.4, arranque del SO).

**Reproducido en T4.4 s1** (`port/src/boot.c`, `boot_from_iso`): con el test `test_boot`, **toda la MEM1 coincide con el
volcado** en G4NJDA y SG4JDA salvo las filas marcadas «No» (y la base de tiempos). El FST va en
`(0x81800000 − tamaño máx.) & ~0x1F`, bi2 0x2000 B por debajo y arena hi = FST.


| Región | Qué es | ¿El port lo necesita? |
|---|---|---|
| 0x80000000–0x8000001F | Cabecera del disco (`G4NJDA`/`SG4JDA`, maker, versión…) | Sí: copiar de la ISO (0x0–0x20) |
| 0x80000020 = 0x0D15EA5E | Magic de arranque normal | Sí |
| 0x80000024 = 1 | Versión de la BootInfo | Sí |
| 0x80000028 = 0x01800000 | Tamaño de memoria física (24 MiB) | Sí |
| 0x8000002C = 0x10000006 | Tipo de consola (retail + dev kit HW2) | Sí (valor de Dolphin) |
| 0x80000030 = 0 / 0x80000034 = 0x817FCC00 | Arena lo (0 → la calcula OSInit desde `_stack_end`) / arena hi | Sí |
| 0x80000038 = 0x817FCC00, 0x8000003C = 0x33E7 | Puntero al FST y tamaño máx. (SG4JDA: FST mayor, empieza en 0x817FC140) | Sí: cargar el FST de la ISO arriba de MEM1 |
| 0x800000D0 = 0x01000000 | Tamaño de ARAM (16 MiB) | Sí |
| 0x800000EC = 0x81800000, 0x800000F0 = 0x01800000 | Techo de memoria para el debugger / tamaño simulado | Sí |
| 0x800000F4 = 0x817FAC00 | Puntero a bi2.bin (0x2000 B de la ISO en 0x440) | Sí |
| 0x800000F8 = 0x09A7EC80, 0x800000FC = 0x1CF7C580 | Reloj de bus (162 MHz) y de CPU (486 MHz) | Sí (OSInit y las temporizaciones los leen) |
| 0x80000300 / 0x800/ 0xC00 = `rfi` (0x4C000064) | Stubs de excepción del HLE | No (el port no tiene excepciones PPC) |
| 0x80001804 = "STUBHAXX" | Marca del stub de debugger de Dolphin | No |
| 0x800030D4–0x800030DF | Tiempo de arranque / base de tiempos (varía en cada arranque) | Valor fijo en el port (RTC determinista, plan F4.7) |
| 0x81200000–0x8121DE20 | Código y datos del apploader | No |
| 0x812FFF80–0x81300010 | Pila del apploader | No |
| 0x815664E0–0x81566550 | Marcos de pila del HLE por debajo de r1 inicial | No |
| 0x817FAC00– (bi2) y 0x817FCC00– (FST) | bi2.bin y FST | Sí (ver arriba) |
