<!-- RKO (11/12/26 16:19) — T9.19 (orq): la velocidad en la Vita, 1.ª parte («del tirón»): medido en el aparato, por vueltas -->
# F9 · La velocidad en la Vita (T9.19)

Hecho el 11/12/26 con el usuario, su **PSTV** (mando en la tele) y su **PSVita** de mano. Orquestador + A (la CPU: hilo del juego y trabajador de
gxcola), B (la imagen: GPU, resoluciones, 4:3), C (sonido, tirones de guardado y del registro, 4 jugadores) y revisor R; `build/t919/`.
Los cuatro agentes se cortaron dos veces (12:23 y 14:13); tras el 1.er corte se relanzaron (A2, B2, C2, R2) desde el disco y tras el 2.º **el
usuario decidió cerrar con lo que había**. Por eso los informes `build/t919/orq/informe_{a,b,c}.md` son borradores: la fuente es `build/t919/AVISOS.md`.
Se trabajó por **vueltas** en el aparato (una app juntada de A+B+C cada 45-60 min; registros y fotos en `build/t919/orq/{a1,b1,c1,a_e2,b2,v3..v7}/`).

**Decisiones del usuario (11/12/26):**
- **Solo 16:9** en la app de la Vita (4:3 fuera): 960×544, 847×480, 720×408, 640×362 y 480×272.
- **480×272 de serie en las dos consolas**, con la fila de resolución del menú (un `entreno.ini` que ya exista sigue mandando).
- **Filtro 1v1 encendido de serie** (los modos de 3-4 jugadores se paran con cartel; `pruebas/app_sin_filtro4.txt` lo apaga; apagado en el lockstep).
- **Sonido seguido (estirado WSOLA) de serie**: lo prefiere a «a trozos».
- Cerrar con lo que hay tras el 2.º corte; lo de la Vita de mano, a T9.20.

## 1. Resultado (combate 1v1 contra la CPU, medianas de las líneas de 10 s)
| Vuelta (app) | 480×272 | 720×408 | 960×544 | Qué entró |
|---|---|---|---|---|
| a1 (T9.18b, fd6bcf6b) | 12-13 frame/s | — | 8,7-9,0 | — (sin dibujo: ≈ 20 a cualquier resolución) |
| v4 (A-7) | ≈ 12 | ≈ 12,4 | 8,7-9,4 | cola del expansor de O1, cuña del 480 |
| v6 (A-11) | **15,5-16** | ≈ 12 | 8,6-9,5 | caché de DL con variantes, 16:9 en bloque, barrido en el ayudante |
| v7 (A-12) | **16-18** | — | — | sin el hash FNV de la FIFO |
| final (45e79861) | **≈ 18** (PSTV) / ≈ 17,5-19 (Vita de mano) | ≈ 12 | ≈ 9 | lo anterior + junta de la FIFO sin memcpy |

- A ≤ 720 **manda el trabajador de gxcola** (núcleo 1, `gxgl_frame_cpu`: 55 → 31-33 ms); a 960 **manda la GPU** (88-95 ms, sobre todo los
  cambios de escena del EFB y las copias: 47,5 ms de 90 sin un solo dibujo). Por eso 480 de serie.
- A 480 el render (49-50 ms) ya va casi a la par del frame (55): lo siguiente lo marcan **el render y el trabajador a la vez**.
- El juego solo (lógica + O1 + MusyX en el hilo del juego) tarda ≈ 50 ms en la app frente a 27,5 en el banco: la mitad es O1 inmediato (15-16 ms;
  `app_o1_diferido`/4.º núcleo probados como diagnóstico, no de serie) y la competencia por el bus con trabajador + GPU (3-5 ms).
