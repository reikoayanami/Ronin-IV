<!-- RKO (06/11/26 23:02) — T7.18: la puerta de imagen (orquestador, a partir de los informes de A, B, C y R) -->
# La puerta de imagen (T7.18)

Desde T7.18 la imagen del port no solo se mide frente a Dolphin: **se juzga**. 64 estados (los 10 de T7.15, los 18 de combate de T7.16 y
los 36 de efectos de T7.17) se capturan en el port y pasan dos puertas:
- **frente a Dolphin** (referencias del juego real en Dolphin manual, OGL, `FastTextureSampling=False`): SSIM ≥ 0,99, peor tesela 16
  ≥ 0,50 y dif. media RGB ≤ 2,0, con zonas excluidas por azar o fase; 15 estados `solo_port` no se juzgan aquí;
- **golden** (el port frente a sus propias capturas en la misma máquina): IGUAL (md5), PARECIDA (pasa con AVISO) o FALLA.

La métrica y la calibración están en docs/f7/verificacion.md §2.5.

## Ficheros
- `tools/verify/estados.tsv`: el **manifiesto** (versionado). Una fila por estado, con columnas por nombre: el guion (tools/pad/ssim/),
  la ISO, el ancla y el desplazamiento, el desfase port/Dolphin, la copia del port y la imagen de Dolphin, `excluir` (`-` o rectángulos
  `x0,y0,x1,y1;…`), `umbral` (`-`, `solo_port` o `ssim=…,peor=…,bajo=…,dif=…`) y el trato con su causa (`azar`, `fase`, `imagen`).
  `tools/verify/estados.py` lo lee (`guiones`, `lista`, `recoge`, `comprueba`).
- `tools/verify/referencias.sh [--dolphin] [--golden] [--capturas DIR] [-j N] [ESTADO|GUION…]`: genera las referencias en
  `build/ref/imagen/` (`dolphin/` y `golden/`; **fuera de git**: son imágenes del juego). Idempotente; no borra nada; para rehacer, otro
  `REF`. Variables: `REF`, `BIN`, `SEED`, `SCON4_IMAGEN_ENV` (p. ej. `"SCON4_VENTANA_ESCALA=2.1458"`), `MANIFIESTO`.
- `tools/verify/puerta.sh [-j N] [--sin-golden|--sin-dolphin] [ESTADO|GUION…]`: captura el port y llama a `tools/verify/puerta.py`.
  Códigos: **0 pasa, 1 falla, 77 no se puede juzgar** (falta la ISO, el binario o las referencias), 2 error de uso. Deja en `SAL/` las
  capturas, `dolphin.txt`, `golden.txt` y `resumen.txt`; el informe da, por estado, la métrica que no llega, la tesela (x, y) y la zona
  más baja (con `--mapas`, una hoja de diagnóstico).
- `tools/verify/puerta.py --manifiesto … --ref DIR --port DIR [--modo dolphin|golden] [--estricto] …` y sus pruebas sintéticas
  `tools/verify/test_puerta.py` (ctest `puerta_py`, sin datos del juego).

## ctest
- `imagen` (solo en el preset con ventana; etiqueta `imagen`, RUN_SERIAL): **salta (77) por defecto**. Para pasarla:
  `SCON4_PRUEBA_IMAGEN=1 [SCON4_PRUEBA_IMAGEN_J=3] ctest --preset linux-gcc-ventana -L imagen --output-on-failure`.
- Tarda **246 s con -j 1 y 109 s con -j 3** (casi todo son las capturas). No entra en `check.sh`: necesita la ISO, Dolphin y referencias
  que dependen de la máquina. Se pasa en cada cierre de tramo que toque gxtrad, aurora o la captura (con `--estricto` en golden si no
  se esperaba ningún cambio de imagen).
- `puerta_py` y `estados_manifiesto` sí van en el ctest de siempre (todos los presets).

## Golden
Son por máquina y por pila (Mesa, Dawn, kernel). Tras actualizar Mesa, o tras un cambio de imagen buscado, se rehacen en otro `REF` y se
comparan con las anteriores antes de sustituirlas. A escala de ventana solo vale golden (las de esa escala: `SCON4_IMAGEN_ENV`).

## Estado al cerrar T7.18 (06/11/26)
Con el binario del orquestador: **Dolphin PASA 49 + OMITE 15; golden IGUAL 64/64**. Falla cuando debe: aurora sin el 0004 → FALLA 41;
sin el 0003 → los cerezos; COPIAS=consola a escala de ventana frente a golden de esa escala → FALLA 16.

## Pendiente
- Sincronizar HSD_Rand/get_random en el ancla para juzgar los 15 `solo_port` frente a Dolphin (mientras, se podría juzgar solo el HUD).
- Un perfil de umbrales a escala de ventana con la caja.
- `puerta.sh` interrumpido con Ctrl+C deja la ejecución en curso del port hasta que acaba sola (`timeout --foreground` + trap).
- e-va: diferencia real pequeña en el borde izquierdo (peor tesela 0,545, poco margen).
- Unificar `tools/oracle/img_cmp.py` con `ssim.py`; retirar la reducción «punto» cuando nada la use.
- Probar la captura con la ventana visible (determinismo visible frente a oculta), con el usuario.
