<!-- RKO (13/11/26 10:56) — T7.22b: la imagen panorámica 16:9 sin tocar el juego -->
# T7.22b · La imagen panorámica 16:9 (sin tocar el juego)

ADR 006, fila T7.22b. Decisión del usuario (12/11/26): «nivel 1», sin tocar el juego; el nivel 2 (ensanchar la cámara del juego, que
cambiaría la simulación) solo si faltaran objetos en los bordes. Hecho por tres agentes (A el traductor y aurora, B el 2D y los bordes,
C la opción y la interfaz) y un revisor, con la sesión del usuario al final. Commit eea86cd.

## 1. Cómo se usa
- **Por defecto, 16:9 con la ventana visible** (decisión del usuario en la sesión del 13/11/26) y 4:3 con la ventana oculta (pruebas,
  capturas y referencias de imagen, sin tocar nada). Lo que diga `entreno.ini` manda: `[pantalla] formato = 4:3` arranca en 4:3.
- **En el juego:** menú de entrenamiento → pestaña **Pantalla** → 4:3 / 16:9; se aplica **al seguir** (al cerrar el menú o con F1/F2), y la
  fila dice «al seguir» mientras tanto. F11 y cambiar el tamaño de la ventana se adaptan solos, también en la pausa.
- **Pruebas:** `SCON4_VENTANA_FORMATO=4:3|16:9` (manda sobre el fichero al arrancar y no se guarda en él). Capturas 16:9: la canónica de
  853×480 (el EFB a escala 1).

## 2. Cómo funciona
- **El EFB lógico de aurora sigue en 640×480** (el viewport, el scissor y las copias del juego no se tocan) y **el físico pasa a 16:9**
  (853×480 a escala 1, o la ventana a 16:9; 1920×1080 a pantalla completa). aurora ya mapea lógico → físico con una escala por eje, así que se
  rasteriza a 16:9 nítido. `gxtrad` compensa con **k = (640/480)·(alto/ancho)** del EFB real (0,7503 a 853×480; 0,75 exacto a 1920×1080).
- **Regla del 2D («v5»; gxtrad.c, `ancho_clase`), decidida en cada dibujo con el estado vigente AL DIBUJAR:**
  0. viewport distinto de 640×480 → tal cual (las sombras a textura);
  1. perspectiva → **a lo ancho** (P0 y P1 × k: más mundo a los lados, sin deformar);
  2. ortográfica que cubre el viewport y no escribe color (borrados de Z), o no lee textura (fundidos), o lee la copia de pantalla → tal cual;
  3. ortográfica que cubre el viewport con una textura propia (una imagen 2D a pantalla entera: título, menús, selección, carteles) → al 4:3
     central, y **el frame siguiente es de MENÚ** (todo al centro, también el 3D);
  4. el resto de ortográficas (el HUD) → **al 4:3 central** (viewport y scissor × k alrededor de x = 320).
- **La banda negra del truco de T7.10** no era suelo en ortográfica: `HSD_ShadowStartRender` escribe la proyección antes que el viewport, y
  mirarla al escribirla comprimía el quad que rellena la textura de sombra. Decidiendo al dibujar, desaparece.
- **La copia de pantalla** (fundidos, estela, aura, refracción) guarda ya la imagen ancha; quien la lee con coordenadas calculadas para 4:3
  (`GXProject`/640: la refracción de `fn_8014DC18`/`fn_80147F94`, el aura en sprites) lleva la s del vértice reescrita (u → 0,5 + k·(u − 0,5)),
  también con TEXMTX0.
- **La interfaz** (T7.21a/b) sigue a lo presentado: sin franjas, el panel compacto va en el 4:3 central jugando y la columna entera en las
  bandas en la pausa; tarjetas del mando en las esquinas; el visor proyecta las cajas con k.

## 3. Validación
| Prueba | Resultado |
|---|---|
| Lockstep `ven` 16:9 y 4:3 frente a T5.80 (revisor, 16 escenarios no usados por los agentes) | 16/16 y 16/16 IGUAL; .frames y .fifo 16:9 = 4:3 (32/32) |
| Cambio en caliente 4:3 → 16:9 a mitad de combate | PAD_LOG y GXFIFO_LOG iguales a 4:3 entero y a 16:9 entero |
| Puerta golden en 4:3 | IGUAL 64/64 |
| Lockstep final (tras el 16:9 por defecto) | sin0 4/4 y ven 4/4 |
| ctest | 79/79 y 91/91; ×5 sin fallos |
| Coste | gxtrad +3 %; aurora según los píxeles; CPU del hilo principal igual |

**Lo que falta en los bordes (B): nada por recorte del juego.** En los 29 escenarios de combate alcanzados (805 142 frames) el juego dibuja de
media 5,7 listas de dibujo enteras fuera del 4:3 en el 85 % de los frames: ni HSD ni el juego recortan a la pantalla, ni las partículas. Lo
que aparece de golpe en los lados (1-3 veces cada 1000 frames) son sucesos del juego (kawarimi, cambios de pieza, efectos que empiezan). **El
nivel 2 no hace falta.** Sin medir: escenarios 14, 18 y 30 (ninguna partida de prueba llega).

## 4. Sesión con el usuario (13/11/26)
Dos `ver` en 16:9 (F11, redimensionar, pausa, cambio de formato en caliente) y un `jugar` (VS de SCON4 con el 8BitDo y el Xbox, a pantalla
completa a 1920×1080): «me convence mucho», «de momento me gusta esta opción de 16:9». F11 se adapta bien; elegir el formato y que se aplique
al cerrar con F10, bien. **Le confunde que título, menús y selección sigan en 4:3** (no se pueden ensanchar sin deformar sus fondos 2D): pide
**marcos decorativos como los ports de juegos retro**, para más adelante. Y que el port lleve **16:9 por defecto** (hecho).

## 5. Lo que queda
- **Marcos decorativos** para las pantallas que siguen en 4:3 (opción «Franjas: negras / marco», imágenes cargables, uno de serie propio). <!-- RKO (13/11/26 22:05) -->**Hechos en T7.24a**, con el marcador estirado (docs/f7/marcos.md).
- Escenarios 14, 18 y 30 sin medir; la clase MENÚ llega con un frame de retraso (cae en fundidos); en el cartel 対戦 → combate el escenario
  asoma por los lados; los rótulos que entran desde fuera (いざ尋常に, Get Ready) aparecen en el borde del 4:3; dffview y hsdview sin 16:9.
