<!-- RKO (16/10/26 18:43) — T5.68 (framedata) -->
<!-- RKO (16/10/26 19:26) — T5.68 (rev-framedata): revisión adversarial: hitstun/blockstun no son frames, «inactivo», «cortada», daño de golpes seguidos, límites de «libre», RAM entera, esperas del script y comparación en contexto -->
<!-- RKO (13/11/26 19:15) — T7.23 (A): SCON4_FRAMEDATA_EXTRA (proyectiles) y fd_proy.py -->
<!-- RKO (13/11/26 19:32) — T7.23 (B): filas «agar» de SCON4_FRAMEDATA_EXTRA (agarres) -->
<!-- RKO (21/10/26 19:57) — T5.71 s2 (framedata): etiquetas de cada acción (tabla de entrada del script + volcados), entradas nuevas detrás de X, la pasada bloqueada de SCON4 y los personajes 15 y 17 -->
# Frame data del port (fase 1 de la ADR 005)

Volcado sin ventana del estado de combate de cada luchador, frame a frame, y la tabla de frame data que sale de él.
La superposición visual (cajas encima del combate) es de F7.

## Piezas
| fichero | qué hace |
|---|---|
| `port/src/os/framedata.c` | `SCON4_FRAMEDATA=salida.tsv`: una fila por frame lógico de combate (escenas 6 y 7) y por luchador de `GameCfg.chr[0..11]` |
| `port/src/os/pad.c` | el gancho: `gos_framedata_frame()` va en el mismo gancho que `SCON4_PAD_REPLAY` (al entrar en `HSD_PadRenewMasterStatus`, una vez por frame lógico, después de inyectar la fila del mando). Sin ninguna de las tres variables el gancho sigue a NULL |
| `tools/framedata/framedata.py` | tabla por acción (arranque, activos, total, recuperación, ventaja en golpe y en bloqueo, daño, guardia…); `--detalle`, una fila por ejecución; `--estado F0 F1`, el estado frame a frame |
| `tools/framedata/script_check.py` | contraste de las ventanas activas y de los parámetros medidos con las instrucciones 0x21/05-07 del script del personaje (chr_tbl) |
| `tools/framedata/run_fd.sh` | `run_fd.sh ESCENARIO SALIDA [FRAMES]`: ejecución con mando + volcado + tablas (variables `BIN`, `ISO=G4NJDA/SG4JDA`, `HUECO`) |
| `tools/framedata/fd_pj.py` | (T5.69) `fd_pj.py PLANTILLA.pad PJ`: la plantilla fd_*.pad (Ino) con el camino más corto hasta el personaje PJ en el anillo de selección (SY- o SY+, como mucho 10 pasos: las marcas absolutas @2100/@2300 siguen valiendo). (T5.70) `--anillo sg4`: el anillo de SCON4 (39 casillas, hasta 19 pasos: el combate empieza más tarde, pero antes del @2300); `--pos=K`: K pasos sin conocer el anillo (sondas) |
| `tools/framedata/fd_todos.sh` | (T5.69) `fd_todos.sh SALIDA [PJ…]`: las tres pasadas de cada personaje (los 20 del anillo sin PJ), 3 a la vez (`JOBS`), ~25 s cada una, y la tabla combinada `SALIDA/pjN.tabla.tsv` (framedata.py con los tres volcados). (T5.70) Con `ISO=SG4JDA`: los 38 personajes de SCON4 que llegan a combate y solo golpe y aire (`ESCENARIOS`), ~11,5 min. (T5.71 s2) Con `ISO=SG4JDA`, también `bloqueo_sg4` por defecto; `FRAMES` (15 500) es el tope de cada pasada, que ahora dura ~15 200 frames (~30 s): G4NJDA 11,5 min, SG4JDA ~20 min |
| `tools/framedata/fd_manual.py` | (T5.69) `fd_manual.py DIR PJ… > datos.json`: las tablas combinadas en filas para docs/manual/framedata.html (notación numérica y notas automáticas). (T5.71 s2) La etiqueta y la nota de cada acción salen de `etiquetas.json` (`--version G4NJDA/SG4JDA`) |
| `tools/framedata/tabla_entrada.py` | (T5.71 s2) `tabla_entrada.py [--iso ISO] [PJ…] [--json]`: qué entrada da cada acción, leído del script y del DOL sin ejecutar nada (entrada fija, tabla de entrada del script, continuaciones al conectar y acciones pedidas; ver «Etiquetas») |
| `tools/framedata/fd_entradas.py` | (T5.71 s2) `fd_entradas.py DIR PJ… [--json]`: para cada ejecución medida, el tramo del guion que la precede (con la dirección real del personaje si está el volcado) y la acción anterior del tramo |
| `tools/framedata/fd_etiquetas.py` | (T5.71 s2) `fd_etiquetas.py --version V DIR [PJ…]`: junta las dos pruebas y escribe `etiquetas.json` (conserva las entradas con `"manual": true` y los campos `nombre`/`identificacion`) |
| `tools/framedata/etiquetas.json` | (T5.71 s2) por versión y personaje: `corto` y, por acción medida, `etiqueta` (notación), `nota` y `pruebas`. Solo números de acción, etiquetas y notas |
| `tools/pad/fd_aire.pad`, `fd_golpe.pad`, `fd_bloqueo.pad` | los ataques básicos de ino (9) contra el muñeco del entrenamiento (8): al aire, conectando y bloqueados. (T5.71 s2) Detrás de X: ↓X, →X, j.Y, ←X y X otra vez |
| `tools/framedata/fd_sg4.py`, `tools/pad/fd_golpe_sg4.pad`, `fd_aire_sg4.pad`, `fd_bloqueo_sg4.pad` | (T5.71 s2) las tres pasadas para SCON4 (ISO=SG4JDA) en las condiciones del entrenamiento de G4NJDA: entran por スリーマンセル (que SCON4 convierte en 1 contra 1 con la pausa normal) y ponen «2P Action» = Record, «Chakra Recovery» = ON y, en bloqueo, «Guard» = ON (`fd_sg4.py PLANTILLA > fd_X_sg4.pad`) |

**Solo lectura.** framedata.c no escribe en la RAM de consola ni llama a nada del juego: solo lee con `DP()` (cada
puntero se comprueba contra 0x80000000-0x81800000 antes de seguirlo, para que un luchador a medio crear no aborte) y la
geometría se calcula con floats del PC solo para mostrarla. Comprobado: el hash por frame de `SCON4_PAD_LOG` sale
idéntico con y sin `SCON4_FRAMEDATA` y, como ese hash no cubre el montón (donde viven los ChrP), también la RAM entera
de consola (ver «Comprobaciones»).

