<!-- RKO (03/12/26 08:22) — T9.12: el trampolín de las llamadas al sistema POR HILO (TPIDRURO), la API de hilos y la prueba en la Vita real -->
# F9 · El trampolín de las llamadas al sistema por hilo (T9.12)

Hecho el 03/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t912/`) y en la Vita del usuario (≈ 10 min, vita-agent-use).
ADR 008, fila T9.12 (fila 98 de los riesgos: «trampolín global de un solo hilo»). Requisito de T9.12b (dibujo en el 4.º núcleo), T9.13 (render) y
T9.14 (sonido). **El PC no cambia** (en Linux todo es llamada directa o pthread; lockstep IGUAL).

## 1. Lo de antes (T7.12b, `docs/f7/vita.md` §4)
Toda importada pasa por `__wrap_X` → `scon4_trampolin`, que leía UNA estructura global `scon4_pila_hilo {lo, hi, tope, cambios}`: si el SP estaba
fuera de la pila del hilo del juego, cambiaba a una zona de esa pila (la Vita mata la app si el SP de una llamada al sistema está fuera de la pila
registrada del hilo). Por ser global: `principal_espera` + 100 ms al arrancar, y `banco_video.c`/`banco_gx.c` lo APAGABAN mientras corrían sus hilos.

## 2. Lo de ahora (A)
- **TPIDRURO** (`mrc p15, 0, rX, c13, c0, 3`, solo lectura en usuario) apunta al TLS del hilo; los huecos de `sceKernelGetTLSAddr(k)` están en
  TPIDRURO − 0x800 + 4·k (fuente de Vita3K, **confirmado en la Vita real**: `sceKernelGetTLSAddr(0xFC)` = TPIDRURO − 0x410). Ocupados: 0-9 (kernel),
  0x40 (SceNet), 0x41 (fibras), 0x88 (errno de SceLibc), **0x89 (newlib; pthread y emutls cuelgan de él)**; ninguna .a de VitaSDK lee TPIDRURO a mano
  (R: 678 .a escaneadas) y vitaGL no usa TLS.
- **Hueco 0xFC** = puntero al registro del hilo `{lo, hi, tope, cambios}` en una tabla de .bss (`scon4_hilos_reg`, 16 × 56 B). El trampolín solo
  acepta punteros DENTRO de la tabla (0 o un valor ajeno = directo). Al registrar se comprueba la dirección del hueco con `sceKernelGetTLSAddr`
  (si no cuadra: −5 y el .log trae las dos direcciones). Registro reutilizable; solo se toma o libera el del propio hilo (uid; parche 01 de R).
- **Camino directo:** push {r4, r5}; mrc; ldr; movw/movt; sub; cmp; bhs; ldr/cmp/blo ×2; pop; bx ip (antes guardaba 9 registros). Sin registrar: 10
  instrucciones. Con cambio: copia 16 palabras de argumentos de pila, SP a 8, r0-r3 y d0-d7 intactos, vuelta con bx lr (R: AAPCS e interfuncionamiento bien).
- **API (`port/src/vita/plataforma.h`):** `plat_hilo_registrar(nombre, margen)`, `plat_hilo_registrar_zona` (pruebas), `plat_hilo_quitar`,
  `plat_hilo_registrado`, `plat_hilo_limites`, **`plat_hilo_crear(nombre, fn, arg, pila, núcleos, prioridad)`** (registra el hilo nuevo antes de fn —zona
  = pila/4 en [16, 64] KiB en el fondo de su pila— y lo quita al volver; bit 3 de núcleos = el 4.º con CapUnlocker), `plat_hilo_esperar`, contadores
  por hilo y totales, `plat_hilo_txt`, `plat_trampolin_apagar` (red de `plat_salir`/`plat_relanzar`), `plat_llamar_en_pila`. Las `plat_pila_hilo_*` siguen.
- **Parches quitados:** `principal_espera` (el principal nunca se registra: va directo), el apagado en `banco_video`/`banco_gx` (sus hilos con
  `plat_hilo_crear`); el hilo del juego se quita al acabar. Mejora de paso: los hilos ajenos (vitaGL, sistema) ya no pueden saltar a la zona del juego.

## 3. La prueba (B, sin leer el código de A) y la revisión (R)
- **Comprobador estático** `tools/vita/envoltorios_chk.py` (objdump de VitaSDK): 75 importadas = 72 envueltas + 3 `sceClibMem*`; 72/72 `__wrap_X`
  exactos; 0 ramas directas a stubs (también por los veneers `__X_from_thumb` del enlazador, que no llevan reubicación: decodificados de los bytes);
  0 símbolos ABS nuevos (cazó un `.equ` de A: `#define`). Limpio en vita, vita-o2 y vita-o3a; 9/9 mutantes del comprobador vistos. En el cierre.
