<!-- RKO (10/12/26 11:44) — T9.16b (orq): el visor de entrenamiento y los mandos reasignables en el menú de la Vita, probados en la PSTV, en la Vita de mano y por el usuario con el mando -->
# F9 · El menú propio de la Vita, 2.ª parte: visor, colores y mandos (T9.16b)

Hecho el 10/12/26 con el usuario, su **PSTV** (banco) y su **PSVita** de mano (táctil trasero). Orquestador + A (pase VV del banco, `visor_vita`,
la ventaja grande, oráculo), B (`vita_mandos`, pestaña Mandos, filas Visor y Colores de `vita_opciones`) y revisor R; semáforo 10; `build/t916b/`.
Informes: `build/t916b/orq/informe_{a,b}.md`; hallazgos de R en `build/t916b/AVISOS.md` («R (10/12/26 10:38)»). Tope 6 h (07:55 → 13:55).
Banco SCON40011 «SCON4 banco menu». Los .ini de prueba solo en `ux0:data/scon4/pruebas/`.

**Decisiones del usuario (10/12/26):**
- MSAA sigue oculto; su medida va a **T9.19**.
- 09:19, tras ver en la tele los paneles flotantes del PC (ilegibles a 960×544): **en la Vita el visor = cajas + SOLO la ventaja (+N/−N) en grande
  sobre cada luchador**, color por el signo. Sin panel de frame data ni historial en la Vita; el PC no cambia.
- 09:54, mandos: de serie en la Vita de mano **L=L1, R=R1 y Z = táctil trasero**; **Ext2 siempre**; «Tamaño del panel» pasa a ser **«Tamaño de la ventaja»**.

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| Oráculo del visor (cajas, esferas, cámara, ventaja: I/E/C/A/P/S/H) Vita frente a PC | `cmp` IGUAL en la PSTV (e2, e3, e5, e6), 2996 frames de `sg4_vscom` | **= PC byte a byte** |
| Estado de GX en la Vita (con `SCON4_O1=diferido`) | 0 errores de gxestado; cámara de origen 1 = 1042, origen 3 = 0 (tras dar a gxdec el expansor) | pasa |
| Coste del visor apagado | e6: `visor=0` 38,7 s; `capas=panel+historial` (oculto en la Vita) 38,9 s, «a búfer 0» | **coste cero** (tras R2) |
| Lockstep columnas 1-6 | 0 distintas en todas las líneas | pasa |
| Montón (columna 7) | 431 filas distintas desde el frame 2562, **igual con visor, sin visor y en la línea L de antes del tramo** | anterior al tramo (signo de un NaN, §4) |
| La ventaja grande | «+12» en verde sobre el clon de Naruto (frames 2891-2976); nunca en el 23 % de arriba (HUD): si no cabe encima, al lado | pasa (e5, tras arreglo) |
| Pestañas Visor, Colores, Mandos | caben a 960×544; las filas se desplazan con el foco; el pie no se pisa (también con 6 líneas + aviso + «Cambiado») | pasa (e5/e6, tras R4) |
| Mandos: asistente, 2 guardados + relanzar | .ini VALE e IGUAL a lo esperado, mismo md5 al relanzar, `vm_cargar 0` | pasa (e1, e3, e4) |
| Mando en vivo al juego (`vivo=1`) | ✕□✕ → Y B Y con el perfil, A B A de serie; en la PSTV R2→Z, R1→R, L1→L | pasa |
| PSTV detectada sola | perfil `[perfil "PS TV"]` con Z=R2, sin táctil (`pala1` rechazado) | pasa (e4) |
| **Prueba del usuario** en la tele con el mando (e6) | «La ventaja se lee bien y el menú funciona» | **pasa** |
| **Táctil trasero en la Vita de mano** (usuario, e6) | «El táctil coge la Z y no salta sin querer» | **pasa** |
| PC | único fuente del PC tocado `mandos.c` (solo bajo `__vita__`): objeto sin depuración = HEAD (B y R por su cuenta) | el PC no cambia |

## 2. Qué hay
- `port/src/vita/banco_visor.c` — **pase VV** del banco: el juego corre una grabación (`sg4_*`) con el visor del PC sin cambios. En cada copia al
  XFB: estado de GX desde la FIFO (`SCON4_GXFIFO=bufer`; la cámara sale de ahí, origen 1), `vs_cierre`, oráculo, fondo (`fondo=negro` ≈ 20 img/s o
  `fondo=dff`, una .dff real de la misma grabación ≈ 3,5 img/s), ImGui y swap. En cada frame lógico: `visor_leer`, `vp_logico`, oráculo y mando.
  Con el menú abierto el juego se queda quieto; al cerrarlo, `vo_guardar` + `vm_guardar`. Con todas las capas visibles apagadas la FIFO pasa a
  descartar y no se lee nada. Opciones de la línea: `oraculo=1 ls=1 capas=todo|nada visor=0 dibujar=0 dump=N fotoc= foto= reloj= guion= ini=
  mandos= ext2= vivo=1 congelar= vsync=1`. `Pase.arg` 384 (una línea que no cabe sale avisada y no se corre).