## Cuándo se toma la fila
`handle_controller_inputs` suma 1 al contador de frames lógicos (GameState+0x34) y llama a `HSD_PadRenewMasterStatus`;
ahí, el estado es el que dejó la lógica del frame anterior (`TsksExec` + `wP_RunObjectFrameFunctions`). La fila lleva
ese frame anterior: **la fila F es el estado tras la lógica del frame F**, el mismo número que la fila de la tabla de
`SCON4_PAD_REPLAY` cuya entrada lo produjo. Una acción pedida con el mando en el frame F ya sale en curso en la fila F
(`fa` = 1).

## Columnas
Tiempos en frames; los temporizadores del juego van en 1/256 de frame (unidades de +0x238) y se escriben divididos
(con decimales si la velocidad de la acción no es 0x100); `-1` es «sin temporizador». Desplazamientos sobre el ChrP del
luchador (`include/game/chr.h`).

| columna | origen | significado (de dónde sale) |
|---|---|---|
| frame | GameState+0x34 − 1 | frame lógico (ver arriba) |
| escena | GameState+0x44 | 6 combate, 7 misión |
| hueco | i de GameCfg.chr[i] | 0 = P1, 1 = el rival; los huecos altos son acompañantes (bit 0x01000000 de +0x0) |
| pj, nombre | +0x1C, lbl_80208800[pj] | personaje y su nombre corto (chr_file.c) |
| cpu | +0x10 | 0 = jugador; en el entrenamiento, 0x11 + la opción «相手の動作» (damage_rumble_if_not_cpu, training_mode_menu_handler) |
| vida, vmax | +0x27C − +0x260, +0x27C | vida que queda y máxima; +0x260 es el daño acumulado y el KO llega con +0x260 > +0x27C (damage_handler) |
| ult_dano | +0x288 | último daño aplicado (damage_handler lo copia de +0x280) |
| guardia, gmax | +0x294, +0x298 | indicador de guardia y su máximo (guard_meter_add, guard_break_check) |
| chakra | +0x28C | chakra (0x3C00 = lleno) |
| pedida, curso, defecto | +0x23C, +0x240, +0x248 | máquina de acciones (check_new_action, chr_act.c); ≥ 0xA0 = movimiento de la tabla de entrada; ≥ 0x1000 = acción que pone otro (agarres) |
| mov | +0x250 | índice del movimiento (acción − 0xA0; se queda con el último) |
| fa | +0x258 | frame dentro de la acción: check_new_action lo pone a 0 y fn_80017088 le suma +0x238 cada frame, así que la primera fila de la acción vale 1 (lo lee el script con 0x24/0B) |
| vel | +0x238 | velocidad de la acción (0x100 = normal; set_timer_decrement) |
| anim | reproductor +0x114 → +0xC × 60 | frame de la animación |
| x, y, z, suelo, ang | +0x19C/+0x1A0/+0x1A4, +0x174, +0x1B0 | posición, altura del suelo y orientación (fn_8003C7DC, fn_8003DA84) |
| ent, ent_nueva | +0x3BE, +0x3C0 | entrada del personaje en el frame (pulsada y nueva; fn_80042554): 1/2/4/8 direcciones (ya en espejo), 0x10/0x20 botones de golpe (B/A), 0x80, 0x100 mira a la izquierda, 0x400 guardia, 0x800/0x1000 esquivas |
| f0 … f87c | +0x0, +0x128, +0x12C, +0x130, +0x138, +0x140, +0x148, +0x87C | flags en hexadecimal. +0x128: 0x80000000 atacando, 0x40000000 agarre/especial, 0x30000 golpeado, 0x40000 levantándose (invulnerable); +0x138: tipo de golpe (0x38 fuerza; 0x80 alto, 0x100 bajo, 0x1000 agarre); +0x12C: 0x02000000 acaba de guardar, 0x04000000 acaba de recibir (damage_stuff) |
| libre | bit 0x10000000 de +0x12C | 1 = en este frame get_chr_action pasó por el paso «de pie» (fn_8001900C, set_pf_flag_normal, fn_80019464), que acepta entradas; fn_80017B98 lo borra cada frame. Es el «puede actuar» de la tabla. Límites (rev-framedata, del C de code_800180e8.c): con +0x2EC > 0 (30 frames al empezar la ronda; 10 tras las acciones 0x7E/0x7F; 10 en una rama de fn_800185D4) está libre pero no puede ni guardar ni atacar; con el bit 0x40 de +0x128 (set_pf_flag_normal) fn_800185D4 no mira la tabla de entrada; y throw_check, get_special_chr_action y get_roll van antes del paso «de pie», así que algunas opciones (agarres, especiales, esquivas, sustitución) pueden salir con libre = 0. Nada de eso aparece en las tablas de T5.68 (ni 0x7E/0x7F ni filas libres con 0x40/0x200 en +0x128) |
| g_espera | +0x2B0 | frames hasta que se activa la caja de golpe (set_hitbox_timer t0; fn_80017088 lo descuenta) |
| g_dur | +0x2AC | frames hasta que se apaga (t1, contado desde la misma llamada, en paralelo) |
| g_fin | +0x2B4 | frames desde que se apagó (ventana de cadena de cmd_window); -1 sin ella |
| g_activo | +0x15C ≠ -1 | caja activa: el temporizador la pone a 0 al activarse y a -1 al apagarse; fn_8003D548 no deja golpear con -1 |
| g_nuevo | bit 0x800 de +0x148 | se acaba de activar (número de golpe nuevo); dura un frame (fn_80017B98 lo borra) |
| g_num | +0x8CC | número del golpe (GameCfg+0x221C → +0x34 + 1); el rival lo anota y no vuelve a recibir el mismo |
| g_dano | +0x2BC | daño a la vida del golpe (×k/128 en damage_stuff; set_pow_dmg_grd lo llama «potencia») |
| g_aturd | +0x2C8 | aturdimiento base (en damage_stuff, hitstun y blockstun salen de él; si es igual a g_dano, de la tabla por fuerza; set_pow_dmg_grd lo llama «daño») |
| g_guardia | +0x29C | daño a la guardia (×15 en guard_break_check) |
| g_ang, g_dir | +0x2C0, +0x2B8 | ángulo y dirección de set_ang_dir (la dirección cambia de signo con el espejo) |
| n_recib, golpe_recib | +0x950, anillo +0x8D0 | golpes recibidos (índice del anillo de 32, fn_8003C6B8) y el número del último; si coincide con g_num del rival, fue su caja; si no, un proyectil (apply_projectile_flags anota el suyo) |
| hitstun, blockstun | +0x2E4, +0x2D8 | lo que deja damage_stuff al recibir y al guardar: frames con los que el script de la reacción estira su curva de retroceso (0x15/05 con +0x2E4; 0x15/02 y 0x15/06 con +0x2D8, que battle.c llama «retroceso»). +0x2E4 = aturdimiento del golpe (o, si es igual al daño, 0x10/0x13/0x17 o 0x13/0x17/0x1C por la fuerza +0x138 & 0x38), mínimo 16; +0x2D8 = el aturdimiento del golpe (si es igual al daño, 0xF/0x13/0x18 por la fuerza, o 0x12/0x16/0x1B con el bit 4 de la guardia) acotado a [6, 24] − 2, o a [16, 120] − 16 con ese bit. **No** son los frames sin poder actuar: B (160) deja hitstun 20 y el muñeco no está libre hasta 36 frames después del golpe; con guardia, blockstun 18 y 21 frames. El aturdimiento real es la columna `inactivo` de framedata.py. No bajan frame a frame |
| suelo_espera | +0x2DC | espera para levantarse en el suelo (fn_8001900C, code_800180e8.c) |
| guard12c, guard87c | +0x12C & 3, bit 0x10 de +0x87C | marcas de guardia de _defense_update |
| cajas | nodo +0x168 | cajas de golpe ocupadas (create_hitbox, battle.c): `i:flags:hueso:radio:p0:p1`, p0 = +0x20 (posición del frame anterior) y p1 = +0x30 (la actual): una cápsula de barrido; las dos pasan por la matriz +0x4 de la caja, como en fn_80069D00 (create_hitbox pone ahí &GameState, cuya cabecera es la identidad: comprobado con gdb en combate, así que p0/p1 ya son coordenadas de mundo). Radio < 0 = caja de distancia (fn_8003C7DC). `-` = ninguna |
| esferas | nodo +0x16C | esferas de recepción activas (las prueba fn_8006B114 contra cada caja): `i:flags:hueso:radio:centro` (tipo 4; con el bit 0x800, la traslación de su matriz +0x4, si no +0x20 por ella; tipo 8, cápsula con dos puntos). `*` tras el radio = escalado por la matriz (bit 0x10000, no aplicado). Al final, `/n` con las desactivadas (bit 0, fn_8003D2D4: invulnerabilidad por hueso) |

