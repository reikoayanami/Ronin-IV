<!-- RKO (12/11/26 08:04) — T7.21a: el visor de entrenamiento sobre la imagen y las tarjetas del mando (lo hecho, cómo se usa y lo que queda) -->
# T7.21a · El visor sobre la imagen y las tarjetas del mando

ADR 006, puntos 15, 16 y 20; fila T7.21 (partida en dos por el usuario el 11/11/26: **T7.21a**, esto; **T7.21b**, el asistente de
asignación en pantalla y el menú de entrenamiento propio). Diseño previo en docs/f7/mando.md §4.4-§4.5. Hecho por tres agentes (A
cajas y esferas, B la capa y la pausa, C paneles y rasterizador de pruebas) y un revisor, con la sesión del usuario al final.
Commit 87b21ed.

## 1. Qué es
`scon4-core boot ISO --ventana [--mando]` pinta ahora, **encima de la imagen del juego** y con el ImGui de aurora:
- las **cajas de golpe** (cápsulas p0→p1: rojas si golpean, naranjas si solo están ocupadas; solo contorno las de distancia) y las
  **esferas de recepción** (color del jugador; gris las desactivadas), proyectadas con la cámara del combate;
- el **panel** de estado y frame data (último movimiento en notación numérica, arranque / activos / recuperación, ventaja en verde o
  rojo, vida, guardia, chakra, LIBRE / NO LIBRE) y el **historial de entrada** en columna;
- las **tarjetas con el nombre del mando** de cada jugador (petición del usuario del 06/11/26): P1 abajo a la izquierda, P2 abajo a
  la derecha, P3 y P4 encima; con estado «pulsa START» y «desconectado»;
- la **pausa del port con imagen**: la última imagen se queda con «PAUSA» y la interfaz viva; F2 avanza un frame.

**Nada de esto entra en el juego ni en la imagen del juego.** aurora pinta ImGui en la pasada de la superficie, después del EFB: las
capturas canónicas, los .dff, `SCON4_PAD_LOG` y `SCON4_GXFIFO_LOG` salen igual con todo encendido, apagado o sin compilar.

| Variable | Qué hace | Por defecto |
|---|---|---|
| `SCON4_VENTANA_VISOR=LISTA` | capas al arrancar: `cajas`, `panel`, `historial` (o `todo`) | ninguna |
| `SCON4_VENTANA_TARJETAS=0\|1` | tarjetas del mando | 1 con fuente «vivo» (`--mando`), 0 sin ella |
| `SCON4_VENTANA_FUENTE=RUTA\|0` | TTF de la interfaz (0 = la de serie de ImGui) | Liberation Sans → DejaVu Sans → Noto Sans del sistema |
| `SCON4_VENTANA_SOBRE_CAPTURAS=1` | pruebas: `DIR/<base>_fNNN_sobre.png` (lo dibujado, compuesto por software sobre la captura) | 0 |
| `SCON4_VENTANA_SOBRE_TAM=WxH` | pruebas con la oculta: tamaño de ventana fingido para ImGui | 1280x720 |
| `SCON4_VENTANA_PAUSA_IMAGEN=1` | pruebas con la oculta: frames de pausa y la copia que presentaría (`_fNNN_pausa.png`) | 0 |
| `SCON4_VENTANA_PANEL_TSV=F`, `SCON4_VENTANA_PANEL_COSTE=1` | depuración de los paneles | — |

Atajos (con fuente «vivo», mandos.ini): F3 cajas, F4 panel, F5 historial, F11 pantalla completa, F1 o toque de Back pausa, F2 o RB
avance. Con `--visor` además, cada ventana cambia sus propias capas. F8 («asignar») sigue avisando: llega en T7.21b. La capa solo
se activa si hay capas pedidas, tarjetas, composiciones o fuente «vivo»; si no, **no se llama a nada** (mismas capturas, PAD_LOG y
GXFIFO_LOG que el binario anterior). Todas las opciones se validan antes de cambiar el monitor y de crear la ventana.