- `port/src/vita/visor_vita.{h,cpp}` — el marco 960×544 del visor, **la ventaja grande** (la cifra de `vp_cifras` sobre cada luchador: x = raíz
  proyectada, y = lo más alto de sus esferas; 52 px × «Tamaño de la ventaja»; verde/rojo por el signo, contorno negro; fuera de la franja del HUD)
  y el oráculo `SCON4_VISOR_ORACULO` (el mismo fichero en el banco de Linux, `SCON4_BANCO_VISOR`).
- `port/src/vita/sdl_vacio.c` — lo poco de SDL que pide el visor del PC (la Vita no tiene SDL3).
- `port/src/vita/vita_mandos.{h,c}` — **la única puerta del mando al juego** en la Vita (fuente «vivo» de `entrada.c`; no en `plataforma.c`):
  mapeo A B X Y Z L R → botones de la Vita en `mandos.ini` `[perfil "PS Vita"]` / `[perfil "PS TV"]` (el formato y el parser de `mandos.c` del PC),
  asistente (asignar uno con intercambio, «Asignar todo», Restablecer), Ext2 siempre, **táctil trasero** (`vm_trasero_leer`: sceTouchPeek del
  panel trasero, solo las dos esquinas de arriba, 35 % × 50 %, `VM_TRASERO_*_PCT`; en el .ini `pala1`; llega en un bit que sceCtrl no usa y el
  menú no lo ve) y la PSTV (`sceKernelIsPSVitaTV`; Z=R2, táctil no asignable).
- `port/src/vita/menu_vita_b.{h,cpp}` — la pestaña Mandos (3 columnas, en un hijo desplazable del alto que deja el pie).
- `vita_opciones.{h,c}` — filas Visor y Colores sobre `eo_*` (`entreno.ini` `[visor]`/`[colores]` como el PC); `vo_oculta` quita panel e historial.
- `menu_vita.cpp` — filas de cada pestaña en una zona propia desplazable; `g_bloqueo` ignora el bit del táctil (R3); `mv_sobre`.
- Pruebas del PC: `port/tests/test_vita_mandos.c` (161 comprobaciones; de serie = `mandos_evaluar` 40 000 frames; zona del táctil; PSTV; asistente;
  .ini; 12 mutantes que caen) y §7 de `test_vita_opciones.c`.

## 3. Los arreglos del camino
- e1: el oráculo difería (cámara a origen 3, 2226 errores): con `SCON4_O1=diferido` la FIFO lleva pseudo-órdenes 0xF8 y gxdec no tenía
  `gxdec_expansor = gxfifo_expandir` (como `gxdiag.c` y `hsdv.c`). `capas=nada` costaba 47 s: se descarta la FIFO.
- e3 (fotos): la pestaña Colores pisaba el pie y la ventaja del clon en el aire caía sobre el reloj del HUD. Arreglados en la e5.
- R (10:38): R1 el stick a tope (0) se leía como centro (ahora solo los 4 ejes a 0 = centro, como `vm_estado_de_ctrl`; también en `banco_menu.c`);
  R2 «apagado» que no apagaba con capas ocultas; R3 dedo apoyado en el táctil que bloqueaba el mando al cerrar el menú (y el asistente); R4 la
  pestaña Mandos podía pisar el pie; R5 6 avisos `-Wformat-truncation`. Todos en la e6.

## 4. Pendientes
- **Signo del NaN**: en 0x802B2D14 x86 escribe `ffc00000` y ARM `7fc00000` (FPSCR DN=1: NaN por defecto positivo). Explica las 431 filas del
  montón desde el 2562; ya pasaba antes del tramo (línea L de la e3). Sin tramo.
- **Visor sobre la imagen en vivo del juego**: hoy el banco pinta sobre negro o sobre una .dff; encima de gxgl en directo, en **T9.18** (la cámara
  tendrá que salir del estado de GX de gxgl).
- Suelo y farola negros en las fotos de la .dff en la Vita (también en T9.16a): de gxgl/.dff en la Vita, no del visor.
- Dos sticks en la PSTV → un perfil por mando (T9.20b). `vm_cargar`/`vm_vivo_registrar` en scon4-core de la Vita (T9.18).
- MSAA: medirlo en T9.19.
