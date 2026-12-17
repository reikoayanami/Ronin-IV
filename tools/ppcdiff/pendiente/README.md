<!-- RKO (02/10/26 23:07) — T5.50 -->
<!-- RKO (03/10/26 17:18) — T5.51: integrado en tools/ppcdiff -->
# Arneses privados de ppcdiff pendientes de integrar

**Lo de T5.50 ya está integrado:** lo que dejaron aquí sus revisores está en `tools/ppcdiff` (T5.51) y los parches se
han borrado. Lo que queda pendiente es de T5.51 y está al final («Pendiente de T5.51»).

| Antes (arnés privado) | Ahora | Documentación |
|---|---|---|
| `PD_POKE=addr:val[:mod[:res]]` (`t550_pd_poke_arg.diff`) | `tools/ppcdiff.py … --poke ADDR:VAL[:MOD[:RES]]` | docs/ppcdiff.md, «Memoria y argumentos fijos» |
| `PD_ARG=idx:val[:mod]` (`t550_pd_poke_arg.diff`) | `--arg IDX:VAL[:MOD[:RES]]` | ídem |
| modo «dyn» (`t550_dyn_mode.py`, `t550_pd_variant2.diff`) | `--mode dyn` | docs/ppcdiff.md, «Modos dirigidos» |

Diferencias con los parches:
- `--poke`/`--arg` aceptan además símbolos (`lbl_80245800+0x4CC`), el nombre del parámetro en `--arg` y floats
  escritos como número. Las especificaciones se validan.
- En `--arg`, `IDX` es la posición del argumento contando los float (como `--mode-args`); en `PD_ARG` era el índice
  entre los enteros. Es lo mismo si la función no tiene argumentos float.
- `--mode dyn` añade el papel `dyno` (el objeto `e+0xC`, nombre `o`), y `--mode-args` acepta los nombres automáticos
  (`e`, `slots`, `i`, `v`).

Con la misma semilla, los casos son idénticos a los de los arneses privados (comprobado byte a byte con
`fn_80073F1C`, `fn_800754A8` y `GXLoadTlut`).

Si un agente vuelve a necesitar un arnés privado, puede dejar aquí su parche y una línea en esta tabla para la
siguiente fase de herramientas.

<!-- RKO (03/10/26 17:27) — T5.51 -->
## Pendiente de T5.51

Son arneses privados de los agentes de T5.51. Los `.diff` van contra el `harness.c` de T5.50 (commit 2dd12be), anterior a la
integración de `--poke`/`--arg`/`--mode dyn`. Hay que adaptarlos al arnés actual.

| Fichero | Qué aporta |
|---|---|
| `t551_md_harness.diff`, `t551_md_col_mode.py` | modo «col» (colisiones de huesos de modeldyn: colm2, coli, colmask, colexcl, colpool, coldyn, coln, colr, colq, colm, cole) y entradas de mantisa completa para ver fusiones de FP. fn_80074A14 pasa del 37 % al 99 % |
| `t551_chrB_harness.diff`, `t551_chrB_team_mode.py` | modo «team» (listas lbl_802261C8, GameCfg.chr[], sceneWork+0x3C; papeles tchr/tchr2/tnode/tnode2) |
| `t551_chrB-rev_harness.diff` | PD_STKHASH (compara por hash los punteros a la pila que van a stubs), PD_T128_*/PD_T0_OR, PD_ISO (validar contra el DOL de SG4JDA, con `gmem_scon4=1`) |
| `t551_bytecode_harness.diff`, `t551_bytecode_edge.sh` | modo «bytecode» (PD_BC, PD_BC_PROG, PD_BC_UN/BIN, PD_LOGS) y PD_ZERO (pone a 0 el «zero» de e_log de MSL, lbl_802777C0, que fill_bss ensucia) |
| `t551_diag_harness.diff` | PD_TEAMS (4 centinelas de equipo con nodos ChrNode) |
| `t551_chrA_harness.diff` | forzados de cámara y personaje |
| `t551_vm26_world.sh`, `t551_vm26_f1.poke` | mundo «vm-chr» para grupos de la VM del personaje: chr en VM_REG+0x38 y rival/compañeros coherentes |
| `t551_mut.py` | pruebas de mutación automáticas: sustitución fuera de comentarios, con MUT_FOLLOW/MUT_BASE/MUT_ARGS |