## 2. Piezas
| Fichero | Qué |
|---|---|
| `port/src/gfx/sobre.h` | contrato común (`SobreMarco`, `vs_*`, `vp_*`, `ss_*`, `iz_*`) |
| `port/src/gfx/interfaz.{h,cpp}` | la capa: opciones, el marco (`webgpu::calculate_present_viewport`, como aurora al presentar), el orden de dibujo, la pausa con imagen, atajos y tarjetas |
| `port/src/gfx/visor_sobre.cpp` | cajas y esferas: cámara, proyección, instantánea y dibujo |
| `port/src/gfx/visor_paneles.cpp` | panel e historial (datos del visor 2D: `visor2d_panel`, `visor_fd_*`, `visor_hist_*`) |
| `port/src/gfx/sobre_soft.cpp` | rasterizador por software de `ImGui::GetDrawData()` para las pruebas sin ventana visible |
| `port/src/gfx/gxtrad.{h,c}` | `GxTrad.persp`: proyección en perspectiva + viewport de los dibujos del frame (solo lectura; el sumidero no cambia) |
| `port/src/os/pad.c` | `gos_visor_despues`: gancho por frame lógico DESPUÉS de consumir la fila y de la pausa |
| `port/src/input/entrada_sdl.{h,c}` | hasta 4 oyentes de atajos y pausa; `entrada_sdl_tarjetas` |
| `port/src/gfx/aurora_comun.{hpp,cpp}` | `guardar_copia` / `presentar_guardada` (pausa), frame oculto con tamaño fingido |

Cada copia (`va_frame`, tras `gxtrad_frame`): `iz_frame` → `vs_cierre` → marco → `vs_dibujar` → `vp_dibujar` → tarjetas → rótulo de
pausa. Cada frame lógico: `gos_visor_despues` → `visor_leer` + `vp_logico`. El visor 2D (`--visor`) sigue en `gos_visor_frame`.

## 3. La cámara y el frame de desfase
- **El juego dibuja antes de la lógica.** `GAME_Main` por vuelta: esperar retrace → dibujar (`fn_80011884`) → gancho del mando +
  lógica → copia al XFB (`fn_80011804`). La RAM al cerrar la copia k es el estado de la imagen k + 1: leída al cerrar, las cajas iban
  un frame por delante (20 px en una embestida). `vs_cierre` guarda dos instantáneas y pinta con cada imagen la del cierre anterior.
  Por lo mismo, los paneles leen en `gos_visor_despues`.
- **Vista:** el CObj de la escena de combate (objeto del primer GObj de clasificador 0, como `fn_8001D71C`; lo dibuja `fn_80064120`),
  matriz en +0x54. Al cerrar nunca está sucia (0 de 2571 copias) y lleva el temblor de los golpes.
- **Proyección y viewport:** los que vio el traductor (`GxTrad.persp`), eligiendo la que casa con el fov y el aspecto del CObj. Así
  una opción 16:9 hecha en el traductor (T7.22) no descoloca las cajas.
- **Luchadores que no se ven** (el clon de Naruto aparcado, los compañeros que esperan en los modos por equipos): no se pintan, con el
  criterio del juego (`fn_80064C0C`: bits 0-1 de los flags del modelo, c+0x110), salvo que tengan cajas de golpe.

## 4. Validación
- **Contra la GPU:** el juego carga en XF la modelo-vista de cada hueso rígido; las esferas casan con `vista · hueso` de la
  instantánea pintada en 479 309 de 609 884 huesos (78,6 %; 9 de 11 por luchador, los otros dos no se cargan como hueso rígido), peor
  error 1,5e-5, en 29 037 imágenes de 8 guiones de las dos ISO (2 y 4 jugadores, por equipos, técnicas finales). Con la RAM del
  cierre sin retrasar, solo el 6,3 %.
- **Contra el TOUCH del propio juego** (pausa de depuración de SCON4; ya se ve en el port): con los luchadores quietos, 99,2-99,8 % del
  contorno a ≤ 1,5 px de su trazo. En movimiento no, porque el dibujo de depuración del juego va un frame por detrás de su modelo.