## La tabla (framedata.py)
Cuenta en frames lógicos desde la primera fila de la acción (frame 1). Definiciones en la cabecera del script:
**arranque** = frame de la acción con la caja ya activa (el golpe puede conectar ese mismo frame); **activos** = frames
con la caja activa; **total** = frames hasta el primero libre (una acción nueva puede empezar ahí: el frame de la
acción tras su último frame no es libre, porque get_chr_action corre antes de que el script cambie de acción);
**recuperación** = total − último frame activo; **ventaja** = primer frame libre del rival tras el golpe − primer
frame libre del atacante (positiva: el atacante actúa antes). Golpe/bloqueo se distinguen por +0x12C del rival en
el frame del golpe; **derribo** = el rival pasa por el bit 0x40000 de +0x128 (se levanta del suelo), y entonces la
ventaja incluye la caída. Los golpes que no salen de la caja del propio luchador (proyectiles, efectos) llevan `*` y su
arranque es la columna **primer_golpe**. Agarres: el rival pasa a una acción ≥ 0x1000. Si la acción siguiente es otro
ataque que empieza antes de volver a estar libre (combo o cancelación), la ejecución sale con **cadena** = esa acción y
sin total, recuperación ni ventaja: para medir un golpe suelto hay que dejar una pausa detrás (como hacen los fd_*.pad).
Varios valores de una columna (`2/26`) = ejecuciones que no coinciden (aquí, la caja que el golpe corta en damage_stuff
o la distancia de un proyectil).

Revisión (rev-framedata, T5.68): **inactivo** (`inact_golpe`/`inact_bloqueo` en la tabla) = frames desde el último golpe
hasta el primer frame libre del rival, el aturdimiento real medido (B: 36 en golpe, 21 bloqueado). **Cortada** = el
propio atacante recibe un golpe y la acción acaba en ese frame o el siguiente (o lo agarran): la ejecución sale con
`resultado` = cortada y `cortada_en`, y la tabla solo la cuenta en `n_cortada` (antes salía como «aire» con el total de
su reacción: en un VS COM, el B de Kakashi cortado en el frame 2 daba «total 39/45»). **Daño y guardia** de golpes a
1-3 frames uno de otro: cada ventana acaba donde empieza la del siguiente (antes se contaban dos veces: 225 y 227
bloqueados daban 4 y 3 de daño en el detalle, y son 2 y 2). **Activos** = frames con la caja activa (+0x15C ≠ −1)
**y** g_aturd (+0x2C8) ≠ 0: fn_8003D548, la única puerta hacia damage_stuff en el bucle de colisiones
(code_800376b0.c), no deja golpear con +0x2C8 = 0, así que el temporizador de ↑A (227, en el 11) y del agarre al aire
(400, en el 13), con 0/0/0, no es una caja que golpee (antes salían con arranque 11 y 13); `tramos_temp` (detalle)
guarda las ventanas del temporizador solo, que son las que script_check.py compara. **Parón** = frames en que el juego
no actualiza al luchador (misma acción, fa y temporizadores con velocidad ≠ 0: choques y golpes con parón global, o el
rival durante la técnica de X): no cuentan en arranque, activos, total ni recuperación (son frames de la acción) y sí
en la ventaja y en inactivo (frames lógicos; un parón global retrasa a los dos por igual); el detalle da cuántos hubo
(`paron`). En las pasadas de ino no hay ninguno dentro de sus acciones (el muñeco sí se congela 30 frames con la
técnica de X); en un VS COM (chr_vs_kak_nej.pad), un ↓B (163) de Neji tiene 10 frames de parón global, de los dos luchadores, con
la caja activa (13 activos en frames lógicos, 3 de verdad), y la tabla de entreno.pad del árbol de HEAD (tabla_head_entreno.tsv) daba 305 con 6/12/44
activos y son 6.