Otros pendientes de la herramienta (de los informes):
- `--stub` no sustituye una función definida en la misma TU, porque `--wrap` solo envuelve referencias indefinidas.
- `proto()`/`argnames()` de tools/ppcdiff.py confunden `call_PSVECDistance` con `PSVECDistance`: hay que usar
  `(?<![A-Za-z0-9_])`.
- `find_tu` no reconoce definiciones de una línea (`void f(...) { cuerpo; }`).
- El comparador da por iguales dos palabras cualesquiera con patrón de NaN: -1 frente a -2 no se detecta en campos enteros.
- `pd_c_ptr` toma por PD_HOSTDATA cualquier palabra de [__executable_start, sbrk), lo que esconde diferencias en argumentos
  `void*` opacos.

<!-- RKO (03/10/26 21:22) — T5.52 -->
## Pendiente de T5.52

La fase de herramientas de T5.52 se dejó para T5.53. Estos son los ficheros de los agentes de T5.52. El `.diff` de partículas
va contra el `harness.c` actual; los `.py` son generadores de mundos y lotes de mutación.

| Fichero | Qué aporta |
|---|---|
| `t552_particle_args_harness.diff` | Más de 8 argumentos float (EABI: los que desbordan van a la pila en orden de parámetros, f32 en 4 B, con un contador común para enteros y floats). Sin esto, psGenerateParticle y sus llamadores salen «no soportados» |
| `t552_gen_world.py`, `t552_gen_part.py` | Mundos de generadores: listas vivas y libres, AppSRT, ids, JObj y la CObj de psCamera. Candidatos a `--mode gen` |
| `t552_psi_run.py`, `t552_psi_batch.py`, `t552_psi_mut.py` | Mundo de partícula, generador, AppSRT y tablas; 33 programas dirigidos y 22 mutaciones de psInterpretParticle0. Candidato a `--mode ptcl` |
| `t552_cam_harness.diff`, `t552_cam_ppcdiff_py.diff` | MAXFIX 64 → 512 y PD_RETFIX=NOMBRE:VAL[:MOD] (fijar el retorno de un stub en los dos lados) |

Otros pendientes vistos en T5.52:
- El tope MAXFIX = 64 de `--poke`/`--arg` se queda corto con programas y listas largas.
- `--stub` no acepta funciones sin prototipo en la TU (HSD_ObjFree al seguir HSD_SListRemove).
- Los floats aleatorios son triviales (0, 1, 0,5, 2…): no distinguen fmadds de fmuls+fadds ni el número de pasos de Newton. Hace
  falta mezclar floats de mantisa completa.
- `ppcdiff_all` debería seguir los generadores fn_8002C794 y fn_8002C7D0 en el grupo 0x26 (si no, agota 20 M de pasos).

<!-- RKO (04/10/26 11:06) — T5.53 -->
## Integrado en T5.53

La fase de herramientas se hizo en una copia privada y se integró al final. Con la misma semilla, los casos aleatorios no cambian:
comprobado con fn_80030E48, SEQ_RegCMD1, seq_opcode_group_21 y fn_80076330. Se han borrado los ficheros integrados; detalle en
docs/ppcdiff.md.
- Más de 8 argumentos float o enteros (en la función y en los stubs), MAXFIX 512, `--retfix` y `PPCDIFF_ROOT`.
- Modos nuevos:
  - `--mode col`: colisiones de huesos de modeldyn;
  - `--mode team`: listas de equipo; con `--mode-opt t0or=…` y `t128_N=…`;
  - `--mode bytecode`: HSD_ByteCodeEval; con `--mode-opt prog/un/bin/dump` y `--logs`;
  - `--mode vmchr`: grupos de la VM del personaje;
  - `--mode gen`: generadores de partículas;
  - `--mode ptcl`: partícula y psInterpretParticle0. Los programas de `t552_psi_batch.py` valen con `prog=…`.
- `tools/mut.py` (mutación automática).
- Arreglos de proto()/argnames() y find_tu, `--stub` sin prototipo, `--strict-nan`, `--hard-floats`, y el «zero» de e_log a 0.

Sigue pendiente:
- PD_STKHASH y PD_ISO/PD_SCON4 (`t551_chrB-rev_harness.diff`).
- PD_TEAMS (`t551_diag_harness.diff`; `--mode team` cubre casi todo).
- `--stub` de una función definida en la propia TU (ahora al menos avisa).
- pd_c_ptr y las palabras del host.
- Que ppcdiff_all siga fn_8002C794 y fn_8002C7D0 en el grupo 0x26.