- **Paneles:** cifras iguales a las del visor 2D y framedata en 93 062 paneles (2 y 4 jugadores, las dos ISO).
- **Simulación e imagen:** lockstep `ven` con todas las capas y tarjetas IGUAL en 17 escenarios (revisor) + los de cada agente;
  `sin0` 17/17 byte a byte = T5.80; puerta golden IGUAL 64/64 con la capa y sin ella (mismos md5). Pausas y avances en mitad del aura
  y de las estelas: lo posterior, bit a bit igual.
- **Pruebas:** ctest `sobre_soft`, `visor_sobre`, `visor_paneles`, `entrada_sdl_oyentes` e `interfaz` (opcional,
  `SCON4_PRUEBA_INTERFAZ=1`); 74/74 y 82/82; 10 repeticiones de cada una sin fallos.
- **Coste:** la interfaz entera, ≈ 20-28 µs por frame (p99 53 µs); un frame de pausa, 34 µs de CPU (oculta).

## 5. La pausa con imagen
aurora borra el EFB al empezar cada frame: un frame vacío no conserva la imagen. Por eso, con la capa activa y fuente «vivo», al
final de cada frame se guarda una copia de pantalla (la misma copia del EFB a textura que las capturas y el antiparpadeo) y la pausa la
presenta con `GX_AURORA_PRESENT_COPY`, sin dibujos del juego (gxtrad no ve esos frames). Sin parche de aurora. Cerrar la ventana en la
pausa sale limpio; redimensionar funciona. Presenta a ~50 Hz (el bucle de la pausa va a pasos de 5 ms).

## 6. Sesión con el usuario (12/11/26)
- **`ver`** (combate de SCON4 con dos mandos virtuales y las tres capas; build/t721/sesion/0756_ver): «se leen bien las tarjetas, y
  las esferas de golpe de momento van bien»; **el panel lo ve grande, pero bien mientras se mantenga el 4:3** (con los paneles en las
  franjas laterales). Ritmo 59,9401, coste por copia p99 4,9 ms, interfaz 20,6 µs de media.
- **`entreno`** (entrenamiento de G4 con sus mandos; build/t721/sesion/0800_entreno): 8BitDo (perfil «8BitDo XInput») de P1 y Xbox
  Pulse Red de P2; desenchufar y volver a enchufar cada uno (pausa sola y vuelta sola), 364 imágenes de pausa y 8 avances, capas con
  F3/F4/F5, F11 tres veces dentro y fuera. «Todo va correctamente.» Interfaz 27,9 µs de media.

## 7. Lo que queda
- **Para T7.21b (con el usuario):** en ventana 4:3 los paneles tapan a los luchadores (P3/P4 con 4 jugadores, P2 a Jiraiya con 2); la
  etiqueta del pie de acompañantes («P5 sas», «P12 nar») se confunde con jugadores; las esferas se pintan sobre el menú de pausa del
  propio juego; afinar colores, opacidades y tamaños (constantes arriba de `visor_sobre.cpp`, `interfaz.cpp` y `visor_paneles.cpp`);
  qué número enseña «PAUSA».
- **Para T7.22 (16:9):** si se ensancha la imagen, los paneles ya no caben en franjas: habrá que reducirlos (comentario del usuario).
- **Del visor (M8, T7.23):** proyectiles y agarres; hitstun/blockstun son «del último golpe», no contadores (por eso LIBRE / NO LIBRE);
  la cifra rara «5Y +207 ventaja en golpe» con activos 0 (`visor_fd`, de antes de este tramo).
- **Menores:** la esfera se pinta como elipse (no la silueta exacta en perspectiva); `ss_componer` sin HiDPI; `SCON4_VENTANA_FUENTE`
  solo comprueba que el fichero se abre; `visor_fd_nuevo` sin liberar al salir; coste de GPU de la copia guardada sin medir;
  `port/src/gfx/sobre_vacios.c` (temporal, fuera de la build, sin versionar) en build/LIMPIEZA.md.

Informes completos: build/t721/orq/informes/informe_{A,B,C,R}.md.

<!-- RKO (12/11/26 21:11) — T7.21b: el menú de entrenamiento y el asistente en pantalla -->
## 8. T7.21b · El menú de entrenamiento y el asistente de mando en pantalla