## Escenarios y tablas (T5.68)
`tools/framedata/run_fd.sh tools/pad/fd_golpe.pad build/…/golpe 10500` (los tres guiones, 10 456 frames). Menú con el
stick corregido (4 abajo → 練習, 1 a la izquierda → 技や連弾の練習, 10 abajo en la selección → ino); en combate, antes de
cada ataque, P1 anda 200 frames (atrás hasta la pared izquierda en fd_aire; adelante hasta pegarse al muñeco en la
esquina en fd_golpe/fd_bloqueo), ataca y espera 240 frames. fd_bloqueo abre antes la pausa y cambia la opción 6
(相手のガード) a ON.

**Requisitos del port** (T5.68; sin ellos el menú va a otro sitio o el personaje no recibe direcciones):
- `handle_stick_movement` (pad0.c) con la media anchura de sector 0.5·scale (trabajo «personajes» de T5.68);
- `fn_80042554` con `raw` de 32 bits y el prototipo de `fn_80042C40` en chr_phys.c igual: con `u16` se pierden las
  direcciones del stick (0x10000-0x80000) y el jugador no anda, no salta ni hace golpes con dirección; y la
  orientación con el signo del s16 (`slwi 16 + srawi 16 + srwi 31` del asm), que en HEAD da 3 DISTINTOS en ppcdiff
  (propuesta con las dos cosas: build/t568/framedata/chr_phys_raw_u32.patch; ppcdiff 2000 casos, 0 DISTINTOS, 100 %;
  la orientación solo cambia el bit 0x100 de la entrada del muñeco en algún frame, no la tabla);
- solo fd_bloqueo: `training_mode_option` con C (code_80042de8.c, trabajo «escenarios»): con el stub la opción no cambia.

Mapa de botones de ino visto en los volcados: B = 0x10 (acciones 160-163: neutro, →, ←, ↓; 224 en el aire, 226 con ↑),
A = 0x20 (176-179, 225 en el aire, 227 con ↑; 176 es un proyectil), Y = agarre (400/401), X = técnica de chakra
(289; con el chakra lleno y si conecta, sigue con 403, la técnica final), R = 30 y L = 31 (esquivas).

## Comprobaciones
1. **Solo lectura:** fd_golpe y fd_bloqueo con `SCON4_PAD_LOG` con y sin `SCON4_FRAMEDATA`: los dos `.frames`
   (frame, cola, fila, escena, botones y hash rotl5-xor de .data..bss) idénticos; igual con el árbol de HEAD sin más
   cambios que los de framedata y en la ejecución larga sin mando. Revisión (rev-framedata): también fd_aire y el VS COM
   de chr_vs_kak_nej.pad (Kakashi contra la CPU, con golpes de los dos lados). Ese hash **no cubre el montón**, donde
   están los ChrP (final/ y final2/ dan .frames idénticos y volcados distintos: el `ent` del muñeco cambia con la
   corrección de la orientación), así que se comprobó además la RAM entera de consola (MEM1, 0x80000000-0x81800000,
   md5 con gdb al entrar en gos_framedata_frame) en fd_bloqueo, frames 2620, 4800, 7470, 9700 y 10400: idéntica con
   `SCON4_PAD_LOG`, con `SCON4_PAD_LOG` + `SCON4_FRAMEDATA` y solo con `SCON4_FRAMEDATA`.
2. **Determinismo:** dos ejecuciones del mismo guion dan el mismo volcado (md5).
3. **Campos:** traza de B (160) frame a frame: g_espera baja de 14 a 0 y la caja se activa en el frame 15 (g_activo,
   g_nuevo, g_num nuevo); ese mismo frame el rival anota el golpe (n_recib, golpe_recib = g_num) y su hitstun pasa a 20
   (= g_aturd), y en el siguiente pierde 11 de vida (= g_dano, damage_handler); con guardia, su indicador baja 165
   (= 11 × 15).
4. **Contra el script** (`script_check.py`): cada ventana activa medida corresponde a un 0x21/07 del código de la
   acción en chr_tbl (t1 − t0 = frames activos y llamada en el frame arranque − t0 + 1; con t0 = 0 la caja se activa
   en la propia llamada, como con t0 = 1: rev-framedata usa t0 efectivo = max(t0, 1)) y el daño, el aturdimiento, la
   guardia y el ángulo medidos están entre sus 0x21/05 y 0x21/06: 0 discrepancias en las 16 acciones de ino de los tres
   escenarios (p. ej. 160: `21070026 000F0011` → t0 15, t1 17 → arranque 15, 2 activos; `21050026 000B0014 000B0000` →
   11/20/11).
5. **Esperas del script** (rev-framedata): con `SCON4_SEQ_TRACE` en fd_aire, el hilo de ino ejecuta cada 0x21/07 y
   escribe la acción pedida (+0x23C) en estos frames de la acción: 160 07(15,17) en el 1 y pide 1 en el 45; 161
   07(14,21)/54; 162 07(15,18)/50; 163 07(17,22)/50; 226 07(15,20) en el 1 y 07(3,7) en el 24 (activo 26-29)/58; 224
   07(9,14); 176 pide en el 53; 177 07(8,21)/80; 178 60; 179 07(16,24)/45; 227 07(11,12)/47; 400 07(13,14)/48; 289
   07(14,40) en el 32 (activo 45-70) y pide 0x68 en el 234 (los 50 frames de la 104 hasta el 284 entran en el total).
   Arranque = llamada + t0 − 1, activos = t1 − t0 y total = frame en que el script pide la acción siguiente: coinciden
   las 14 acciones al aire. En 160 se ven además las esperas: 0x20/12 hasta el 11, hasta el 15 (cápsulas 0x21/1D), el 16
   y el 17 (0x21/1E), y 0x13/06 (fin de la animación) hasta el 45.
6. **Comparación en contexto** (rev-framedata): árbol híbrido privado (tools/pad/hibrido.patch) con el C de las 16
   funciones que hacen la frame data quitado (fn_80017088, set_hitbox_timer, fn_80017B98, set_ang_dir, set_pow_dmg_grd,
   check_new_action, fn_80017B20, get_chr_action, fn_8001900C, set_pf_flag_normal, fn_80019464, fn_80019A5C,
   fn_800185D4, _defense_update, damage_stuff y damage_handler): con su asm interpretado, los volcados de fd_golpe,
   fd_bloqueo y fd_aire son idénticos byte a byte a los del C (y .data..bss, en los frames 2608 y 9700). El hash de
   `SCON4_PAD_LOG` sí cambia desde el frame 51 (antes de llamarse ninguna de ellas, la primera en el 120): una sola
   palabra, GXData+0x394, el relleno sin iniciar de un GXTlutObj que GXLoadTlut copia en su región; depende del binario,
   no de estas funciones.

