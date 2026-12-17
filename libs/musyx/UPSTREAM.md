<!-- RKO (26/09/26 08:54) -->
# libs/musyx
Importado de https://github.com/AxioDL/musyx @ dc56c921528821209a8b53029114e5443435f40d (MIT, ver LICENSE).
- `src/musyx` (runtime, efectos, txwin) e `include/musyx`. Sin el backend de PC (`hw_pc*`) ni el depurador.
- Se compila con `MUSY_TARGET=MUSY_TARGET_DOLPHIN`; la versión (2.0.x) se fija en configure.py.
- `runtime/hardware.c` renombrado a `HARDWARE.C` (nombre de la TU en el mapa de GNT4; MWCC nombra el .o como la fuente).
- `compat/`: cabeceras propias mínimas (stdint.h en C, dolphin/arq.h → ar.h) para compilar con el SDK de tp.