- **Autoprueba de hilos** (pase «H», `port/src/vita/banco_hilos.c`): 3-4 hilos a la vez en núcleos distintos cambian a una pila ajena con su propio
  asm (dentro de la pila real fuera de un registro estrecho, o del MONTÓN) y lanzan ráfagas de 15 importadas contadas a mano (E/S con pwrite/pread,
  una variádica de 12 enteros, una callback, el reloj); comprueba resultados, contadores por hilo y total, y que la zona usada es la de SU hilo (pintura
  de su pila y SP de la callback); más el hilo del juego con una corrutina, hilos sin registrar y 64 vueltas de crear/destruir. Parche 02 de R: la mitad
  de los hilos usa la zona por defecto de `plat_hilo_crear` (la de T9.12b-T9.14).
- **R:** apto; dos parches (01 registro de otro hilo, 02 zona por defecto). Bajos y anotados: una callback que llamara a una importada desde una zona
  fuera de [lo, hi) pisaría la llamada en curso (documentado en plataforma.h); en banco_video/gx un error de `plat_hilo_esperar` no borra el hilo.

## 4. En la Vita real (03/12/26, banco o3t SCON40001, cadena de 7 pases ≈ 4 min; sin volcados)
| pase | resultado |
|---|---|
| H sin montón (núcleos 0-2) | **TODO OK**: 3 hilos × 600 cambios de pila, 64 × 2 hilos creados y destruidos, hueco 0xFC donde dice Vita3K, 0 sin registrar por fallo |
| H con montón y 4.º núcleo | **TODO OK**: 4 hilos (núcleos 0-3 vistos, CapUnlocker da el 4.º) + el del juego, 5,2 s solapados, 2 280 llamadas, 6 780 cambios |
| MHZ: O2/O4/O7 | 0 distintos (como T9.7) |
| MHZ: coste por llamada (444 MHz, µs × MHz) | base 13,2 ciclos · **nuevo directo 30,6** · viejo directo 29,4 · nuevo sin registrar 26,8 · nuevo con cambio 71,9 · viejo con cambio 56,3 |
| L 1500 (sin sonido) | **columnas 1-6 iguales** en 1496/1496 filas frente a ref/sg4_vscom.frames; 0 cambios de pila en «scon4-juego» |
| LS 1500 (con sonido) | **columnas 1-6 iguales** en 1496/1496 |
| G 600 × 2 con «scon4-gx» (núcleo 1) y la carga (núcleo 0), sin apagar el trampolín | bien, sin volcado |
| V (vídeo con hilo) | **no corrió**: `G4NJDA.iso` ya no está en ux0:data/scon4 (solo SG4JDA.iso); el pase G cubre los hilos con trampolín |

El directo nuevo cuesta +1,2 ciclos sobre el viejo (≈ 3 ns por llamada importada: despreciable); el cambio de pila, +15 ciclos
(no se usa en partida: 0 cambios). **Mutante m0** de B (su propio trampolín por hilo, SCON40090): la misma cadena, TODO OK, L y LS iguales.

## 5. Pendientes
- T9.12b-T9.14: crear los hilos con `plat_hilo_crear`; corrutinas de esos hilos DENTRO de su pila real (la comprobación asíncrona del kernel no la
  cubre el trampolín); tabla de 16 registros (subir `PLAT_HILOS_MAX` si hace falta).
- Pase V en la Vita sin la ISO de G4NJDA (subirla si se quiere repetir); burbuja SCON40090 (m0): borrada a mano por el usuario el 03/12/26 (`content preview`
  de vita-agent-use falla con 0xFFFEFFF2); `ux0:data/scon4/vpk/t912-*.vpk` (7,7 MB) y el env/escenarios de T9.12 quedan en la Vita (los de T9.7, copiados
  en `build/t912/orq/vita/antes/`).
- El comprobador en `check.sh` siempre con `--base` (R).
