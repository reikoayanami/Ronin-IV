<!-- RKO (10/12/26 18:35) — T9.18a (orq): el juego jugable en la app de la Vita (1.ª parte de H4) y el arreglo del fallo de Kankurou -->
# F9 · El juego en la Vita, 1.ª parte (T9.18a) y el fallo de Kankurou

Hecho el 10/12/26 con el usuario, su **PSTV** (con el mando en la tele) y su **PSVita** de mano. Orquestador + A (el juego vivo en la app), B (sonido,
tarjeta y menú en el juego vivo), C (el fallo de Kankurou, en el PC) y revisor R; semáforo 10; `build/t918a/`. Informes: `build/t918a/orq/informe_{a,b,c,r}.md`.
Tope 4 h (16:10 → 20:10), ampliado por el usuario a las 21:30 para regrabar las referencias del lockstep.

**Decisiones del usuario (10/12/26):**
- T9.18 se parte en dos: **T9.18a = el juego arranca desde la app y se juega**; T9.18b = el menú completo y el visor sobre la imagen en vivo, el
  lockstep en el aparato y los pendientes de código.
- El EFB por defecto se queda en 960×544 en la PSTV hasta T9.19; **en la Vita de mano, resolución interna 480 por defecto**.
- **La app pide GPU 222 MHz y XBAR 166 MHz** (además de la CPU 444).
- El sonido entrecortado por la lentitud se queda así hasta T9.19.
- **Regrabar las referencias del lockstep** con el arreglo de Kankurou (`build/ref_t918a/`).
- **Sus iconos sustituyen a los del repo** (`port/src/vita/sce_sys/`: icon0, pic0, startup); verlos en la LiveArea al empezar T9.18b.

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| La app arranca el juego desde la ISO que encuentra (T9.17) | primera imagen a 4,2 s de `main`; 101 MiB libres tras vitaGL (pool fijado: RAM 64, VRAM 88, phycont 16, circular 16 MiB) | pasa |
| Título, menús, entrenamiento y combate 1v1 con el mando | jugado por el usuario en la PSTV (~10 min) y en la Vita de mano | pasa |
| **Kankurou B>B>B>B** | ya no se congela, en el PC (grabación del usuario) y en la PSTV y la Vita (usuario) | **arreglado** |
| Sonido (mezclador en su núcleo) | suena, pero entrecortado: a 8 frames/s el juego produce sonido para ≈ 13 % del tiempo | pasa, T9.19 |
| Tarjeta (camino de producción; prueba en `tarjeta_prueba/app`) | 3 volcados, 0 errores; al relanzar carga la tarjeta nueva | pasa |
| Menú Select+Start (Imagen, Sonido, Mandos, «Salir del port») | se abre, aplica y guarda; «Salir» sale con código 0, audio y tarjeta cerrados | pasa |
| Velocidad en combate (PSTV, 960×544) | **≈ 8 frames/s** de juego; GPU 105-115 ms, trabajador de gxcola 57-64 ms, simulación 40-60 ms | «a cámara lenta», T9.19 |
| Vita de mano a 480 | algo más fluida, **topada en ≈ 12 frames/s** (el techo pasa a ser la CPU) | T9.19 |
| El banco | solo cambia por el arreglo de Kankurou (entra en scon4_game); param.sfo y envoltorios iguales | pasa |
| El PC | solo cambia por el arreglo de Kankurou | pasa |

## 2. El fallo de Kankurou (C)
- **Síntoma** (usuario, 25/11/26): en entrenamiento, el combo B>B>B>B de Kankurou lo deja congelado; solo se mueve la marioneta. En Dolphin va bien.
- **Causa**: `fn_80017B20` (`src/game/chr_act.c`, escrita en T5.34) pone el bit **0x40 de ChrP+0x12C** («acción encadenada») cuando la tabla de
  entrada devuelve la acción con 0x8000 (una cancelación) y, en el asm, lo quita **solo si no**: `if (a & 0x8000) |= 0x40; else &= ~0x40;`
  (lbl_80017B78). Al C le faltaba el `else`: lo ponía y lo quitaba en la misma pasada. El 4.º B sale como j.B (224), cuyo script mira ese bit para
  saltar desde el suelo; sin él se queda en y = 0 esperando un aterrizaje que no llega.
