<!-- RKO (12/12/26 08:48) — F11 (rollback): notas para cuando empiece la fase; la primera, del usuario -->
# F11 · Rollback: notas para cuando empiece

Cosas que hay que tener en cuenta al diseñar el rollback (F11, ADR 005). Se van añadiendo; ninguna es trabajo hecho.

## 1. El azar: invocaciones y técnicas aleatorias (apunte del usuario, 12/12/26)
En muchos juegos de lucha con técnicas o invocaciones aleatorias (Zappa, Platinum, Taokaka, Judah…), el azar cambia mucho cómo se comporta
la predicción entre estados. En SCON4 puede pasar con **las invocaciones de Tayuya**. Hay que tenerlo en cuenta desde el principio.

**Qué sabemos ya del azar del juego** (12/12/26):
- Es un generador congruencial propio: `get_random` en `src/game/m_sys.c` (`x = x * 0x41C64E6D + 0x3039`, devuelve los bits 16-30). Su estado es
  `lbl_80277030`, en la **RAM de consola**. `seed_random` siembra también el `srand` de la biblioteca C del DOL, que tampoco sale de la RAM de
  consola.
- La semilla sale de `OSGetTick()`, que en el port es el reloj virtual (empieza en 0): la misma en los dos PC (`docs/f10/red-estado.md`).
- Por eso **no causa desincronías**: una instantánea de la RAM de consola guarda el estado del generador, y volver a simular con las mismas
  entradas da los mismos números.

**Lo que sí afecta al rollback, y hay que medir:**
- El generador es **uno solo para todo el juego** (efectos, IA, invocaciones…). Si una entrada mal predicha cambia cuántas veces se llama, todos
  los números que salen después cambian. Al corregir la predicción, una invocación aleatoria puede salir **distinta** de la que ya se veía en
  pantalla: es un salto visible, más llamativo que una corrección de posición.
- Hay que medir cuántas veces pasa y cuánto se ve, en combates con Tayuya y con entradas reales por la red:
  - con qué retardo y con cuántos frames de rollback;
  - si conviene un retardo mínimo mayor, o reglas de predicción que fallen menos justo en esas técnicas.
- Las invocaciones de Tayuya tienen además **un fallo de guion conocido** (T9.18b, `docs/manual/scripting-vm.html`, «Un grupo fuera de la tabla»):
  en el modo 3 contra CPU, un hilo suyo lee fuera de la tabla de grupos. El port lo corta igual en todos los PC (`seq_op_fuera`), así que es
  determinista, pero hay que **incluirlo en las pruebas del rollback**.
