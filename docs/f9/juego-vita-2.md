<!-- RKO (11/12/26 08:53) — T9.18b (orq): el juego en la Vita, 2.ª parte (H4): visor en vivo, lockstep en el aparato y pendientes de código -->
# F9 · El juego en la Vita, 2.ª parte (T9.18b) — H4

Hecho el 11/12/26 con el usuario, su **PSTV** (con el mando en la tele) y su **PSVita** de mano. Orquestador + A (visor, colores y mandos en el
juego vivo de la app), B (los pendientes de código), C (el lockstep de los sg4_* en el aparato) y revisor R; semáforo 10 (12 en la batería de cierre);
`build/t918b/`. Informes: `build/t918b/orq/informe_{a,b,c,r}.md`. Tope 5 h (06:40 → 11:40). 1.ª parte: `docs/f9/juego-vita.md`.

**Decisiones del usuario (11/12/26):**
- Los diagnósticos por fichero (`pruebas/*.txt`) se quedan en la app.
- El fflush por fila de `SCON4_PAD_LOG` basta: sin regla nueva en `lockstep.py`.
- **Se aceptan y regrabaron las dos referencias que mueve B**: `sg4_modo_3mc_score` (ya no se cae; las 6813 filas viejas iguales, llega al final con
  rc 4) y `sg4_modo_4p_coop` (`gf32 v[4] = 0`: solo la columna 7, f 8269-10229). Las viejas en `build/t918b/b/ref_antes/`.

## 1. Resultado
- **Lockstep en el aparato (PSTV, banco SCON40012 del árbol limpio f1ebd81, kit de C): los 13 pases IGUALES en las columnas 1-6** a las
  referencias de `build/ref_t918a` (también la última escena, los UNIMPL y la salida 4): `sg4_vscom`, `sg4_entreno`, `sg4_modo_ver_1v1`,
  `ver_pausa`, `entreno_grabar` y `1p_kumite` en L y LS, y `1p_score` LS (35 996 filas, 27 min). `ver_1v1` y `1p_score` son los que prueban el
  arreglo de Kankurou en el aparato. Resultados en `build/t918b/orq/aparato_banco/compara.tsv`.
- **Lockstep con el código de la app** (los tres hilos, `pruebas/app_lockstep.txt` = «sg4_vscom 3000 60»): **IGUAL en 1-6, 2996/2996** (la 7 como el banco).
- **Visor sobre el juego en vivo** (PSTV, fotos `build/t918b/orq/cap/visor_{1,2,3}.jpg`; Vita de mano, el usuario a ojo): cajas y esferas en su
  sitio sobre los personajes, el golpe en rojo, la ventaja en grande («+18»). Colores cambia en vivo; Mandos reasigna, guarda y se conserva al
  relanzar; «Salir del port» sin error.
- **Sticks analógicos** (los vio muertos el usuario en la Vita de mano): arreglados en la entrega 5; izquierdo (movimiento) y derecho (atajos de
  entrenamiento) bien en la Vita de mano y en la PSTV.
- **Apagado = coste cero** (todas las cifras del visor a 0 en `app_10s.txt`). Encendido FRENA: vs_cierre 0,69 ms, vvv_logico 0,27, dibujos 0,74,
  pero **la espera al render suma ≈ 24 ms por imagen** (2503 ms en 10 s; 0 imágenes adelantadas) → T9.19.
- Entrega final de A: **eboot fd6bcf6b9d6c9a84de6dedcb4116de16** (`build/t918b/a/final/`), instalada en la PSTV y en la Vita.

## 2. El visor en vivo (A)
- ImGui pinta **en el FBO de la presentación de gxgl** (`pant_fbo`, macro `IVGL_FBO`, 0 fuera de MV_APP: el banco no cambia, objetos iguales con
  `--strip-debug`) antes de `ivgl_blit`; el menú va en el mismo frame de ImGui, encima.
- Cámara: perspectiva, viewport y k del estado de GX de gxgl tras `gxgl_frame_cpu` (copiada por el trabajador) + la vista del CObj de la RAM.
  `vs_cierre` corre en la copia k ANTES de meterla en gxcola, con la perspectiva del frame anterior (constante en combate, medido). En el PC, el mismo
  camino frente a la cámara del banco: 0 DISTINTOS en 353 frames (`build/t918b/a/pc/cam.c`).
- La copia k espera (≤ 60 ms) a que el render pinte la k − 1, para que las cajas no vayan un frame por delante: es el coste del visor encendido.
  `pruebas/app_visor_sin_espera.txt` la quita (diagnóstico para T9.19).