- **El PC no cambia**: todo es de la app (`__vita__`/`MV_APP`) o va detrás de una global a 0. Lockstep del PC 75 × (sin0, sin, nulo) IGUAL;
  **lockstep de la app en la PSTV** (`sg4_vscom` LS app3h, eboot 45e79861): IGUAL, 2996/2996, col. 1-6 a 0, la 7 en 7 de 49 filas (f 2580, lo
  aceptado) (`build/t919/orq/aparato_app/`); banco en la PSTV: §6 (13/13 IGUAL).

## 2. La CPU (A)
- **Caché de DL de gxpaq con variantes**: el «bimodal» (≈ 45/62 ms) era la misma DL llamada en el frame con dos VAT distintos: se regrababa cada
  vez (92 DL por frame). Ahora hasta 4 variantes por DL (misma dirección y tamaño, distinto CP). Exacto (`gxpaq_medir --comprobar`).
- **16:9 en bloque**: 314-355 DL en bloque y 3-7 dibujo a dibujo (antes ≈ 330 dibujo a dibujo); repetir 25,2 → 11,5-12,4 ms.
  `pruebas/app_dl_ancho_lento.txt` lo vuelve a como antes.
- **El barrido de la validación de gxpaq en el ayudante** (núcleo 3): 9,7-9,9 → 1,4-1,5 ms en el trabajador (`gxpaq_frame_{empezar,barrer,seguir}`).
- **Sin el hash FNV-1a de la FIFO** en la app (`gxdec_sin_hash`, 0 de serie; nadie lo lee en la Vita): trabajador −7 ms.
  `pruebas/app_dec_hash.txt` lo vuelve a poner.
- **Cola del expansor de O1 4096 → 16384**: los polígonos estirados y la mitad negra en el Super de Ino eran de A (A-5/A-6); arreglado en la A-7.
- **`gxmtx_exp_juntar`** (`port/src/gfx/gxmtx_exp.{c,h}`, nuevo): las ≈ 7700 copias cortas por frame de la junta de la FIFO, de 8 en 8 sin memcpy
  (`test_gxmtx_exp`: 0 fallos de 347 846).
- Diagnósticos que se quedan (fichero en `ux0:data/scon4/pruebas/`): `app_trab_fases`, `app_o1_inmediato`, `app_c1_relajada` (no exacto),
  `app_barrido_serie`, `app_visor_con_espera`. El visor ya no espera al render (0,1-0,2 ms cada 10 s).

## 3. La imagen (B)
- **4:3 fuera de la app**; tabla de resoluciones con fotos (`orq/b1`, `orq/v3`).
- **La cuña negra del suelo a 480×272**: el alto de la copia de la sombra (145) era impar → VPH par (solo `__vita__`).
- Diagnósticos medidos que NO ganan (se quedan apagados): MSAA 4× a 480 (la GPU no cambia: sale gratis, sin opción de menú), z16, sin_glfinish,
  sin_descarte, **pasadas aparte** (las 2 copias de la sombra en su FBO: igual byte a byte en el PC, en la Vita 86-96 frente a 84-91 ms).
- `somb_rapido` (sombreadores aproximados): −13 ms de GPU a 960 por ≤ 3/255 en la imagen; apagado de serie (no es exacto).
- **VBO e IBO por frame (`app_gpu_vbo_frame`): DESCARTADO** — en el PC 0 distintas, pero en la Vita rompe la imagen entera (desplazamiento de 16 bits en
  `SceGxmVertexAttribute`, sospecha de R) y no ahorra nada. Apagado en toda entrega.
- CPU del render por fases (960): de ≈ 21 ms, 8-9,5 de atributos y VBO (copiar ≈ 1,3 MiB/frame a memoria sin caché), 3,3-3,9 de paleta e IBO, ≈ 3 de
  dibujos. `app_gpu_cache` (vglUseCachedMem) queda como diagnóstico; R: de serie no sin limpiar la caché.

## 4. Sonido, tarjeta y 4 jugadores (C)
- **Estirado WSOLA con búsqueda rápida, de serie 40/8/10 + margen 2**: faltas ≈ 45 cada 10 s (T9.18b) → 4-6 por sesión; «tardes» 0; retraso real
  a 480 ≈ 400-470 ms (antes ≈ 1,2 s a 960). El usuario: «menos a destiempo, sin cortes».
