<!-- RKO (26/09/26 11:40) -->
# Compilador y linker del código de juego (T3.1)

## Decisión
- **Compilador del juego:** `GC/1.3.2` (mwcceppc, CodeWarrior GC 1.3.2) con los flags base de `configure.py`
  (`-O4,p -inline auto -fp_contract on -str reuse …`). Las TU con nombres *mangled* (`seq_*`, `slib_*`, `m_game`…)
  se compilan como **C++** (`-lang c++`, `-Cpp_exceptions off -RTTI off`); el resto como C.
- **Linker:** `GC/1.3.2` (reproduce `main.dol` G4NJDA y SG4JDA byte a byte).
- **SDK de Nintendo:** precompilado con `GC/1.2.5n` (lo usan todos los decomps; se confirmará en T3.3).
- **HSD (sysdolphin de HAL):** librería precompilada por HAL; su compilador se estudiará en T3.6 (no es el del juego).

## Evidencia
### Barrido de compiladores (`tools/cc_sweep.py`)
Compila cada caso con `GC/1.2.5n, 1.3, 1.3.2, 2.0, 2.5, 2.6, 2.7, 3.0a3` × {C, C++} × {`-O4,p`, `-O4,s`} y compara
con el DOL palabra a palabra (en palabras con reloc, solo el opcode).

| Caso | Resultado |
|---|---|
| 107 borradores m2c (28 TU del juego) | 1.3 = 1.3.2 = 2.0 = 2.5 = 2.6 = 2.7 **idénticos** en todas las funciones salvo `HSD_InitComponent` (HSD, no juego); 10 borradores ya al 100 %; `-O4,p` > `-O4,s` |
| `tests/cc_sweep/SLIB_OSAlloc.c`, `SLIB_OSFree.c` (C) | **100 %** con 1.3–3.0a3 en C `-O4,p`; 1.2.5n no (≈50 %) |
| `tests/cc_sweep/SLIB_FdbSearch__FPc.c` (C++) | **100 %** con 1.3–2.7 en C++ `-O4,p` (tras ordenar declaraciones: afecta a la asignación de registros); 3.0a3 no; 1.2.5n no |

### Linker
Enlazando los 291 objetos actuales: **GC/1.2.5n, 1.3, 1.3.2, 1.3.2r, 2.0, 2.0p1, 2.5 y 2.6 reproducen el DOL**;
GC/2.7 no (redondea `.sdata` a 4: 1 byte distinto en `_rom_copy_info`).

### Conclusión
Rango compatible: **compilador 1.3–2.6, linker ≤ 2.6**, `-O4,p`. Para el código de juego probado son
equivalentes; se fija 1.3.2 (coherente con el linker, con MetroTRK v0.10/MSL de ~2002 y con Kirby Air Ride, HAL).
Si una función solo casa con otra versión, se cambia `mw_version` en esa TU y se anota aquí.

## Uso
```sh
python3 tools/cc_sweep.py                # borradores m2c + casos manuales, todas las combinaciones
python3 tools/cc_sweep.py --hand-only    # solo tests/cc_sweep/*.c (casos exactos escritos a mano)
```
Requiere m2c en `build/tools/m2c` (`git clone https://github.com/matt-kempster/m2c build/tools/m2c`, GPL-3.0).
