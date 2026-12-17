<!-- RKO (06/12/26 10:04) — T9.13b-2b (orq): el render en su núcleo sobre vitaGL, la medida de ss=2 y los CG compilados al instalar -->
# F9 · El render en su núcleo sobre vitaGL (T9.13b-2b)

Hecho el 05-06/12/26 con el usuario y su **PSTV** (<IP de la LAN> por WiFi), en dos sesiones: el usuario apagó el equipo a mitad de la puerta (25/59)
y se reanudó al día siguiente con `build/t913b2b/orq/reanudar.sh`. Orquestador + A (render en su núcleo, medida de ss), B (CG al instalar, oráculo
de los contratos, juicio) y revisor R; semáforo 10; `build/t913b2b/`. Informes: `build/t913b2b/orq/informe_{a,b,r}.md`. Datos del juego: nunca al repo.

**Decisiones del usuario (05/12/26):** (1) seguir con vitaGL salvo que no sea posible; (2) medir primero el coste de `ss=2`; (3) los CG se compilan
al instalar, en este tramo.

## 1. Resultado
- **La puerta vuelve a pasar con el render en su núcleo** (`hilos=3`, `ss=2`; `build/t913b2b/b/juicio/a3b/tabla.txt`): 223/223 frames 1v1 leídos;
  personajes 223/223 ≥ 0,98 (mín 0,9861, media 0,9952), escenario 223/223 ≥ 0,96 (mín 0,9816, media 0,9971), COLOR máx 1,49 / 1,44.
  **0 compilaciones** en las 59 líneas (todo de la caché GXP). En la entrega 2, las 19 lecturas de `hilos=3` son **iguales byte a byte** a las de
  2a2 en un hilo.
- **vitaGL dibuja desde un hilo que no es el principal** (no usa TLS ni comprueba el hilo; el contexto de GXM es global): desde 2a todo corría ya
  en «scon4-juego», y la autoprueba de geometría en un hilo recién creado (`geom=2`) da BIEN. No hizo falta sceGxm.
- **CG al instalar** (fase `preparar` del pase S): desde la caché vacía, **195/195 programas en 346,5-347,3 s** (0 fallos); la 2.ª pasada, 0
  compilaciones en ≈ 5,5 s; cortada a los 5 programas, sigue donde iba. Las 55 escenas de la puerta usan 105 programas, todos dentro de los 195.

## 2. Medida de ss=2 (A1; un hilo en el núcleo 0, todos los dibujos, sin lecturas, sin compilar; p50 ms)
| escena | GPU ss=1 → ss=2 | frame entero ss=1 → ss=2 | VRAM |
|---|---|---|---|
| vscom | 57 → 178 | 154 → 275 | 17,2 → 24,5 MiB |
| sg4_modo_ver_1v1 | 79 → 257 | 161 → 340 | 17,5 → 25,2 MiB |
| dinl_vscom | 58 → 184 | 158 → 284 | 17,0 → 24,7 MiB |

GPU = `glFinish` tras el swap (vitaGL cierra la escena en el swap; cota inferior). ss=2 = **×3,1-3,3 de GPU**, +7,7 MiB de VRAM, +3,8 MiB de
montón; la CPU no cambia. Con carga (memcpy 2×4 MiB en otro núcleo, ≈ 220 MB/s), la GPU igual y la CPU +40 %. **Decisión pendiente del usuario:**
si ss=2 se queda (recomendado: opción, no fijo; decidir con T9.19, porque ni a 1× la GPU baja de 57 ms).

## 3. El render en su núcleo (A2)
- **Frame partido** en `gxgl`: `gxgl_frame_cpu` (borrado guardado, gxtex, gxpaq con los ganchos; **sin GL**; las subidas/borrados de texturas van
  a una cola con nombres de una reserva de 1024) y `gxgl_frame_gl` (vacía la cola en orden, borra el EFB, dibuja). Al volver de `frame_gl` el
  render ya no lee nada del trabajador: es el **«liberado por el render»**. En el PC solo con `-DGXGL_PARTIDO` (el oráculo de B); el objeto normal
  del PC es idéntico (md5 8a50b6bc…), y el frame partido en serie da los 223 PNG iguales byte a byte.
- **`hilos=3` en el banco**: productor (la .dff hace de juego) en el núcleo 0, trabajador de gxcola en el 1, render en el 2; FIFO doble; el FPSCR
  del render se copia a los otros dos. Contratos de `gxcola.h`: (1) barrera de reserva (en el banco, el productor junta antes de cada escritura;
  **en el juego sigue pendiente**), (2) el trabajador espera el «liberado» del render, (3) FIFO doble.
- **Coste con el render en su núcleo** (tanda larga, ss=2, periodo p50 / p95 / p99 ms): vscom 190,8 / 197,3 / 197,3 (con carga 196,7 / 201,9),
  dinl 196,9 / 210,4 / 213,6 (con carga 203,2 / 218,4 / 221,0); en un hilo eran 275 / 284. **El render no espera nunca al trabajador**: el
  cuello de botella es la GPU (178 ms).
- **Oráculo de B en el PC** (`build/t913b2b/b/oraculo/`): productor · gxpaq · render (con su contexto EGL) frente a la serie, con esperas al azar,
  frames sin dibujo y cambios de escena: 55/55 .dff IGUAL (imagen, lotes, estado, texturas), copias 11/11, escenas 4/4; TSAN 0 carreras; mutantes
  6/6 cazados (FIFO simple → imagen distinta; sin «liberado» → SIGSEGV; sin reserva → escrituras con el trabajador vivo).

## 4. Incidencias y arreglos
- **La tanda con carga se colgó** (entrega 2, línea 4): la carga y el productor estaban en el mismo núcleo y con la misma prioridad, y **el
  planificador de la Vita no reparte turnos entre hilos de igual prioridad** (el memcpy no se bloquea nunca). La carga va al núcleo 3 (CapUnlocker)
  o, si no, al 0 con prioridad 191; latidos en la traza.
- **Revisor R**: sin graves; arreglados M1 (la caché GXP se escribe a `.tmp` con cada fwrite/fflush/fclose comprobado y luego rename), M2 (una
  subida que falla se reintenta y se cuenta: «SUBIDAS FALLIDAS»), B1 (`g->error` solo lo toca el render) y B6 (la carga que no arranca no cuelga
  la línea). Verificado en la PSTV (entrega 4): «sin escribir 0», ningún `.tmp`, 0 subidas fallidas, carga en el núcleo 3 a 138 MB/s.
- Reglas: A y B lanzaron una vez cada uno una orden en segundo plano con forma prohibida (`… && … &`, `cd X && … &`); A escribió una hora RKO a
  mano y la corrigió.

## 5. Pruebas del cierre
PC sin cambios (`build/t913b2b/orq/cierre.out`): ctest 135/135 y 158/158, lockstep 75 IGUAL (sin0/sin/nulo y diferido), check.sh OK, vídeos
iguales, redes (texturas, triángulos, flujo, gxtev) sin líneas malas, bancos de sombreadores, gxgl_red, copias, oráculos de 13b-1, builds de la
Vita y envoltorios LIMPIO frente a 2a2.

## 6. Pendiente (para 13c y después)
- El contrato (1) de gxcola en el juego real (punto c1, frames sin dibujo); `ss`/`bc1` en el XFB, la presentación y las copias del EFB (latentes
  de R en 2a2); suma de comprobación del binario GXP en la caché (T9.17); los programas fuera del corpus de 195 se siguen compilando en el frame.
- **Rendimiento**: la GPU es el cuello (57-79 ms a 1×, 178-258 a 2×): T9.19.
