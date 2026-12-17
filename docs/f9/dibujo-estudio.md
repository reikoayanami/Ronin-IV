<!-- RKO (03/12/26 12:31) — T9.12b-1: estudio y diseño del dibujo del juego en otro núcleo (plan B de H1) y del tic de MusyX; decisiones del usuario D1-D7 -->
# F9 · El dibujo en otro núcleo: estudio y diseño (T9.12b-1)

Hecho el 03/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t912b1/`). Sin Vita. **T9.12b se partió en tres a petición del
usuario**: 12b-1 estudio y diseño en el PC (este documento), 12b-2 implementación en el PC, 12b-3 medida en la Vita. ADR 008, fila T9.12b.
**Nada cambia en el juego**: lo nuevo del árbol (`port/src/core/dibujo_copia.c`, los `--wrap` de B y 4 filas de `tools/estado_host.tsv`) es diagnóstico,
apagado por defecto (sin variable, los `__wrap_` llaman a `__real_` y nada más). Cierre: 75 ×3 (sin sonido, `--sonido` y O1 diferido) IGUAL; vídeos, DOL, check.sh, ctest, 3 builds de la Vita, envoltorios (frente a T9.12)
y redes IGUAL. Las 3 .dff con CALL_DL de `build/t99a/b/dffdl` se regrabaron (14:06) tras borrarse en una limpieza sin `--saltar`; con ellas, redes iguales a T9.12.

## 1. Qué hace el dibujo (A, trazador mprotect + paso a paso enlazado aparte; `build/t912b1/a/`)
- El bucle ya dibuja el frame N ANTES de la lógica N+1: A (cola de mando + fn_80011608) → **D** (fn_80011884) → L1 (mandos, TsksExec(0,5), objetos,
  TsksExec(5,0x19)) → C (fn_80011804: copia al XFB, límite de FIFO) → L2 (TskSendMsg(8) + fn_801078D8).
- TsksExec(0x19,0x1E) dentro del dibujo: listas de prioridad 25-29 **vacías** en todo lo trazado (pero las pueden llenar los guiones SEQ: R, M2).
- **Lee** p50 ≈ 220 páginas de 4 KiB por frame en 1v1 (máx 277) y 408 en 3v3 (máx 541). **Escribe** en MEM1 p50 0,4-1,1 KB (1v1), 2,1 KB (3v3),
  máx 6-8,5 KB. Siempre 1 busy_tick (1024 ticks) y 0 cambios de hilo de consola.
- La lógica escribe p50 109 páginas (12,6 KB) en 1v1 y 150 en 3v3; el dibujo siguiente lee de ellas 65 / 87.
- La **sombra** se dibuja FUERA de fn_80011884 (HSD_ShadowStartRender en TskSendMsg(8), L2), con el mismo estado de render.
- **Dependencias al revés** (escrituras del dibujo que lee la lógica siguiente): capas 2D lbl_8022B140/lbl_8022B168 y el búfer de texto (fn_80086A60,
  fn_80084FD4), el asignador de HSD lbl_8024CCB8 + arena (nodos SList de las luces), banderas y matrices de JObj, listas de partículas
  (lbl_8024AD70/ADB0), frameCount (lbl_8022342C+0x38, en el hash). Además (R, A2): lbl_802229E0 (texto de depuración), lbl_8027712C (code_800854d0)
  y lbl_8027729C (estado DTK, escrito por una retrollamada que dispara el busy_tick dentro del dibujo).

## 2. El dibujo sobre una copia (B, `SCON4_DIBUJO_COPIA`; `build/t912b1/b/`)
- Tirar todo lo que escribe el dibujo: DISTINTO desde f1 y aborto en f≈220. Diferirlo todo a fn_80011804: aborto en f≈51.
- **K3** (31 símbolos del DOL + el montón entero 0x8027C580-0x81800000, `b/ex/guarda_k3_monton.txt`) aplicado ya y el resto diferido: **lockstep IGUAL
  y FIFO IGUAL copia a copia en 12 escenarios** (136 880 filas, 136 894 copias). R: K3 no es mínima (sin el estado de render también sale IGUAL).
- La lista a mano de A sale DISTINTA (R, A2) → **la entrega se deriva con el arnés de B por función, no a mano** (decisión D3).

## 3. Coste de la copia en la Vita (memcpy en otro núcleo, 234 MB/s, T9.12 pase G)
| Qué se copia | Vita |
|---|---|
| MEM1 entera (24 MiB) | ≈ 107 ms → inviable |
| páginas escritas por la lógica (p50 109 / p99 153) | ≈ 1,1-1,9 ms |
| bloques de 64 B sucios (12,6-20 KB) | ≈ 0,1-0,4 ms + la instrumentación (sin medir) |
- Lo sucio por **instrumentación de stores**: el gcc de VitaSDK emite `bl __asan_storeN_noabort` solo en escrituras con
  `-fsanitize=kernel-address --param asan-instrument-reads=0 …`. R (A4): no ve memcpy/memset de newlib, asm, la E/S del port (DVD/ARQ), MusyX ni HVQM4;
  su coste estimado es 1-4 ms (una llamada por store en todo el juego). Se mide primero en la Vita (D2).

## 4. El problema de fondo (R, C1) → D7
El código del DOL está enlazado contra **una sola base** de RAM (`dolsyms.ld`, DP/GADDR sobre `__gmem_ram`). Los hilos comparten espacio de
direcciones: no se puede «desplazar GADDR en un hilo», y una 2.ª ventana memfd es un alias, no una copia. Para que el dibujo lea otra imagen hace falta
**una 2.ª instancia del código enlazada contra otra base** (`objcopy --prefix-symbols`, 2.º dolsyms, 2.ª tabla de GFN). Por las retrollamadas de GObj,
HSD y el GX del port, es casi todo el juego. Solo en modo base (linux-gcc-base y vita). Riesgos: tamaño, I-caché/L2 del A9, memoria.
Además (R, A5): `irq_enabled` y `busy_tick` de gos.c son globales → carrera entre hilos; hacen falta calces locales al hilo y un aserto de que el dibujo no cede.

## 5. Diseño (`build/t912b1/orq/diseno.md`, corregido por R)
- **V1** (dibujo concurrente con L1, +0 frames de latencia): la copia se pone al día ANTES de la entrega; el hilo de dibujo corre fn_80011884 entero sobre
  la copia; la entrega repite en la RAM real solo lo que lee L1 (busy_tick con sus retrollamadas + lista derivada); unión antes de fn_80011804 con mezcla a
  3 bandas en la que gana la lógica (`dc_volver` de B). Guardas: tareas 0x19-0x1D no vacías y vídeos (fn_800CC1B8) → ese frame en serie; aserto de FIFO
  quieta durante L1. **V2** (+1 frame de cola): ≈ −0,5 ms p50, más riesgo (sombra, 2.º contexto de render).
- «RAM quieta» (R, M4): hoy el render lee MEM1 en C, después de L1; leer de la copia cambiaría la referencia → decidir con capturas de aurora.

## 6. Estimación en la Vita, 1v1 (R, por frame; `r/estima.py` sobre las zonas de T9.7, combate estable, 992 frames)
| Caso | p50 ms | p99 ms |
|---|---|---|
| Hoy (T9.7) | 27,5-28,1 | 38,1 |
| V1 con la reverb fuera (+1,2 ms de entrega/instrumentación) | 14,8 | 19,5 (18 % > 16,68) |
| V1 con todo MusyX fuera | 14,5 | 19,0 |
| V2 con la reverb fuera | 14,3 | 19,5 (9,5 %) |
| Criterio «cabe» | ≤ 12 | ≤ 14,5 |
**Ninguna variante llega**: el dibujo solo ya cuesta 12,6 ms p50 (16,9 p99), y gxpaq se estima en ≈ 29 ms en 1v1 (T9.9a). Hace falta además abaratar
el propio dibujo (T9.13: render de la FIFO fuera, matrices de JObj, O1).

## 7. MusyX (B; R lo confirma)
- Tic en el PC 27,3 µs = auxiliares (reverb HI + eco sobre auxA/B) 19,8 (72 %) + salCtrlDsp 4,9 + resto 2,7. El mezclador del host tiene su propia
  reverb (mx_aux.c): `salHandleAuxProcessing` solo se ve en la col. 6 del hash.
- `SCON4_TIC_DIAG=aux_diferido` (cola + junta antes del hash del mando y de los 4 setters): **`--sonido` IGUAL** y FIFO igual en 6 escenarios; tic 6,2 µs.
- En la Vita ≈ 2,0 ms (estimado con O7 de T9.6) movibles a otro núcleo, con FPSCR/DN puesto en ese hilo. Synth/seq se quedan síncronos (`sndFXCheck`).
  **Quitarla no**: cambia la col. 6 (otra referencia).

## 8. Decisiones del usuario (03/12/26)
- **D7:** prueba de concepto de 1-2 h al empezar 12b-2: enlazar el juego dos veces en modo base (linux-gcc-base, con prefijo), medir tamaño y memoria
  y si arranca; con esa cifra se decide si sigue el plan B.
- **D4:** la reverb/eco de MusyX se difiere a otro hilo en 12b-2 (diferir, no quitar), independiente del plan B.
- **D1-D6, las de R:** D1 V1 primero (V2 solo si la medida lo pide); D2 instrumentación de stores, midiendo antes su coste en la Vita y cubriendo los
  escritores sin instrumentar, validada contra la copia entera en el PC; D3 entrega en el hilo del juego con la lista derivada por arnés; D5 segunda
  ventana de pilas, dentro de D7; D6 reparto de núcleos tras medir gxpaq en la Vita.

## 9. Pendientes para 12b-2 / 12b-3
- 12b-2: prueba de D7; la reverb diferida (D4); si D7 sigue, arnés por función para la entrega, calces de gos, guardas (tareas 0x19-0x1D, vídeos),
  modo «comprobar» con el mismo mapa de bits; diff de las regiones rw de /proc/self/maps (R, M3).
- 12b-3 (Vita): coste de la instrumentación y de la reverb en otro núcleo, en ese orden; nueva medida H1.
- K3 se sacó en 3 escenarios: faltan vídeos, KO y fin de ronda con más jugadores.