## Resultados (T5.68): ino (9) contra el muñeco (8), G4NJDA
Tablas en build/t568/framedata/: `tabla_ino.tsv` (las tres pasadas juntas), `tabla_aire.tsv`, `tabla_golpe.tsv`,
`tabla_bloqueo.tsv`, `tabla_ino_detalle.tsv` (una fila por ejecución) y `tabla_ino_contraste_script.tsv`
(script_check.py, 0 discrepancias). Volcados en build/t568/framedata/final2/ (árbol con las tres correcciones).
Extracto (frames):

| entrada | acción | arranque | activos | total | recup. | ventaja golpe | ventaja bloqueo | daño | aturd. | guardia |
|---|---|---|---|---|---|---|---|---|---|---|
| B | 160 | 15 | 2 | 45 | 29 | +5 | −10 | 11 | 20 | 165 |
| →B | 161 | 14 | 7 | 54 | 34 | +84 (derribo) | −2 | 15 | 15 | 225 |
| ←B | 162 | 15 | 3 | 50 | 33 | +80 (derribo) | −11 | 15 (+1 al caer) | 15 | 225 |
| ↓B | 163 | 17 | 5 | 50 | 29 | +77 (derribo) | −14 | 12 | 12 | 180 |
| ↑B (salto y B) | 226 | 15, 26 | 5 + 4 | 58 | 29 | +82 (derribo) | −13 | 8 + 9 | 8 | 120 + 150 |
| B en el aire | 224 | 9 | 5 | 40 | 27 | (no conecta de pie) | | 12 | 12 | |
| A (proyectil) | 176 | golpe en 18 (pegado) / 38 (desde la pared) | | 53 | | −3 / +20 | −20 | 13 | | 0 (2 de daño) |
| →A | 177 | 8 | 13 | 80 | 60 | +38 (derribo) | −53 | 18 (+1) | 18 | 270 |
| ←A | 178 | sin caja (se aparta) | | 60 | | | | | | |
| ↓A | 179 | 16 | 8 | 45 | 22 | (no conectó en la esquina) | +14 | 15 | 15 | 225 |
| ↑A | 227 | sin caja que golpee (proyectil, golpe en 10-12; el temporizador del 11 lleva 0/0/0) | | 47 | | | −20 | | | |
| A en el aire | 225 | sin caja (proyectil, golpe en 16) | | 41 | | | −9 | | | |
| Y (agarre) | 400/401 | agarra en el frame 1 si está pegado | | 48 (al aire) / 105 | | +17 | | 0 | | |
| X | 289 | 45 | 26 (2 si conecta) | 284 | 214 | sigue con 403 (técnica final, 487 frames, 65 de daño) | | 10 | 10 | |

La ventaja con derribo cuenta hasta que el muñeco se levanta y vuelve a estar libre. Las acciones de ←A, A en el aire y
el agarre a distancia no tienen caja propia en estos volcados: el script tiene un 0x21/07 en otra rama (script_check lo
lista) que con estas entradas no se ejecuta.

Revisión (rev-framedata, T5.68): la columna «aturd.» del extracto es g_aturd (+0x2C8, el parámetro del script), no
frames de aturdimiento; los medidos están en `inact_golpe`/`inact_bloqueo` de tabla_ino.tsv (B 36/21, →B 125/39, ←B
109/25, ↓B 111/20, →A 77/20; con derribo incluyen la caída y el levantarse). El +14 de ↓A bloqueado no es un fallo de
damage_stuff ni de la máquina de acciones (mismo volcado con su asm interpretado): con el bit 4 de la guardia de
damage_stuff, fn_80019A5C da al muñeco la reacción 52 (0x34), sale despedido hacia arriba aun guardando y no está libre
hasta el 6.º frame de la acción de aterrizaje (29).

## Etiquetas, entradas nuevas y SCON4 bloqueado (T5.71 s2)
### Qué entrada da cada acción
La acción que sale de una entrada no está en una tabla única: hay cuatro caminos, y `tabla_entrada.py` los lee todos sin
ejecutar nada (la ISO del usuario; la salida no va al repo):
1. **Fija en el DOL** (fn_800185D4, code_800180e8.c): B o A con la dirección pulsada (+0x3BE & 0xF, ya en espejo: 1
   adelante, 2 atrás, 4 arriba, 8 abajo) dan los movimientos 0-3 y 16-19: 5B/6B/4B/2B = 160-163 y 5A/6A/4A/2A = 176-179.
2. **La tabla de entrada del script.** El script de cada personaje carga en +0x54C la dirección de una tabla propia
   (`0908023F off` + `04026600 0000054C`; los 41 scripts lo hacen, dos veces y con la misma tabla) de hasta 48 entradas
   de 0x14 B (ChrThrow de code_8005d4c8.c): la acción es `a + 0xA0` y `off` apunta a una cadena de pasos de 10 B que
   fn_8005FE04 recorre frame a frame: op 1-10 comparan una palabra de entrada (1 = mantenido, 2 = pulsado…) con
   mask/val, 0x64-0x71 son condiciones (0x64 chakra ≥ b, 0x6B el modo del bit 2 de +0x854, 0x6E con/sin acompañante, 0x6A/0x69
   por equipos, 0x71 durante un ataque…) y 0 es el fin. Los flags dicen cómo se dispara: 0x80 agarre en el suelo (0x1000
   solo con el rival de frente, 0x2000 solo de espaldas: el bit 0x400000 de +0x12C del rival, que fn_800413E4 pone cuando
   da la espalda), 0x100 agarre en el aire, 0x10000 ataque en el aire (0x20000: desde el suelo con 8, salto y botón).
   Botones con las máscaras por defecto del puerto (lbl_80208910): B 0x10, A 0x20, Y 0x200, L 0x800, R 0x1000, X 0x2000,
   Z 0x4000; la guardia es mantener atrás (fn_80042554 añade 0x400). La cadena de X con dirección pide la dirección
   mantenida y X pulsado **sin dirección nueva**: con la dirección y X en el mismo frame no sale (por eso los guiones
   ponen la dirección 6 frames antes).