- Apagado (capas sin cajas, el defecto, como el PC): ni `vs_cierre`, ni `vvv_logico`, ni copia de perspectivas, ni frame de ImGui.
- **Los sticks**: el mando se lee con `sceCtrlPeekBufferPositiveExt2`, y las funciones Ext tienen **su propio modo de muestreo**
  (`sceCtrlSetSamplingModeExt`); solo se ponía el normal → ejes a 0 = «centro». Ahora los dos en ANALOG_WIDE (lo apunta `app.txt`); `app_10s.txt`
  lleva «mando ahora: … sticks lx ly rx ry».
- **La caída al salir del lockstep**: `exit(4)` (SCON4_MAX_FRAMES) corría los atexit y destructores con el render y gxcola vivos dentro de GXM
  (volcado `build/t918b/orq/aparato_app/psp2core-salida-lockstep.psp2dmp`). `on_exit` → `apagar_hilos` antes de los destructores. «Salir del port» no se caía.

## 3. El lockstep en el aparato (C)
- Kit en `build/t918b/c/aparato/` (LEEME.md, `compara.py`, escenarios, env, refs): 13 pases por prioridad; el vpk del banco sale de un `git archive`
  de HEAD (el árbol común tenía cambios de A y B a medias). Validado antes en el PC con el mismo kit (13 iguales en 1-7) y una prueba negativa
  (la ref vieja de ver_1v1 da DISTINTO desde f 7377).
- `port/src/vita/app_lockstep.{c,h}`: con `pruebas/app_lockstep.txt` («nombre frames heap»), la app reproduce `esc/<n>.tsv`, escribe
  `registros/<n>.LS.app3h.frames` y sale a los N frames, sin mando vivo, menú, .ini ni tarjeta. **Renombrar el fichero al acabar** (si no, la app sigue en lockstep).
- `compara.py CARPETA [--variante app3h --pases sg4_vscom:LS]`: 0 = 1-6 iguales, 1 = DISTINTO (parar), 3 = faltan pases.

## 4. Los pendientes de código (B)
- **`sg4_modo_3mc_score` ya no se cae** (rc 139 desde T5.80): `SEQ_CMD` del port pasa por `seq_cmd_de`; un opcode ≥ 101 o con entrada nula va a
  `seq_op_fuera` (`port/src/os/seqtrace.c`), que avisa «SEQ-FUERA» una vez por pc y termina el hilo (ST_PC = 0; en un manejador solo lo corta).
  En la consola, tabla[0xCC] cae a media `get_song` sin prólogo: arma `audio/bgm/m%03d.trk`, abre la pista y vuelve a una pila ajena → se cuelga
  (cuadra con lo que vio Dolphin en T7.15: «m480.trk was not found» y «Unhandled Exception 3»). El port lo corta y sigue, a propósito.
- **UNIMPL con nombre en la Vita** (`port/src/guestfn.c`): sin `dladdr` escribe «≈ nombre+desp» con la función de `gfn_table` más cercana por debajo.
- **`%zu`**: ninguno compila para la Vita en las ≈ 400 fuentes de los dos vpk; regla [11] nueva en `tools/check.sh` (prohibido en `port/src/vita/`).
- **`model2.c`**: `gf32 v[4]` iniciado a 0 solo en la rama del port (el DOL no cambia).
- `eo_res_defecto` declarada en `port/src/gfx/entreno.h`.

## 5. Pendientes (T9.19 y después)
- **La velocidad** (≈ 8 frames/s en combate en la PSTV) y **la espera del visor encendido** (≈ 24 ms por imagen: probar `app_visor_sin_espera.txt`
  o pintar con la instantánea de cada imagen; `vs_cierre` 0,69 ms en la Vita frente a 2-3 µs en el PC).
- Para el usuario (A): ¿el visor encendido por defecto en la app?; ¿con espera o sin ella (según las cifras de T9.19)?
- Los paquetes subidos a la PSTV (`ux0:data/scon4/pruebas/*.vpk`): borrar con permiso del usuario.

## 6. Lecciones
- **Las funciones Ext/Ext2 de sceCtrl tienen su propio modo de muestreo**: `sceCtrlSetSamplingModeExt` además del normal, o los ejes llegan a 0.
- **`exit()` desde el hilo del juego corre los destructores con los demás hilos vivos**: apagar los hilos en `on_exit` antes.
- Con varios agentes en el árbol común, la build para el aparato sale de un `git archive` de HEAD (reproducible).
- Un static nuevo en `port/src` obliga a tocar `tools/estado_host.tsv`: correr el ctest entero antes de decir «terminado».
- `check.sh` enlaza `build/port-linux-gcc`: recompilarla antes, o ppcdiff falla con la `.a` vieja.
- En el aparato, un fichero de prueba que activa un modo (`app_lockstep.txt`) se renombra al acabar, y con un nombre que no exista ya (`fs move` no pisa).
