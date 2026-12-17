<!-- RKO (26/09/26 09:20) — generado por tools/hsd_reference.py; no editar a mano -->
# Referencia HSD (sysdolphin) + HVQM4: GNT4 frente a Kirby Air Ride

Comparado con [wowjinxy/KAR](https://github.com/wowjinxy/KAR) @ `cb94b157612a` (GKYE01).

> **Solo referencia; no se copia código.** El `src/sysdolphin` de KAR procede de `doldecomp/kar`, que no tiene
> licencia (tampoco `doldecomp/melee`, con el mismo HSD). Está pedido permiso: `docs/permissions/doldecomp-kar.md`.
> Mientras no llegue, el HSD se decompila en F5 con C propio (GPL-3.0-or-later).

**Mismo tamaño** = misma función con el mismo nombre y el mismo tamaño en KAR: casi seguro es el mismo código
(la misma versión de la librería). Son los candidatos más rápidos de F5. **KAR** es el estado de esa TU en el
configure.py de KAR (`Matching` = su fuente reproduce el binario de KAR).

| TU de GNT4 | funciones | con nombre en KAR | mismo tamaño | bytes | % bytes mismo tamaño | KAR |
|---|---:|---:|---:|---:|---:|---|
| `sysdolphin/particle/particle.c` | 18 | 6 | 4 | 5236 | 13 % | NonMatching |
| `sysdolphin/particle/psinterpret.c` | 16 | 2 | 1 | 15556 | 1 % | NonMatching |
| `sysdolphin/particle/generator.c` | 13 | 0 | 0 | 10428 | 0 % | NonMatching |
| `sysdolphin/particle/psdisptev.c` | 3 | 0 | 0 | 2068 | 0 % | — |
| `sysdolphin/particle/psappsrt.c` | 9 | 1 | 1 | 1160 | 13 % | — |
| `sysdolphin/particle/pslist.c` | 6 | 2 | 2 | 1808 | 18 % | NonMatching |
| `sysdolphin/baselib/dobj.c` | 15 | 15 | 15 | 1692 | 100 % | Matching |
| `sysdolphin/baselib/tev.c` | 25 | 21 | 14 | 3396 | 55 % | NonMatching |
| `sysdolphin/baselib/aobj.c` | 17 | 17 | 17 | 10304 | 100 % | Matching |
| `sysdolphin/baselib/cobj.c` | 54 | 50 | 44 | 10352 | 49 % | NonMatching |
| `sysdolphin/baselib/fobj.c` | 12 | 12 | 12 | 7560 | 100 % | NonMatching |
| `sysdolphin/baselib/jobj.c` | 53 | 52 | 50 | 22996 | 92 % | NonMatching |
| `sysdolphin/baselib/controller.c` | 9 | 8 | 3 | 6660 | 49 % | NonMatching |
| `sysdolphin/baselib/rumble.c` | 8 | 7 | 3 | 1884 | 61 % | NonMatching |
| `sysdolphin/baselib/spline.c` | 5 | 5 | 5 | 2624 | 100 % | NonMatching |
| `sysdolphin/baselib/mtx.c` | 18 | 18 | 13 | 6232 | 46 % | NonMatching |
| `sysdolphin/baselib/util.c` | 3 | 2 | 2 | 460 | 65 % | Matching |
| `sysdolphin/baselib/objalloc.c` | 6 | 5 | 5 | 1336 | 96 % | NonMatching |
| `sysdolphin/baselib/robj.c` | 27 | 23 | 23 | 8164 | 98 % | NonMatching |
| `sysdolphin/baselib/id.c` | 6 | 6 | 6 | 652 | 100 % | Matching |
| `sysdolphin/baselib/wobj.c` | 16 | 16 | 16 | 2264 | 100 % | Matching |
| `sysdolphin/baselib/fog.c` | 11 | 11 | 9 | 2232 | 62 % | NonMatching |
| `sysdolphin/baselib/perf.c` | 1 | 1 | 1 | 92 | 100 % | NonMatching |
| `sysdolphin/baselib/list.c` | 9 | 9 | 9 | 712 | 100 % | Matching |
| `sysdolphin/baselib/object.c` | 1 | 1 | 1 | 68 | 100 % | Matching |
| `sysdolphin/baselib/memory.c` | 6 | 6 | 6 | 360 | 100 % | Matching |
| `sysdolphin/baselib/shadow.c` | 14 | 12 | 9 | 4036 | 48 % | NonMatching |
| `sysdolphin/baselib/archive.c` | 9 | 5 | 5 | 2704 | 35 % | Matching |
| `sysdolphin/baselib/random.c` | 3 | 3 | 3 | 196 | 100 % | Matching |
| `sysdolphin/baselib/bytecode.c` | 1 | 1 | 0 | 5576 | 0 % | NonMatching |
| `sysdolphin/baselib/class.c` | 15 | 14 | 14 | 3112 | 97 % | Matching |
| `sysdolphin/baselib/hash.c` | 1 | 1 | 1 | 256 | 100 % | NonMatching |
| `sysdolphin/baselib/texp.c` | 22 | 22 | 21 | 12728 | 94 % | — |
| `sysdolphin/baselib/texpdag.c` | 5 | 5 | 5 | 4152 | 100 % | NonMatching |
| `sysdolphin/baselib/texpopt.c` | 6 | 6 | 6 | 10720 | 100 % | — |
| `sysdolphin/baselib/debug.c` | 3 | 3 | 3 | 396 | 100 % | — |
| `hvqm4/dec/hvqm4dec.c` | 36 | 28 | 28 | 22464 | 69 % | — |
| `hvqm4/decsnd/HVQM4Adpcm.c` | 2 | 2 | 2 | 1156 | 100 % | — |
| `hvqm4/decsnd/HVQM4Pcm16.c` | 2 | 2 | 2 | 424 | 100 % | — |
| `hvqm4/decsnd/HVQM4Adp8x.c` | 1 | 1 | 1 | 248 | 100 % | — |
| `hvqm4/decsnd/HVQM4DecSnd.c` | 4 | 4 | 4 | 660 | 100 % | — |
| **Total** | **491** | **405** | **366** | **195124** | **64 %** | |

## Lectura
- `baselib` (dobj, aobj, fobj, jobj, robj, wobj, spline, list, memory, class, texp*, id…) es casi idéntico
  al de KAR: es la misma generación de HSD. Es lo primero que se decompila en F5.
- `particle` (generator, psinterpret, psdisptev) difiere mucho: la versión de GNT4 es otra; se trabaja desde cero.
- `bytecode.c` difiere en tamaño; `cobj`, `mtx`, `tev`, `controller`, `shadow` y `archive` se parecen a medias.
- HVQM4: KAR solo tiene el reproductor (`HVQM4PlayerDx.c`); el decodificador de GNT4 coincide en nombre y
  tamaño con los símbolos de KAR, pero en KAR tampoco hay fuente (está en asm).
- Compilador de KAR para estas TU: GC/1.3.2 con `-O4,p -fp_contract on -inline all -I- -cwd source` (el mismo
  compilador que el juego de GNT4; se comprobará en F5 con `tools/cc_sweep.py`).