3. **Continuaciones al conectar:** el código de una acción que escribe +0x800 = n (`06026600 00000800 3F000000 nnnn0000`)
   prepara el agarre y el juego pasa a la acción **400 + n** cuando conecta (el rival pasa a una acción ≥ 0x1000). Así
   salen las técnicas finales (Ino 289 → 403, Sasuke 289 → 407) y los golpes que agarran (Kakashi 2A 179 → 405, Chōji
   5A 176 → 404, Sasuke 8B 226 → 406, Jirōbō 8A 227 → 406); comprobado en los volcados: la acción anterior del mismo
   tramo es siempre esa.
4. **Acciones pedidas:** el código que escribe +0x23C = acción (`04026600 0000023C 3F000000 acc`) encadena otro
   movimiento solo (en SCON4, el 229 de Hinata lo pide su 8B, 226).

`fd_entradas.py` da la otra mitad: para cada ejecución medida, el tramo del guion que la precede y la acción anterior del
tramo. La dirección se toma de la columna `ent` del volcado (la entrada real del personaje) y no del stick del guion: tras
una técnica final los luchadores pueden quedar cruzados y SX+ pasa a ser «atrás» (Kakashi: con →X salía 291, su 4X).
`fd_etiquetas.py` junta las dos: la etiqueta sale de la estática y los volcados la confirman (`pruebas`); una acción
que solo se ve en los volcados llevaría «?» (en G4NJDA y SCON4 no hay ninguna).

**Etiquetas** (`etiquetas.json`): la notación del manual (5B, 2A, j.B, 8A…) y además 5Y (agarre de frente, 400), 5Y
espalda (401: solo con el rival de espaldas; en fd_golpe Ino e Hinata lo agarran así porque el muñeco ha quedado
girado, ang 28180 y +0x12C con 0x400000 en el frame 9070), j.Y (agarre en el aire, 402: Kakashi, Naruto y Kiba en
G4NJDA), 5X (289: en G4NJDA pide el chakra **lleno**, 0x3C00, en los 20), 2X/4X/6X/j.X con su umbral de chakra, «… modo»
(la misma entrada con el bit 2 de +0x854: el 4X de Sasuke, Kakashi y Naruto lo activa y la X siguiente sale como 290/291;
menu_select_strings ya tenía una segunda lista de técnicas para 1, 3, 8 y 0x22 con ese bit), «… final» (la
continuación al conectar de una X: la técnica final) y «… conecta» (la de un golpe normal). Dos ramas del mismo código con
la misma etiqueta llevan «(2)» (Kankurō: 289 → 403 o 404).

### Entradas nuevas detrás de X (fd_golpe, fd_aire, fd_bloqueo)
↓X, →X, j.Y, ←X y X otra vez, sin mover nada de lo anterior (la pausa tras X pasa de 240 a 600 frames y luego no
había nada). ←X va al final porque cambia de modo en Sasuke, Kakashi y Naruto. Cada pasada llega a ~15 200 frames
(`FRAMES` en fd_todos.sh). En G4NJDA, de las 304 filas que ya estaban en T5.69, 296 salen idénticas; las 8 que cambian
son X y técnicas finales que ahora tienen más ejecuciones (p. ej. el daño de la final de Sasuke, 60 → 32/60/70).
Acciones nuevas: 290 (2X) en 12 personajes, 291/292 (4X) en 5, 402 (j.Y) en 3, y las finales de 2X (Ino 404, Sakura
405) y en modo (Sasuke 403, Kakashi 417).

### SCON4 bloqueado y en las condiciones de G4NJDA (fd_sg4.py, fd_*_sg4.pad)
En el 1 contra 1 de SCON4 (技や連弾) START abre start_menu_debug, y su submenú GAME (debug_game_disp) solo cambia lo
que se dibuja: PLAYER/DISP (modelo y pivotes), MESS (textos de depuración), TOUCH (colisiones), GAUGE, EFFECT, MOJI,
SHADOW, LIGHT, FOG, HIRA y CPU (bits de MenuCursor+0x4: el de CPU solo decide si fn_80011A58 dibuja el HUD). Nada
pone al muñeco a guardar. Pero SCON4 convierte el entrenamiento de スリーマンセル (modo 7) en el de 1 contra 1 (modo
6) **sin** cambiarle la pausa (gancho «3MC Training Mode is 1v1 Training Mode» de training_mode_css_init): entrando
por ahí (el menú sin el SX- de la plantilla) la selección es la misma (mismo anillo sg4 de fd_pj.py) y START abre las
opciones normales, en inglés: «2P Action» (Record, Record:Counter, 2P Control, Approach and Throw…), «Counter Hit», «HP
Recovery», «Chakra Recovery», «Guard», «Show Gauges» y «Show Inputs».

SCON4 cambia además dos valores por defecto (training_mode_set_defaults): 2P Action = 2P Control (cpu 0x13) en vez de
立ち, y **Chakra Recovery = OFF** (+0x40): tras la primera X el chakra se queda a 0 y ninguna X posterior sale (en la
primera tanda de este tramo, con las pasadas golpe y aire de G4NJDA, las cinco X nuevas no dieron nada en SCON4;
build/t571/framedata/sg4_v1/). `fd_sg4.py PLANTILLA` saca de cada plantilla de G4NJDA su versión SCON4: entra por
スリーマンセル y a @2300 pone 2P Action = Record (la grabación vacía: el muñeco de pie, cpu 0x11, como el 立ち de
G4NJDA), Chakra Recovery = ON y, en la de bloqueo, Guard = ON; los ataques empiezan a @2500 (con 19 pasos en el anillo
los luchadores no están libres hasta el ~2200). Son fd_golpe_sg4.pad, fd_aire_sg4.pad y fd_bloqueo_sg4.pad, y fd_todos.sh
las usa por defecto con ISO=SG4JDA. Con Guard ON y 2P Control sin mando 2 la tabla de Ino sale igual que con Record, pero
con cpu 0x13 la lógica de la CPU del entrenamiento cura distinto (code_800bba48.c), así que se deja como en G4NJDA.

