<!-- RKO (03/12/26 18:35) — T9.12b-2: prueba de la 2.ª instancia del juego (D7) y la reverb/eco de MusyX en su propio hilo (D4) -->
# F9 · La 2.ª instancia del juego (D7) y la reverb en otro hilo (D4) — T9.12b-2

Hecho el 03/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t912b2/`). Sin Vita. Decisiones del usuario de T9.12b-1
(`docs/f9/dibujo-estudio.md` §8): **D7** prueba de concepto de 1-2 h y **llevar la cifra al usuario**, que decide si sigue el plan B; **D4** la
reverb/eco de MusyX diferida a otro hilo (diferir, no quitar). Detalle en `build/t912b2/orq/{d7.md, informe_a.md, informe_b.md, informe_r.md}`.

**En el árbol:** solo D4, apagado por defecto (`SCON4_MUSYX_AUX` sin poner = como antes). D7 es una prueba fuera del árbol (`build/t912b2/a/d7/`).
Cierre (CIERRE_SONIDO=1): 75 ×4 (sin sonido, `--sonido`, `--sonido` con `SCON4_MUSYX_AUX=hilo` y O1 diferido) IGUAL; vídeos, check.sh, ctest,
3 builds de la Vita, envoltorios LIMPIO y redes (texturas, triángulos, flujo, gxtev, sombreadores, gxgl, gxcopia) IGUALES a T9.12b-1.

## 1. D7: la 2.ª instancia (A; R lo comprueba)
- **Receta** (linux-gcc-base): `ld -r --whole-archive libscon4_{game,gen,os,guest,gx}.a` → `objcopy --redefine-syms` de los 21 463 símbolos definidos
  con prefijo `i2_` (mejor que `--prefix-symbols`, que renombra también la libc). Quedan 85 indefinidos, todos de la libc; 0 de `dolsyms.ld`. Salen
  solos `i2___gmem_ram`, el 2.º dolsyms, la 2.ª tabla de GFN y la 2.ª ventana de pilas (D5).
- **Conductor** (`d7.c`), por dibujo: copia MEM1, las pilas legibles y 215 estáticos del host (traduciendo punteros); corre `i2_fn_80011884` en su
  pila; compara FIFO y MEM1 byte a byte.
- **Resultado:** FIFO y MEM1 iguales en cada dibujo y lockstep IGUAL en 6 escenarios (49 992 dibujos en modo_historia), también con la RAM de la 1
  en PROT_NONE mientras dibuja la 2 (con control positivo SIGSEGV) y con la 2 en un pthread. Control negativo DISTINTO desde el dibujo 2. **C1 resuelto.**
- **Cifras:** binario ×1,94 (8,2 → 16,0 MB sin símbolos en x86-64); Vita estimado .self/.vpk ≈ 7,5 MB. **Memoria en la Vita tal cual ≈ +56 MiB**
  (el .bss se compromete al cargar: RAM 32 + ARAM 16 + código ≈ 5,9); **+31-38 MiB** excluyendo la ARAM y recortando la RAM a 24 MiB. Cabe en los
  365 MiB (hoy 145-180). Huella del código del dibujo: ≈ 148-221 KiB calientes; el riesgo es la L2 de 1 MiB, sin medir.
- **Falta para producción (R):** P1 las pilas hacen falta en cada frame (sin ellas la 1 llega a salir DISTINTA; la prueba copia hasta 8 MiB ≈ 34 ms en
  la Vita: acotar el tramo); P2 estado del host por lista y delta; P3 los `--wrap` no llegan a `i2_` (chequeo en CMake); P4 el montón y la TLS de coro
  compartidos (carrera con V1; aserto de «no cede»). **D7 a producción ≈ 20-30 h**, aparte de V1 (D2, D3, guardas, unión), que sigue sin estimar.
- **Recomendación de A y R:** seguir con una **puerta en 12b-3** antes de invertir en V1: medir en la Vita el coste de D2 (instrumentación de stores) y
  el dibujo de la 2.ª instancia en otro núcleo. Si D2 > 1,5 ms o el dibujo se encarece > 15 %, aparcar el plan B y todo a T9.13. T9.13 (abaratar
  el dibujo) no depende de D7 y se puede adelantar: el plan B solo no llega al criterio (12 / 14,5).

## 2. D4: la reverb/eco en el hilo «scon4-aux» (B; R lo comprueba)
- `SCON4_MUSYX_AUX=hilo|hilo_estres` (se lee una vez). El tic apunta el plan de `salHandleAuxProcessing` (`salAuxPlan`) y el hilo lo ejecuta
  (`salAuxEjecutar`), en paralelo con el resto del tic. Fuentes nuevas: `port/src/musyx/aux_hilo.c`, `port/include/musyx/mx_aux_hilo.h` (diseño en la cabecera).
- **Juntas** (esperar a que el hilo acabe) antes de cada lectura de lo que escribe el callback: en `salCtrlDsp` antes de `dsp_cola_foto` (la foto del
  mezclador del host COPIA la «user» de la reverb/eco: el lockstep no lo ve), en `padr_hook`, en los ajustes de los auxiliares, en OSResetSystem y atexit.
- Sincronía con contadores atómicos seq_cst + semáforos (sem_t / SceKernelSema: el banco de la Vita no enlaza la pthread de newlib); el hilo copia el
  entorno FP del juego (MXCSR/FPSCR, DN=0 en la Vita). Sin hilo, el mismo plan corre en el tic. En la Vita, opciones `aux=`/`auxn=` del pase con zonas.
- **Pruebas:** 75 `--sonido` IGUAL con hilo, con hilo_estres y apagada; PAD_LOG, WAV y volcado de la DSP (`SCON4_DSP_VOLCAR`) iguales en 6 escenarios
  (hasta 16 576 frames). Controles negativos: sin la junta del tic, volcado de la DSP DISTINTO (con PAD_LOG y WAV iguales); sin las demás, PAD_LOG DISTINTO.
  TSan 0 avisos, **pero su control positivo falló** (R): no prueba nada; la prueba oficial son los mutantes + el volcado de la DSP.
- **Ganancia:** en el PC el 71 % de las juntas del tic esperan (≈ 3,3 tics por frame, seguidos). En la Vita, R estima **≈ 1-1,4 ms** (tope ≈ 1,5), no 2.
  Lo que queda (≈ 0,5 ms) solo sale de mover la copia de la «user» al hilo aux (riesgo medio; después de 12b-3). El parche r/01 (junta del mando solo con
  registro) es seguro pero no gana nada: no se aplica.

## 3. Pendientes para 12b-3 (Vita) y después
- **Decisión del usuario (03/12/26 18:31): el plan B sigue, con la puerta** (abajo).
- Medir en el banco: zona «musyx» con `aux=0` frente a `aux=1` y `auxn=` en un núcleo libre; DN/FZ en el hilo; ¿`hilo` por defecto en la Vita?
- Si sigue el plan B: D2 y el dibujo de la 2.ª instancia en otro núcleo (la puerta); MusyX y aux_hilo FUERA de la 2.ª instancia (sus estáticos y
  semáforos se clonarían) y aserto de que el dibujo no corre tics; ARAM fuera del renombrado y RAM a 24 MiB.
- Una instantánea L3 tiene que llamar antes a `mx_aux_hilo_juntar` (`tools/estado_host.tsv`, «cola»). Ampliar el volcado de la DSP más allá de 10 000 fotos.