Hecho por tres agentes (A opciones y menú, B asistente, C lo pendiente del visor) y un revisor, con la sesión del usuario al final.
Contrato: `port/src/gfx/entreno.h`. Commit df8be6f. Decisiones del usuario (12/11/26): el menú vive dentro de la pausa del port; lleva
capas y colores, rastro de activos y asistente (sin cámara lenta); sitio reservado para «Formato 4:3 / 16:9» si el 16:9 existe (T7.22);
panel compacto sin franjas; ocultar con los menús del juego; acompañantes ocultos o con la etiqueta «acomp.».

### 8.1 Cómo se usa
| Entrada | Qué hace |
|---|---|
| **toque de Back/SELECT** · **F10** · **START** en la pausa | pausa y abre el menú en la pestaña **Visor**; la misma entrada lo cierra y **el juego sigue** |
| **F8** | igual, en la pestaña **Mandos** (el asistente) |
| B / Esc · F1 | cierran el menú dejando el port en pausa |
| cruceta o stick · A · B · LB/RB | navegar · aceptar · volver · pestaña (por posición: A abajo, B a la derecha); teclado: flechas, Intro, Esc, RePág/AvPág; ratón |
| F1 · F2 | pausa sola · avance de un frame (fuera del menú) |

Sin la ventana del juego (`--mando` solo o con el visor 2D) no hay menú: el toque de Back sigue siendo la pausa. **Nada de lo pulsado
en el menú o en el asistente llega al juego** (se traga por puerto hasta soltar, también al cerrar, al seguir y en el avance).

**Pestañas:** Visor (cajas, panel, historial, tarjetas, esferas desactivadas, rastro y cuántos frames, acompañantes, ocultar con los
menús del juego, panel compacto); Colores (P1-P4, caja que golpea y ocupada, relleno de las esferas, grosor, tamaño del panel,
«Restablecer»); Mandos (el asistente); Pantalla, oculta hasta T7.22.

**`entreno.ini`** (`SCON4_ENTRENO_INI` o `~/.config/scon4/entreno.ini`): `[visor]` capas, tarjetas, esferas_apagadas, rastro (no),
rastro_frames (10), acompanantes (no), ocultar_con_menus (sí), compacto_43 (sí); `[colores]` p1-p4, caja_golpea, caja_ocupada,
relleno_esferas, grosor, escala_panel; `[pantalla]` formato. Se guarda al cerrar el menú solo si cambió, conservando comentarios; el
entorno de T7.21a manda al arrancar; un valor mal escrito impide arrancar con `RUTA:LÍNEA`. Las pruebas y `tools/verify/*.sh` usan
siempre un entreno.ini propio.

### 8.2 El asistente en pantalla
Una sola máquina de estados (`port/src/input/asignacion.{h,c}`) para la terminal y la pantalla: `scon4-mando asignar` sale igual byte a
byte. En la pestaña Mandos: lista de mandos → elegir → 16 pasos (el mando de GameCube dibujado, «Pulsa: X», se salta a los 8 s, deshacer)
→ repaso → Guardar. Escribe en el mandos.ini que usa el port solo la sección del perfil (si el mando ya tenía uno, ese, conservando su
filtro, sus ajustes y el comentario de su cabecera) y lo **recarga en caliente** (el mando sigue en su puerto). Mientras captura, ese
mando es solo del asistente. No asigna la cruceta de GameCube (como la terminal). En la sesión, con el 8BitDo y el Xbox: las 16
asignaciones, guardar y recarga, bien.

### 8.3 El visor
- **Rastro de los frames activos** (opción `rastro`): las cápsulas de la caja que golpea en sus frames activos, en mundo y con la
  instantánea retrasada, con opacidad decreciente; se borra al empezar otro ataque y, desde la sesión, **se desvanece y desaparece 30
  frames después de su último frame activo** (`RASTRO_VIDA`; el usuario: «dura demasiado, redúcelo a la mitad»). En la pausa del port
  no se desvanece.