Resultado (build/t571/framedata/sg4/, 24 min con la máquina compartida): los 38 llegan a combate con el personaje
pedido y el muñeco en el hueco 1 (cpu 0x11 en las tres pasadas), 360 ejecuciones bloqueadas, y con el chakra recuperado
salen las X nuevas (2X en 25 personajes, 4X en 7, «6X modo» de Kakashi, las finales de 2X de Gai, Orochimaru y Tayuya…).
Frente a T5.70 (golpe y aire con la pausa de depuración y 2P Control) solo cambian columnas que dependen de la distancia
o del frame en que empieza el combate (1-2 frames de ventaja en golpe en proyectiles: 5A de Sasuke e Hinata, 6A de Jiraiya
y de sa2, 8A de Shino; el j.A de na9 ya no conecta) y las filas de X, que ahora tienen más ejecuciones; las columnas de
bloqueo pasan de «—» a valor. SCON4 cambia mucho la tabla de entrada: 2X es la 300 en Ino y Sakura (la entrada del jutsu
por equipos, con la condición de equipo a 0), 5Z/4Z piden 1,25 × el chakra lleno de G4NJDA, Karasu pierde el agarre de
suelo, y en varios personajes la entrada de chr_tbl de la X apunta a código nuevo al final del script que vuelve al de
G4NJDA (Kakashi: 289 en +0x2DA7C, el +0x800 = 3 sigue en +0x225CC, tras la entrada de 288): por eso, cuando la acción
anterior del volcado no es la que tiene el +0x800 en su tramo, manda el volcado (`pruebas` lo dice).

### Los personajes 15 y 17: Karasu y Akamaru
Son los acompañantes de Kankurō (14) y de Kiba (16): **15 «kar» = Karasu, la marioneta de Kankurō; 17 «dog» = Akamaru,
el perro de Kiba.** Pruebas:
- **Nombres:** en la tabla de 42 de lbl_80208800 van justo detrás de su dueño (kan, kar, kib, dog), igual en G4NJDA y
  SG4JDA.
- **DOL:** karasu_logic (code_8004cfac.c; el nombre viene del mapa de GNT4) solo actúa con pj 0xF y el bit 0x01000000
  de +0x0 (acompañante) y lo devuelve a su dueño con la acción 0xAF (175) si se aleja más de 35; sound_effect_randomize
  y sound_chr_hit_noise (code_80015200.c) no dan voz al 0xF (una marioneta no grita al recibir); fn_8001928C quita las esquivas al 0xF y da al 0x11 las de
  pie (0x1E/0x1F) en vez de las de agachado; fn_8001B09C (chr_look.c) bloquea los comandos de Kankurō (0xE) y Kiba
  (0x10) cuando su acompañante (fn_8004F570) no está libre.
- **Scripts:** el 2X y el j.X de Kankurō piden «con acompañante» (0x6E 0,1) y la X de kar y de dog «no siendo
  acompañante» (0x6E 1,0): en G4NJDA, donde solo salen como acompañantes, nunca la hacen. El script de dog es de los
  más pequeños (0x1C8F0 B frente a 0x261B0 el de Kankurō o 0x297E0 el de Kiba; 7 連弾) y su modelo (dog0000.dat, 80 KB) un tercio del de un personaje humano
  (~230 KB).
- **Combate** (volcados de G4NJDA): con Kankurō, el hueco 11 es pj 15 (cpu 0x30, +0x0 0x01000000) y hace la misma acción
  que su dueño en 5A, 6A, 2A, 8A, j.A y 5Y (176, 177, 179, 227, 225, 400; 182 con su 4A) y golpea él (16 y 5 de daño):
  los golpes de A de Kankurō los da la marioneta; parado, 175 (la de karasu_logic). Con Kiba, el hueco 11 es pj 17 y
  repite 5A, 2A y la técnica final (176, 179, 403), hace 320 con su 2X y golpea (12 y 15), siempre a menos de 15 de él.
- **SCON4** los deja elegir solos (anillo de 39) y su Random Select los excluye junto con el 20 («obo», sin
  identificar en este tramo). Solos, Karasu no tiene agarre de suelo en SCON4 (su tabla solo trae j.Y,
  402) y casi ningún golpe de Akamaru alcanza al muñeco de pie.

### Comprobaciones (T5.71 s2)
- **Personaje y muñeco:** en las 174 pasadas (60 de G4NJDA, 114 de SCON4) la línea PAD-ESCENA de la escena 6 lleva
  `chr=PJ,8` y el volcado, el muñeco en el hueco 1 (`verifica.py` en build/t571/framedata/scripts/).
- **Lo que ya estaba no cambia:** en G4NJDA, 296 de las 304 filas de T5.69 salen idénticas; las 8 restantes son X y
  técnicas finales con más ejecuciones (nuevas columnas «a/b»), ninguna cambia un valor por otro (`compara.py`).
- **Etiquetas:** 332 filas en G4NJDA y 637 en SCON4, ninguna «sin etiquetar» ni con «?». Las 27 continuaciones de
  G4NJDA tienen la acción anterior del volcado igual a la del +0x800; en SCON4, 37 de 50 (las otras 13, código movido por
  el mod, van por el volcado). El 5Y espalda (401) se comprobó en el volcado: en fd_golpe de Ino el muñeco tiene el bit
  0x400000 de +0x12C (de espaldas) en el frame del agarre y en fd_bloqueo no (400).
- **Solo lectura:** no se ha tocado el port; las pasadas usan el binario de HEAD (build/port-linux-gcc/scon4-core).
- **Dónde está todo:** tablas, `.detalle.tsv`, guiones y `manual_g4.json` / `manual_sg4.json` en build/t571/framedata/g4/ y
  sg4/; los volcados `.fd.tsv` y `.frames` se movieron a build/t571/framedata/volcados/ (en LIMPIEZA; se regeneran con
  fd_todos.sh). Sin el volcado, fd_entradas.py vuelve a la dirección del guion y fd_manual.py toma el nombre corto de
  etiquetas.json: los dos JSON del manual salen idénticos sin ellos.


<!-- RKO (22/10/26 09:06) — T5.72: la 7.ª columna de SALIDA.frames -->
**SALIDA.frames (T5.72):** desde T5.72 el registro de `SCON4_PAD_LOG` lleva una 7.ª columna con el hash del montón (fin de .bss a
fin de MEM1), calculado cada `SCON4_PAD_HEAP` frames (60 por defecto; `-` en los demás; `1` = cada frame, `0` = nunca). Detalle en
`tools/pad/README.md` («Desde T5.72»). No cambia el volcado de frame data.

## Proyectiles (T7.23): `SCON4_FRAMEDATA_EXTRA` y `fd_proy.py`
El TSV de `SCON4_FRAMEDATA` **no cambia** (sus golpes de proyectil siguen saliendo con «*»). Los proyectiles van en otro fichero,
`SCON4_FRAMEDATA_EXTRA=salida.x.tsv` (port/src/os/framedata.c, lectura en `visor_leer_extra` de port/src/os/visor_data.c; se puede
pedir solo o junto al de siempre): una fila por frame lógico de combate y por proyectil vivo, con el mismo número de frame.

