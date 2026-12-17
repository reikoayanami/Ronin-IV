<!-- RKO (18/11/26 23:36) — T8.10 (A): el oráculo híbrido de MusyX (de build/t89/c/, T8.9 C), versionado -->
# El oráculo de MusyX en contexto

Compara el C de MusyX del port con su asm interpretado jugando de verdad (`SCON4_SONIDO=1`; hasta T8.13 hacía falta además `SCON4_MUSYX=c`: <!-- RKO (19/11/26 15:50) — T8.14 (D) -->desde T8.14 el interruptor no existe y el sonido encendido es el C de MusyX). Detalle en `docs/f8/musyx.md` §1.5.

| Fichero | Qué es |
|---|---|
| `hibconstruir.sh DESTINO` | el árbol híbrido privado: árbol de trabajo + `tools/pad/hibrido.patch` + `hibrido_scon4.diff` + `hib_parches.py` + `hib_prep.py`, y su `scon4-core` en `DESTINO/build/port-linux-gcc/`. `DESTINO` dentro de `build/` (uno por agente; un cerrojo por destino) |
| `bateria.sh [--hib] [--asm] [--amplia \| --escenarios TSV] [--solo a,b] [--ref DIR] [--lista TSV] BIN SALIDA` | los 11 escenarios de `escenarios.tsv` (con `--amplia`, los 30 de `escenarios_amplia.tsv` y `--ref` por defecto `build/musyx_ref_t815`), hash por frame y `MUSYX-FIN` (de `mfin.so`, que compila en `SALIDA`), y `compara.py` frente a `--ref` |
| `escenarios_amplia.tsv` | <!-- RKO (19/11/26 17:26) — T8.15 (C) -->la batería ampliada: los 11 de `escenarios.tsv` (mismas filas) + 19 de los 75 de T5.80 a longitud entera (30); con `--amplia` |
| `compara.py REF OTRA [--escenarios TSV]` | IGUAL/DISTINTO por escenario (primer frame y columna) y qué funciones de las listas (`build/t8*/orq/lista_*.tsv`) quedan en stub o interpretadas |
| `sonido_sin_musyx.sh A B SALIDA n…` | con `SCON4_SONIDO=1`, dos binarios iguales en escenarios de T5.80 (hasta T8.13 eso era «encendido con los shims»; desde T8.14, el C de MusyX) |
| `mfin.c` | LD_PRELOAD: al salir, FNV de la ARAM de MusyX, su .bss/.sbss/.sdata y la DSP virtual |

- <!-- RKO (19/11/26 17:26) — T8.15 (C) -->**La batería ampliada (T8.15): `--amplia`**, 30 escenarios (`escenarios_amplia.tsv`: los 11 + 19 de los 75 de T5.80, los largos a longitud entera) frente a **`build/musyx_ref_t815`** (`--asm` de HEAD de T8.14, dos pasadas iguales; sus 11 primeros son iguales a `build/musyx_ref_t814`). Sin `--amplia` todo sigue igual (los 11 y `build/musyx_ref_t814`): para los tramos rápidos. Para cierres que toquen MusyX o el audio, la ampliada.
- <!-- RKO (19/11/26 16:13) — T8.14 -->**Desde T8.14 la referencia es `build/musyx_ref_t814`** (`--asm` del árbol completo de T8.14, dos pasadas iguales): con el sonido encendido el juego arranca en estéreo (SRAM como Dolphin, `sndOutputMode(1)`), así que la mono de T8.13 difiere desde el frame 1. Ya no hay `SCON4_MUSYX`: el sonido encendido es el C de MusyX.
- <!-- RKO (19/11/26 11:28) — T8.13 -->**En T8.13 la referencia era `build/musyx_ref`** (`--asm` del árbol de T8.13, dos pasadas iguales; se conserva hasta T8.15). La de T8.9 (`build/t89/c/ref`) llevaba dentro el efecto de dos stubs UNIMPL llamados desde la interrupción de audio sobre la guarda `seq_handler_check` (`docs/f8/musyx.md` §7): **si un stub UNIMPL que se alcanza desde una interrupción pasa a tener C, la referencia puede moverse; se regenera con `--asm`**. Antes:
  **La referencia era `build/t89/c/ref`** (MusyX entero desde el asm, `--asm`, dos pasadas iguales; se conserva hasta T8.15): es el `--ref` por defecto. `build/t89/` es de solo lectura y los guiones no escriben en ella.
- **El semáforo**, en la variable `SLOT` (p. ej. `SLOT=build/t810/slot.sh`); sin ella, sin semáforo (la batería lanza como mucho 3 a la vez).
- Sin ventana ni sonido (`SDL_AUDIO_DRIVER=dummy`), sin `SCON4_TARJETA` y con un `SCON4_ENTRENO_INI` vacío.

```
SLOT=build/t810/slot.sh tools/musyx/oraculo/hibconstruir.sh build/t810/a/hib
SLOT=build/t810/slot.sh tools/musyx/oraculo/bateria.sh --hib build/t810/a/hib/build/port-linux-gcc/scon4-core build/t810/a/bat1
# T8.15: la ampliada (30) frente a build/musyx_ref_t815
SLOT=build/t815/slot.sh tools/musyx/oraculo/bateria.sh --hib --amplia build/t815/c/hib/build/port-linux-gcc/scon4-core build/t815/c/bat1
```

- <!-- RKO (19/11/26 15:50) — T8.14 (D) -->**Desde T8.14 el sonido encendido arranca en estéreo** (la SRAM inicial de Dolphin y `OSSetSoundMode`, `os/sram.c`): la batería ve `sndOutputMode(1)` desde el arranque y `build/musyx_ref` (mono) ya no vale; la referencia `--asm` con el modo de sonido es `build/t814/d/ref_modo` hasta que el orquestador decida.