- **Arreglo**: el `else`. `ppcdiff fn_80017B20 --mode chr`: con el C viejo 3 DISTINTOS; con el arreglo 300 casos, 0 DISTINTOS, cobertura 100 %.
  Prueba de ctest `kankuro_bbbb` (la grabación del usuario, reducida a `tools/pad/kankuro_bbbb_sg4.pad`): pasa con el arreglo y falla sin él.
- **Las referencias del lockstep cambian**: 48 de los 75 escenarios salen DISTINTO frente a las de T5.80 (las grabó el port CON el fallo; la CPU rival
  cancela mucho). En los 48, la primera diferencia es exactamente el bit 0x40 al empezar una acción encadenada; los 27 IGUAL no tienen ninguna
  (`build/t918a/c/expl/lista_48.tsv`). Regrabadas en `build/ref_t918a/` (dos pasadas iguales byte a byte); `tools/verify/lockstep.sh` apunta a ellas.

- **La batería del cierre, reducida por decisión del usuario (19:38)**: la entera eran ≈ 600 ejecuciones de 2-5 min (hasta ≈ 23:30). C ya había pasado
  contra las referencias nuevas, con el arreglo, sin0/sin/nulo, `--sonido` sin0 y los vídeos; A, `check.sh`. El cierre pasa sobre el binario final
  ven, `--sonido` ven, aux, diferido, sin0 (añadida por el usuario: cubre el fflush de `pad.c`, que C solo pasó en 5 escenarios) y el resto de la lista.

## 3. El juego en la app (A y B)
- `port/src/vita/app_juego.{h,c}` (A): los tres hilos (juego en el núcleo 0, trabajador de gxcola en el 1, render y presentación en el 2), el FPSCR
  como el banco, montón de 128 MiB, pila del host, mando muestreado en el render cada ≤ 20 ms (a pocos frames/s una pulsación corta caía entre dos
  filas), presentación con `ivgl_blit` (gxgl pinta el XFB en su propio FBO: sin el blit, pantalla negra), registro cada 10 s con frames/s, zonas del
  hilo del juego, GPU, trabajador, memoria y relojes. Diagnósticos solo con fichero en `ux0:data/scon4/pruebas/` (`app_sin_dibujo.txt`,
  `app_sin_glfinish.txt`, `app_relojes_serie.txt`).
- `port/src/vita/app_b.{h,c}`, `app_b_imgui.cpp`, `app_b.cmake` (B): el sonido de T9.14 (el hilo auxiliar de MusyX en el núcleo 0), la tarjeta de
  T9.15 (producción en `ux0:data/scon4/tarjeta/A`; con `pruebas/app_prueba.txt`, la de prueba), el menú de T9.16 con `MV_APP` (Visor y Colores
  ocultos hasta T9.18b) y el defecto 480 en la Vita de mano (`entreno_opciones.cpp`, solo con `MV_APP`; un `entreno.ini` guardado manda).

## 4. Dónde se va el tiempo (para T9.19)
- **La GPU apenas escala con el reloj**: 113-116 ms a 111 MHz → 105 ms a 222 MHz en combate (−8 %); en el título 119 → 92. No es el reloj: ancho de
  banda, el EFB de 960×544, las copias o `vglSwapBuffers`. A 480×272 baja a ≈ 40 ms.
- **La CPU sale al doble que en el banco**: el hilo del juego calcula ≈ 56 ms por frame en combate (el banco TA, ≈ 26) y el trabajador de gxcola
  57-64 ms (banco 28-33). Sospecha: se pisan la L2 y el bus; la prueba `app_sin_dibujo.txt` en combate lo separa y no se llegó a hacer.
- La tubería serializa en parte (el `glFinish` de medida: ≈ +5 % sin él). Con PSVshellPlus el usuario vio núcleos al 33/54/17/21 % y la GPU al 74 %.

## 5. Pendientes (T9.18b y después)
- R (menores, T9.18b): A1 la salida normal reescribe `app.txt` entero mientras el proceso muere; A2 el registro deja las líneas de 10 s a los ≈ 13-14
  min (anillo u otro fichero); A3 el render no fija su FPSCR explícitamente; A4 un `realloc` fallido tira el frame sin contarlo.
- T9.18b: los iconos del usuario en la LiveArea; Visor y Colores sobre la imagen en vivo; lockstep de los sg4_* en el aparato; UNIMPL con nombres,
  `%zu`, `gf32 v[4]` de `model2.c`.
- T9.19: la velocidad (§4), el sonido entrecortado, el defecto de resolución de la PSTV, los relojes.
