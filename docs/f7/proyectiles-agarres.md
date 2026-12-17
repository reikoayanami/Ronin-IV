<!-- RKO (13/11/26 20:37) — T7.23: proyectiles y agarres en el visor (opcionales, apagados por defecto) -->
# T7.23 · Proyectiles y agarres en el visor

ADR 006, fila T7.23 (tramo M8 de docs/f7/mando.md, opcional en el plan). Hecho por dos agentes (A los proyectiles, B los agarres) y un
revisor (R), con una sesión del usuario al final. Commit 0b57e0a.

## 1. Cómo se usa
- **Sobre la imagen:** `entreno.ini` → `[visor] proyectiles = si` y `agarres = si` (las dos, **no** por defecto), o las filas «Cajas de
  los proyectiles» y «Rango de agarre» al final de la pestaña Visor del menú. Se pintan con la capa de cajas (F3) encendida.
- **Colores** (pestaña Colores; «restablecer» los devuelve): `proyectil_golpea` (ff404069, el rojo de la TOUCH del juego),
  `agarre_rango` (ffc83228, ámbar) y `agarre_conecta` (3cff6e5a, verde); el canal A es la opacidad del relleno.
- **Visor 2D:** `SCON4_VISOR_CAPAS=…,proyectiles,agarres` (fuera de «todas»).
- **Volcado:** `SCON4_FRAMEDATA_EXTRA=F` (filas `proy` y `agar`; columnas en tools/framedata/README.md). El TSV de `SCON4_FRAMEDATA` no
  cambia. **Herramientas:** `tools/framedata/fd_proy.py` (arranque, activos, vida, golpe y alcance de cada proyectil) y
  `tools/framedata/fd_agarre.py` (cada Y nueva frente a la predicción del frame anterior).

## 2. Los proyectiles (A)
- **Dónde viven:** 5 listas en `lbl_80243578` (`get_projectiles(i)`, eft_proj.c; la misma dirección en G4NJDA y SG4JDA): 0-3 las de
  cada equipo, 4 la común. `spawn_projectile` (0x47 de la VM de efectos) → `create_projectile`: un bloque de 0x204 B del pool del equipo
  con +0x60 dueño, +0xCC su puerto, +0xD0 número de serie, +0x58 nodo de cajas, +0x2C número de golpe y +0x18 = −1 (golpe apagado).
  Cada frame: `update_projectiles` → `update_projectile` → `fn_8005F910` / `fn_8005F1E0`; después `fn_8010D9F4`, el choque entre ellos.
- **Cajas:** el nodo +0x58 tiene el formato de los de los luchadores. Golpean la caja 0 y de la 2 en adelante; **la 1 solo sirve para el
  choque entre proyectiles** (`fn_8005D39C`). En los kunais: 0 = cápsula de barrido de radio 0,1, 1 = esfera de radio 3 (choque),
  2 = esfera de radio 2 (el golpe). No tienen esferas de recepción frente a los luchadores.
- **«Golpea»:** +0x28 ≠ 0, +0x18 ≠ −1 y +0x10 con 0x20 sin 0x8000. La TOUCH del juego (`fn_8010D7BC`) no mira +0x10 y sigue pintando en
  rojo el que ya golpeó o se clavó; **el nuestro, rojo solo si de verdad puede golpear**, y si no, del color del dueño.
- **Dibujo:** cajas de golpe (rojas si golpea), la de choque solo con el trazo a media opacidad, un punto en la posición; la misma
  instantánea retrasada un cierre que los luchadores. `VISOR_MAX_PROY` = 128 (Tenten con guardia llena más de 32; el TSV avisa si no caben).
- **Frame data:** el «golpe» de `fd_proy.py` coincide con el `primer_golpe` de las filas «*» de framedata.py en todos los casos con el
  luchador de dueño (Naruto 176/225/227, Sasuke 176, Tenten 179/227, Kakashi 176/227, Temari 176/179/227; Kankuro 176, sobre la acción de
  la marioneta, que es la que lanza).

## 3. Los agarres (B)
**No los deciden cajas.** Lo que decía mando.md («el tipo 0x1000 de +0x138 y `throw_check`, que mide distancias») no era así:
`throw_check` aplica lo ya decidido; el 0x1000 de +0x138 deja golpear a un rival «intocable»; las cajas de radio < 0 existen en el código
pero no salen en ningún volcado. Los golpes que agarran (0x800 de +0x138: técnicas finales, Kakashi 2A…) conectan con su caja normal.

Cada frame, con el estado del anterior:
1. `fn_8005FE04` completa la cadena de una entrada de la **tabla +0x54C** (5Y = «Y nueva») y pone +0x7FC = flags, +0x800 = acción − 0xA0
   y **+0x804 = 0,1 · f, el rango**.