- **Ocultar con los menús del juego:** todas las pausas con menú del juego (entrenamiento de G4 y SCON4, DEBUG PAUSE de SCON4, VS,
  espectador, misiones) guardan su estado en **SlibPause `lbl_80222FB0` (0x80222FB0, igual en las dos ISO): +0x2 paso, +0x6 cuenta**.
  Criterio: paso > 0 y cuenta = 0, leídos al cerrar la copia **k − 2** (el juego dibuja su menú un frame más tarde que la geometría).
  Los parones de los golpes (`SLIB_SetPause`, cuenta > 0) no cuentan. Frente a la FIFO: 20/20 cambios en la copia exacta. Con el menú
  del juego se ocultan también los paneles que van sobre la imagen (en las franjas se quedan).
- **Panel compacto (sin franjas):** sin franjas laterales, una línea por jugador bajo las barras de vida (notación, ventaja,
  arr/act/rec y, con el historial, sus últimas entradas); el panel entero, en la pausa. **Con franjas la opción no hace nada: el menú
  la enseña deshabilitada, con «solo en 4:3» al lado** (petición de la sesión).
- **4 jugadores, como el HUD del juego (1P 2P | 3P 4P):** P1 y P2 a la izquierda, P3 y P4 a la derecha (petición de la sesión; antes,
  P1/P3 y P2/P4).
- **Acompañantes** ocultos por defecto; si se enseñan, «acomp. N · nombre». Sus cajas y esferas siguen con la capa de cajas.
- **La tarjeta del teclado** («pulsa START») ya no sale (confundía en la sesión).

### 8.4 Validación
| Prueba | Resultado |
|---|---|
| Lockstep `ven` con todas las opciones cambiadas y `sin0` (revisor, 15 escenarios no usados por los agentes) | 15/15 y 15/15 (sin0 byte a byte = T5.80) |
| Lockstep final tras los ajustes de la sesión (6 escenarios, sin0 y ven con capas) | 6/6 IGUAL |
| Menú abierto frente a sin menú, con mando virtual (A y R) | PAD_LOG igual; canónicas 61/61 (A) y 27/27 (R) |
| Puerta golden con capa y opciones cambiadas / sin nada | IGUAL 64/64 / IGUAL 64/64 |
| Asistente en el juego (`asistente_juego.py`): descartar = igual; guardar = el mandos.ini de la terminal y el juego recibe el perfil nuevo desde la pausa | OK en G4NJDA y SG4JDA |
| ctest | 76/76 y 88/88 (nuevas: entreno_opciones, entreno_menu, entrada_sdl_menu, asignacion, entreno_asistente, asistente_juego opcional); ×10 sin fallos |

Coste: la interfaz, 5-23 µs por frame; una imagen de pausa con el menú, 66-109 µs.

### 8.5 Sesión con el usuario (12/11/26)
`ver` y cuatro `entreno` con el 8BitDo y el Xbox (build/t721b/sesion/). Tamaño del menú: bien («ya definiremos sus elementos y su aspecto
final más tarde»); navegación con el mando: bien; el asistente: los 16 pasos, guardar y recarga. Cambios pedidos y hechos en la sesión:
F10/F8 como interruptor (al cerrar, el juego sigue); **el toque de Back/SELECT abre el menú** (START es Options; la pausa sola queda en
F1); F10 abre siempre en Visor y F8 en Mandos; el comentario de la cabecera del perfil se conserva; panel compacto deshabilitado con su
porqué cuando hay franjas; 4 jugadores como el HUD; sin tarjeta del teclado; rastro de medio segundo.

### 8.6 Lo que queda
- **El aspecto final del menú** (el usuario lo definirá más adelante); retoques que vio el revisor: hueco bajo las filas, el «× 1.00» pisa
  el tirador, el resalte de Z tapa el borde de R en el dibujo del mando.
- **Pestaña Pantalla (4:3 / 16:9):** se habilita si en T7.22 el 16:9 sale adelante; con 16:9 los paneles ya no caben en las franjas.
- **Las capas cambiadas con F3/F4/F5 acaban en entreno.ini** al cerrar el menú (es lo que se ve: se deja así).
- Sticks y gatillos se tragan solo por encima del 50 % al cerrar el menú; el teclado no sale en la lista del asistente; sin modo «en
  crudo» en pantalla; con el Qanba (sin stick C) los 4 pasos del C esperan 8 s salvo → en el teclado.