| columna | origen (objeto del proyectil, 0x204 B; port/include/os/visor_data.h) | significado |
|---|---|---|
| fila | — | `proy` (otras clases de fila, si las hay, con su propio valor) |
| frame | GameState+0x34 − 1 | como en el TSV de siempre |
| lista | i de get_projectiles(i) (lbl_80243578) | 0-3 la del equipo del dueño, 4 la común |
| obj, serie | dirección, +0xD0 | el proyectil (los bloques se reutilizan: obj + serie lo identifica) |
| dueno_hueco, dueno | +0x60 | ChrP del dueño y su hueco en GameCfg.chr[] (-1 si no está) |
| tipo, estado | +0xC4 (s16), +0xB8 | tipo (spawn_projectile) y estado de su máquina (0 colocar, 0xA en vuelo, 0xEF espera, 0xF0/0xF1 fin) |
| f0, f10, f9c | +0x0, +0x10, +0x9C | flags del golpe (0x40/0x80/0x100 guardias que atraviesa, 0x1000), de estado (0x20 golpea a personajes, 0x8000 ya no, 0x8 tocó el escenario…) y del proyectil (0x20000 golpe a ras de suelo) |
| interruptor | +0x18 | -1 = golpe apagado (fn_80109278) |
| dano, aturd, num | +0x20, +0x28, +0x2C | daño y aturdimiento (sin el ×tipo/128 de apply_projectile_flags) y número de golpe: el que anota el rival en `golpe_recib` |
| golpea | — | puede golpear a un personaje este frame: +0x10 con 0x20 y sin 0x8000, +0x18 ≠ -1 y +0x28 ≠ 0 (lo que fn_8005F910 mira del propio proyectil) |
| touch | — | lo pinta en rojo la TOUCH del juego (fn_8010D7BC: +0x28 ≠ 0 y +0x18 ≠ -1) |
| x, y, z | +0x100 | posición |
| cajas | nodo +0x58 | `i[c]:flags:radio:p0[:p1]` (p1 en las cápsulas; `c` = la caja 1, la de choque entre proyectiles, fn_8005D39C; la 0 y desde la 2 golpean a los personajes, fn_8005F1E0). Geometría de fn_8006AC80 / fn_80069D00 / fn_800676DC; radio ya escalado con el bit 0x10000 |

`fd_proy.py SALIDA.x.tsv SALIDA.fd.tsv [--resumen]`: por proyectil, la acción del dueño y su `fa` al salir, el **arranque** (`fa`
del dueño en el primer frame con golpea = 1, el criterio de framedata.py), los **activos** (frames con golpea = 1), la vida, el
`fa` del dueño en el **golpe** (cuando el rival anota su `num`) y si fue bloqueo, y el **alcance** (distancia x/z máxima, mientras
golpea, desde donde estaba el dueño al lanzarlo); `--resumen`, la mediana por dueño, acción y tipo. Ejemplo (Ino, fd_golpe.pad):
`EXTRA="SCON4_FRAMEDATA_EXTRA=SALIDA.x.tsv" tools/framedata/run_fd.sh tools/pad/fd_golpe.pad SALIDA 15500` y
`fd_proy.py SALIDA.x.tsv SALIDA.fd.tsv --resumen` (176: arranque 18 = el `primer_golpe` de framedata.py).

## Agarres (T7.23): filas `agar` de `SCON4_FRAMEDATA_EXTRA`
Los agarres de Y no tienen caja: `is_throw_connected` (code_80063284.c, desde `throw_logic`) mide la distancia XZ del hueso 6 del
que agarra a los huesos 6 y 3 del rival (≤ el rango de la entrada de la tabla +0x54C, k = 0,1 × f: 11,2 el 5Y de los 20 de G4NJDA,
15 el j.Y) y que el rival esté en los ±20° de delante; detalle en port/include/os/visor_data.h (VisorAgarre). Cada frame lógico de
combate y por luchador, una fila `agar` (sus columnas van en la 2.ª línea de la cabecera, `# agar…`). La **predicción** es la de la
lógica del frame siguiente: «si pidiera ahora su agarre, ¿conectaría?» (para una Y nueva en la fila F del TSV de siempre, la fila
`agar` del frame F − 1).

| columna | significado |
|---|---|
| frame, hueco, rival | frame lógico, hueco del luchador y del rival medido (su objetivo +0x40, o el más cercano de otro equipo; -1 ninguno) |
| dist, ang | `get_distance_between_players` (huesos 6 → 6/3, XZ) y `fn_8004189C` (s16, 0x10000 por vuelta; ±0xE38 = ±20°) |
| rango_suelo, rango_aire | el mayor rango de las entradas de agarre de suelo (0x80) y de aire (0x100) de la tabla +0x54C en este estado |
| accion, flags, rango | la entrada que saldría ahora (la de `fn_8005FE04`; -1 ninguna): acción (400 5Y, 401 de espaldas, 402 j.Y…), flags y rango |
| conecta, motivo | 1 conecta, -1 falla, 0 no lo intenta; motivo 0 conecta, 1 sin rival, 2 sin entrada, 3 no puede (él), 4 lejos, 5 ángulo, 6 rival no agarrable, 7 tipo (de pie / agachado / en el aire) |
| en_rango, agarrable | solo la geometría (dist ≤ rango y ángulo); este luchador se puede agarrar ahora (lado del rival) |
| pedido, f7fc, pedido_accion, pedido_rango | el agarre que el juego tiene pedido (+0x7FC ≠ 0 y +0x800 ≥ 0), +0x7FC, +0x800 + 0xA0 y +0x804 |
| agarrando, agarrado | 0x40000000 / 0x00100000 de +0x128 |
| centro, rival6_xz, rival3_xz, orient | hueso 6 (x,y,z), huesos 6 y 3 del rival (x,z) y +0x1B0 |

`fd_agarre.py SALIDA.fd.tsv SALIDA.x.tsv [HUECO]` (T7.23): cada Y nueva frente a la fila `agar` anterior; con los dos pulsando en el mismo frame y
la misma predicción, `throw_logic` los anula: «choque»). En T7.23: los 20 de G4NJDA y los 38 de SCON4 a 12 distancias (1448 Y; frontera: conecta a 11,175 y falla a 11,211 con rango 11,2) y un 2人で対戦 con dos mandos (agachado, guardia, salto, golpes del rival, los dos a la vez, j.Y, esquivas), sin fallos.