- **«Con otro tono»: medido, el tono NO cambia** (seno de 330 Hz → 328,4-329,2 Hz; sonido real del juego: 0,00 semitonos). Es el timbre de un estirado
  ×5-×7 (cada trozo de 80 ms se repite) y las notas largas. A 60 frame/s irá a 1×. WAV de prueba en `build/t919/c/pruebas/wav/`.
- Núcleo del audio: 1 de serie. El 2 no da frame/s; el 3 da +1 pero el dispositivo entrega tarde ≈ 1,2 veces/s → no. «Sonido reducido» no da
  frame/s a 480 → apagado (el +3,3 % de T9.14 no se nota en la Vita real).
- **Tarjeta diferida**: la captura en el hilo del juego (media 0,26 ms, máx 0,30) y el volcado en el hilo «scon4-es»; los encargos del registro en
  «scon4-reg» (antes un guardado podía esperar 1 s detrás de uno). Síncrona = T9.18b (máx 28,7 ms). Guardar ×2 + relanzar: sin aviso, lo guardado se carga.
- **Filtro 1v1** (4 Player Battle, Three Man Cell, 2P vs 2CPU): cartel y vuelta atrás (`orq/v5/filtro_3.jpg`). El modo Historia tiene combates 3MC
  que el filtro no para.

## 5. Pendientes (T9.20)
- **Vita de mano**: «el sonido crispa» y «momentos de tirones» (`build/t919/orq/final/vita_mano/`): faltas 18 en 248 s (PSTV 27 en 557 s), retraso
  real medio 392 ms (máx 1917), encargos de E/S máx 92,2 ms.
- `app_sonido_tempo_min.txt` solo se lee al arrancar (diagnóstico).
- Siguiente techo a 480: render (CPU de atributos/VBO, memoria con caché) y trabajador a la par; O1 fuera del hilo del juego (estudio M1 de A en
  `build/t919/a/m1s/`). A 960, los cambios de escena del EFB.
- Filtro y modo Historia (3MC); visor encendido por defecto (pendiente de T9.18b).
- Paquetes de prueba en la PSTV (`ux0:data/scon4/pruebas/t919_*.vpk`, `*.hecho`) y en la Vita (`t919_final.vpk`): borrar solo con permiso.

## 6. El banco en la PSTV (cierre)
- Banco final (SCON40012, **eboot e3d4ab67**, del árbol de cierre), cadena de 13 pases con △ en la PSTV (11/12/26, ≈ 15:5x-16:28):
  **los 13 IGUALES en las columnas 1-6** a `build/ref_t918a` (última escena, UNIMPL y salida 4 iguales; `compara.py` rc 0). La columna 7 (montón),
  igual que en T9.18b en cada pase (vscom 7 de 49 f 2580, ver_1v1 169 de 199, 1p_kumite 160 de 199, 1p_score 550 de 599…); tiempos ±1 %.
  Resultados en `build/t919/orq/aparato_banco/compara.tsv`.

## 7. Lecciones
- **vita-agent-use deduplica**: subir el mismo contenido que una subida anterior responde «verified» y NO crea el fichero → interruptores con
  contenido único y comprobar con `fs list`.
- **El menú de vita-memio (SELECT+DERECHA)** deja la captura de vita-agent-use en `frame_unavailable` (stage «pool») hasta reiniciar la PSTV.
- Una app al aparato cada 45-60 min, juntada de A+B+C, con horas exactas de cada interruptor (`horas.txt`): el usuario es el cuello de botella.
- Igual byte a byte en el PC no basta para lo que toca vitaGL/GXM (VBO por frame): probar en el aparato antes de ponerlo de serie.
- Un fichero de salida de una herramienta, siempre con su ruta en `tmp/` (B casi pisa un .dff con `--copias-lista`).