- `port/src/gfx/sobre_vacios.c` (temporal de T7.21a, sin versionar) sigue en build/LIMPIEZA.md.
- Esferas sobre la pantalla 2D de «VS / 3 Man Elimination» (sg4_4p, frame 2600): de T7.21a, por mirar.

<!-- RKO (13/11/26 20:37) — T7.23 -->
## 9. T7.23 · Proyectiles y agarres
Dos opciones más de la pestaña Visor (`[visor] proyectiles` y `agarres`, apagadas por defecto), con la capa de cajas: las cajas de los
proyectiles (rojas mientras pueden golpear) y el rango de agarre como un sector a ras de suelo (verde si el agarre conectaría ahora, ámbar
si no). Se leen con `visor_leer_extra` (una extensión aparte de VisorFrame) en la misma instantánea retrasada un cierre. Detalle, cómo
decide el juego un agarre y la validación en docs/f7/proyectiles-agarres.md.

<!-- RKO (15/11/26 12:53) — T8.3b: idioma y color de la interfaz -->
## 10. T8.3b · Idioma (Español / English) y color de las ventanas

Pedido por el usuario el 15/11/26, entre T8.3 y T8.4. Pestaña **«Interfaz»** del menú F10 («Interface» en inglés), **entre Visor y Colores**
(orden: Visor, Interfaz, Colores, Mandos, Pantalla, Sonido), sección `[interfaz]` del `entreno.ini`:

| Clave | Valores | Qué hace |
|---|---|---|
| `idioma` | `es` (por defecto) · `en` | el idioma de **toda la interfaz del port**: menú F10, asistente de mandos, tarjetas del mando, avisos y pausa sobre la imagen, paneles del visor. **No** cambian el texto del juego ni los mensajes de la terminal (stderr, siempre en español). Cambia al momento |
| `color` | `gris` (por defecto) · `azul` · `verde` · `amarillo` · `rojo` · `naranja` · `rosa` | el color de **las ventanas del port** (el menú F10 y el asistente, que se dibuja dentro): fondo, bordes, pestaña activa, selección, casillas y acento. **`gris` = el aspecto de siempre**. No cambian los paneles del visor, las tarjetas ni los colores con significado (cajas de golpe, estado del asistente) |

Por encima del fichero, para pruebas: `SCON4_VENTANA_IDIOMA=es|en` y `SCON4_VENTANA_TEMA=<color>` (no se cuelan en el fichero salvo que se
cambien en el menú).

**Cómo está hecho.** Catálogo de textos en `port/src/gfx/textos.{h,cpp}` con X-macros `TX(id, es, en)` en un fichero por dueño
(`textos_a.inc`: menú y asistente; `textos_b.inc`: capa sobre la imagen y paneles); `tx(id)` da la cadena en el idioma actual y un id sin
entrada no compila. Los mensajes que se guardan (resultado de guardar, avisos del asistente) se guardan como id y datos y se componen al
dibujar, así que cambian al momento. Temas en `port/src/gfx/tema.{h,cpp}`: `gris` da exactamente las constantes de antes; los otros seis,
la misma paleta oscura teñida, con contraste de texto ≥ 4,5:1 (WCAG) en todos. Inglés americano con la terminología de los juegos de lucha
(frame data, startup/active/recovery, frame advantage, hitbox/hurtbox, throw, input history, D-pad, C-stick).

**Validación.** `test_textos` (las dos lenguas completas, mismos formatos `%d`/`%s`, ninguna palabra española en el inglés salvo
excepciones por id) y `test_tema` (gris = antes, contraste de los siete); la prueba del menú recorre todas las pestañas y filas en los dos
idiomas leyendo lo que de verdad se dibuja (`ImGui::LogToBuffer`) y mide que el inglés quepa; `test_visor_paneles` repite el dibujo en
inglés. Con `es` + `gris`, las capturas del juego son idénticas a las de antes salvo la pestaña nueva. Regresión 75 × 4 al cierre del tramo.