2. `throw_logic` (code_80063284.c, desde `chr_update`) llama a **`is_throw_connected(a, b)`**: distancia en el plano XZ del **hueso 6** de a
   a los **huesos 6 o 3** de b ≤ el rango; ángulo en **±0xE38 (±20°)**; estados (a libre y en el suelo; b agarrable: no atacando hasta que
   se apague su golpe, no invulnerable a agarres, no ya agarrado) y el tipo de la entrada (de pie / agachado / en el aire). Si los dos se
   agarran en el mismo frame con el mismo resultado, se anulan.
- **Rangos:** 5Y **11,2** en los 20 de G4NJDA y en 37 de SCON4 (Karasu no tiene agarre de suelo); el aéreo (402, j.Y) **15**: en G4NJDA
  solo Kakashi, Naruto y Kiba; en SCON4, 21 personajes (Ino entre ellos). La tabla cambia con el estado: se lee cada frame.
- **Dibujo** (criterio de juego: «si pulso Y ahora, ¿agarro?»): un **sector de ±20°** con radio = el rango desde el hueso 6, a ras de suelo
  (los aéreos, a la altura del hueso), con un poste corto en la punta (la cámara del combate es baja); los dos puntos del rival que mide el
  juego; **verde si conectaría, ámbar si no**, solo el contorno tenue si el propio luchador no puede agarrar, nada mientras agarra o lo
  agarran, trazo doble con el agarre pedido; y una etiqueta: «AGARRA 10.9/11.2», «lejos 11.4/11.2», «ángulo −80°», «no agarrable»,
  «en el aire / agachado». Para los dos luchadores.
- Sin libm: raíz y atan2 propias (pueden diferir en 1 unidad solo en el borde exacto; en las Y medidas, nunca).

## 4. Validación
| Prueba | Resultado |
|---|---|
| Predicción de agarres frente al juego, frame a frame (`fd_agarre.py`) | 1481 Y sin fallos (los 20 de G4NJDA y los 38 de SCON4 a 12 distancias, un 2人で対戦 a dos mandos); frontera: conecta a 11,175 y falla a 11,211 con rango 11,2 |
| Las dos partidas de la sesión del usuario, reproducidas | G4NJDA 123/123 Y; SCON4 5/5 (4 agarres aéreos de Ino a Naruto, todos en verde antes) |
| Proyectiles frente a la TOUCH del juego (arnés de pruebas fuera del port) | Ino, Temari y Tenten: mismo sitio y mismo radio (la TOUCH va un frame por detrás) |
| TSV de `SCON4_FRAMEDATA` y `SCON4_PAD_LOG` con el volcado extra | byte a byte iguales a HEAD (fd_golpe, fd_bloqueo, fd_aire) |
| Lockstep frente a T5.80 con proyectiles, agarres y la capa de cajas | A 6/6, B 5/5, R 9/9 sin0 y 9/9 ven (Tenten, Temari, Kankuro, 3 y 4 jugadores), final 3/3 y 3/3 |
| Capturas `_sobre.png` sin las opciones nuevas | iguales a HEAD (19/19, 11/11, 17/17, 6/6) |
| Puerta golden · ctest · check.sh · estado_host | 64/64 · 79/79 y 91/91 · OK · al día (`fdx_out`, `x.%` = herramienta) |

R encontró un fallo leve de fidelidad (con 0x200/0x400 y el rival en el aire el juego sale en el acto; no lo combina ninguna entrada
medida): arreglado con su parche. La sesión destapó un falso fallo de `fd_agarre.py` (una Y pulsada mientras ya agarraba), corregido.
El pad.log distinto del arnés de la TOUCH es esperable: escribe en la RAM y enciende un dibujo del juego; la lógica no se separa.

## 5. Sesión con el usuario (13/11/26)
Entrenamiento de G4NJDA (Ino contra Naruto) y de SCON4 (el mismo par; el guion deja al usuario en la selección), en 16:9.
«Los proyectiles bien»; el agarre «se entiende»; se deja así. En G4NJDA el verde «con Naruto saltando» eran los frames en que tocaba el
suelo entre saltos (el visor acertó); Ino no tiene agarre aéreo en G4NJDA. Las acciones del muñeco (de pie, salto…) ya están en la
pausa del juego (相手の動作 / 2P Action, traducida en SCON4): no hace falta otra opción nuestra.

## 6. Lo que queda
- El sector del agarre aéreo, a la altura del hueso, puede quedar sobre el marcador (lo vio R; en la sesión no se apreció).
- Sin la rama de las repeticiones (`fn_800D0E68`), sin la ruptura de agarres, el choque de agarres no se predice; en 4 jugadores se
  predice contra el objetivo o el más cercano. Proyectiles: sin la prueba a ras de suelo (0x20000 de +0x9C) ni la caja orientada.
- En modo «vivo», con las opciones encendidas, la extensión se lee aunque la capa de cajas esté apagada (coste, no correctitud).
