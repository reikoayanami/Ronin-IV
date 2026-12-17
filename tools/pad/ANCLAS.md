<!-- RKO (05/11/26 21:42) — T7.15: CONTRATO del orquestador. No cambiarlo sin avisar en build/t715/AVISOS.md. -->
<!-- RKO (05/11/26 22:23) — T7.15: v2, COND `mem=` (propuesta de B: anclar al momento en que los luchadores quedan libres); binario ANC2 -->
# Mando anclado y semilla forzada (T7.15)

Para comparar el port con Dolphin hacen falta tres cosas (docs/f7/verificacion.md §2.2-§2.3):
1. **la misma semilla** en los dos lados (el juego siembra con `seed_random(OSGetTick())`, src/game/m_main.c:21);
2. **anclas**: los momentos se cuentan desde un cambio de escena o de menú, no desde el arranque (las cargas de Dolphin
   consumen frames lógicos y las del port no; Dolphin además pasa por los vídeos, escena 1, que el port no tiene);
3. **el mismo mando en Dolphin sin ventana**: el `@pad_replay` del T-DOL, revivido y comprimido.

Este fichero fija el formato que comparten `padgen.py` (Python), el port (C) y el T-DOL (`hookpatch.py`, PowerPC).

## 1. Semilla

- **Port:** `SCON4_SEED=0xHEX` sustituye el valor que recibe `seed_random` (y cualquier otra siembra que el juego haga desde
  el reloj, si la hay: comprobarlo y documentarlo). Sin la variable, el port no cambia en NADA (los 75 escenarios iguales
  a T5.80, byte a byte en las columnas 6 y 7 de SCON4_PAD_LOG).
- **T-DOL:** gancho `seed_random@seed=0xHEX` en hookpatch (fija r3 a la entrada) y, sin valor, `seed_random@seed` (solo
  registra).
- **Las dos** escriben, cada vez que se siembra, la línea `SEED 0xXXXXXXXX` con el valor usado (port: stderr; T-DOL:
  OSReport al log de Dolphin).

## 2. Guion anclado (`padgen.py`)

Se añaden al formato de `.pad` (cabecera de padgen.py) dos órdenes; un guion sin ellas genera la tabla de siempre, byte a
byte (compatibilidad con los 81 guiones de tools/pad/):

```
ancla COND… [tope=T]      # espera a que se cumplan todas las COND
ancla? COND… [tope=T]     # ancla opcional: si no llega (tope o se cumple ya la siguiente), se salta con sus acciones
```

- **COND:** `escena=N` (s32 en 0x80223470), `modo=N` (GameCfg+0x14, 0x802261EC), `menu=I,V` (s16 `I` del estado de menú,
  0x80243160 + 2·I, igual a V) y (v2) `mem=0xADDR,V` (la palabra u32 en ADDR, alineada a 4 y dentro de MEM1, igual a V; una
  por ancla). Ejemplo: `mem=0x80243A20,1`, la carga de los personajes acabada (B en T7.15 la midió como «libres» en el entrenamiento;
  <!-- RKO (06/11/26 10:41) — T7.16 --> en 1v1 Fight de SG4JDA se pone a 1 antes del vuelo de cámara, C en T7.16; solo en el primer combate). Son las variables de la línea `PAD-ESCENA`. Se evalúan una vez por frame lógico, en el
  punto donde se inyecta el mando (entrada de `HSD_PadRenewMasterStatus`; frame = 0x80223460).
- **Cuándo se dispara:** en el primer frame F en que se cumplen todas, contando desde el final de la última acción anterior
  (no puede dispararse en mitad de una acción del ancla previa). `tope=T`: si no llega en T frames, la reproducción se
  detiene (`ANCLA-FALLO k`) — o, si es `ancla?`, se salta.
- **Tiempos:** tras un ancla, `+N` cuenta desde F (la primera acción `+N` va en F+N). `@F` absoluto solo antes de la
  primera ancla (cuenta desde el arranque, como hoy).
- **Registro (los dos lados, mismo texto):** `ANCLA k f=F escena=E modo=M` al dispararse; `ANCLA-SALTADA k` y
  `ANCLA-FALLO k` cuando toque. k = índice desde 0 en el orden del guion.

## 3. Tabla anclada compilada

`padgen.py GUION.pad --anclada` (texto, para el port: `SCON4_PAD_REPLAY` la reconoce por la cabecera) y
`--anclada-bin F.bin` (binario big-endian, para el T-DOL):

**Texto** (una línea por registro, hexadecimal salvo los índices):
```
# anclada v1
P puertos w2_p0 w2_p1 w2_p2 w2_p3 w12        # palabras constantes: analógicos+err por puerto y la de canales
A k opcional tope escena modo menu_i menu_v mem_addr mem_val   # -1 = no se mira; menu_i -1 = sin menú; mem_addr 0 = sin mem
S k desde hasta mask w0 w1 [w0 w1]…          # frames [F+desde, F+hasta] del ancla k: entrada constante de los puertos de mask
```
Lo que no cubre ningún `S` es reposo (w0 = w1 = 0 en cada puerto, con las palabras de `P`). Antes de la primera `A` hay
un ancla implícita `k = -1` en el frame 0 (para las acciones `@F`).

**Binario** (BE; lo que va a la memoria de Dolphin):
```
cabecera 32 B: 'ANC2' | n_anclas u16 | n_seg u16 | puertos u8 | 0 0 0 | w2[4] u32 | w12 u32
ancla    20 B: escena s16 | modo s16 | menu_i s8 | flags u8 (bit 0 = opcional) | menu_v s16 | tope u32 (0 = sin tope)
              | mem_addr u32 (0 = sin condición) | mem_val u32
(v1, 'ANC1' con anclas de 12 B, queda retirado: padgen escribe siempre ANC2 y el T-DOL solo lee ANC2.)
segmento 8 B + 8 B por puerto de mask: desde u32 | largo u16 | ancla u8 (0xFF = la implícita) | mask u8 | (w0 u32, w1 u32)…
```
Segmentos ordenados por (ancla, desde). Un segmento de un solo puerto ocupa 16 B.

## 4. Dónde va la tabla en Dolphin

Lo decide quien implemente `@pad_replay` (B en T7.15), con medida: el hueco del T-DOL (0x80001900-0x80003000, compartido
con el código de los ganchos) o el MiB de 0x81700000 escrito con un parche [OnFrame] (lo que dejó preparado T4.6 s2).
Hay que dejar escrito el tamaño máximo de tabla que cabe y probar que el juego no usa esa memoria.
