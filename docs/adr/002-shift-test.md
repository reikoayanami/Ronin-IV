<!-- RKO (26/09/26 10:00) -->
# ADR 002 — Prueba de desplazamiento (reubicabilidad del DOL)

- **Estado:** aceptado con una incidencia abierta (26/09/26, T2.6).

## Contexto
Las funciones decompiladas que no queden byte a byte (NONMATCHING) cambian de tamaño y mueven todo el código
posterior. Hay que comprobar que las relocaciones de dtk bastan para que el juego funcione con el código movido.

## Método
`python configure.py --non-matching --shift-test [--shift-at m_game|text_end]` enlaza `src/tests/shift/pad.c`
(64 `nop` = 0x100 B, con `#pragma force_active on`) en una posición del orden de enlace
(`link_order_callback` en `configure.py`). `tools/shift_test.sh` construye `build-shift/`, monta un árbol de disco
con el `main.dol` desplazado y lo arranca en Dolphin con un perfil propio (`build-shift/dolphin-user`).

## Resultados (G4NJDA, Dolphin 2606, mismo perfil en todas las pruebas)

| Variante | Qué se mueve | Resultado |
|---|---|---|
| `m_game` (antes de `game/m_game.c`, 0x8000B420) | todo el código posterior, datos, bss y arena (+0x100) | Arranca, menús y **combate OK**; **partículas de polvo con cuadros blancos** |
| `text_end` (tras el último objeto de código) | solo datos, bss y arena (+0x100); el código no se mueve | **Todo OK**, polvo incluido |
| ISO original | nada | Todo OK |

Comprobaciones estáticas del DOL desplazado (`m_game`):
- **10 752/10 752** punteros alineados en secciones de datos hacia la zona desplazada, relocalizados. Los 2
  "no relocalizados" (0x800301FA y 0x801301FA) no están alineados: son datos, no punteros.
- **Direcciones literales en código** (asm de dtk, `lis` sin símbolo) hacia la zona desplazada: solo
  - 24 en la tabla de vectores de MetroTRK (`gap_00_800034AC_init`, `lis/ori` → `TRKInterruptHandler`; se usa
    solo con depurador, pero hay que declarar esas relocs con `add_relocations`);
  - máscaras que parecen direcciones (`pp->kind & 0x80100000` en `psDispParticles`, `0x8000FFFF` en runtime).
- Direcciones físicas GX (0x00xxxxxx) en datos: solo `GXTexRegionAddrTable` (TMEM) y enteros; ninguna apunta a
  un objeto del DOL.
- `Sys/GameSettings/G4NJDA.ini` de Dolphin: solo un Action Replay desactivado sobre datos.

## Decisión
El DOL **es reubicable para casi todo**: las relocaciones de dtk son correctas en datos y código. Queda una
**incidencia abierta**: algo en el sistema de partículas o efectos depende de la dirección del código.

**Hipótesis principal (sin verificar):** ficheros del disco (efectos/partículas en FPK comprimido con PRS)
guardan **direcciones absolutas de funciones del DOL** (callbacks), que dtk no puede relocalizar. Encaja con
que falle al mover código y no al mover datos.

## Consecuencias y pendientes
- **Antes de enlazar NONMATCHING que muevan código de efectos o partículas (F5):** localizar la causa, bien
  descomprimiendo los FPK de efectos y buscando punteros a funciones del DOL (tabla de direcciones de
  `symbols.txt`), bien bisecando la posición del relleno entre `game/m_game.c` y el final de `.text`.
- Si se confirma la hipótesis: fijar esas funciones en su dirección original (orden de enlace o sección propia)
  o traducir los punteros al cargar los ficheros en el port nativo.
- Añadir `add_relocations` para los 24 `lis/ori` de la tabla de vectores de MetroTRK.

## Otras lecciones del tramo
- **wibo 1.2.0 rompe `sjiswrap`** (`PeLoaderErr(GetProcAddressFail)`): se vuelve a **wibo 1.0.3** (pin de la
  plantilla), que compila (MWCC + sjiswrap) y enlaza (GC/1.3.2, hash exacto) correctamente.
- La plantilla solo aplica `link_order_callback` si `build/<v>/config.json` ya existe al configurar, y con `.rsp`
  ninja no reenlaza al cambiar la lista de objetos: `tools/shift_test.sh` configura dos veces y borra el ELF.
- El linker CodeWarrior elimina funciones no referenciadas: el relleno necesita `#pragma force_active on`.
