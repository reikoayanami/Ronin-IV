<!-- RKO (06/11/26 10:40) — T7.16 (orquestador): pasado de build/t716/c/combate.md; añadida la sesión con el usuario (§ final) -->
<!-- RKO (06/11/26 09:03) — T7.16 (C): borrador de la tabla del combate frente a Dolphin (el orquestador lo pasa a docs/) -->
<!-- RKO (06/11/26 09:23) — T7.16 (R): SCON4_UNIMPL=tolerant en cada orden de scon4-core: sin ella el port aborta al arrancar («UNIMPL (estricto): OSRegisterVersion, llamada desde GXInit»), con y sin ventana; y la comprobación del §3 compara solo
     los frames de pad.log (con SCON4_MAX_FRAMES = último frame de la partida, conv.log acababa 4 frames antes y el diff
     salía DISTINTO aunque todos los frames comunes eran iguales) -->
# T7.16 · El combate medido frente a Dolphin

Mismo método que T7.15 (docs/verify/estados.md): misma semilla (0x00C0FFEE), tabla anclada (padgen), Dolphin 2606 nogui con
**`--video OGL`**, port con ventana OCULTA y capturas del EFB; métrica `tools/verify/ssim.py` (SSIM de Wang en luma, peor tesela 8×8,
% < 0,5, dif. RGB) y, nuevo, **por zonas** (`--zonas`, `--mapa-zonas`): rejilla hud (y 0-96) / fondo (96-288) / suelo (288-480) ×
izq / centro / der. Antes = `build/port-linux-gcc-ventana` (HEAD); después = el árbol con A y B (`build/t716/c/linux-gcc-ventana`,
aurora con 0001-0004; sus capturas son las mismas, byte a byte, que las de la build de A). Dos referencias de Dolphin: la de siempre
(«rápida») y con **`-C Graphics.Hacks.FastTextureSampling=False`** («manual», el muestreo del hardware: ver A).

## Guiones (tools/pad/ssim/, SG4JDA, 1v1 Fight, `ports 2`, sin CPU)
| guion | escenario | P1 / P2 | anclas port / Dolphin |
|---|---|---|---|
| combate_sg4_cerezos.pad | **Konoha Gates - Night** (los cerezos de la captura del usuario; ruleta: 17 abajo desde Aquarium) | Orochimaru (19, 10 arriba) / Jiraiya (23, 12 arriba) | 0: 73/198 · 1: 803/928 · 2: 7288/7413 · 3: 7538/7795 |
| combate_sg4_agua.pad | **Great Naruto Bridge** (el mar; 12 abajo) | Kakashi (3, 5 abajo) / Naruto (8) | 0: 73/198 · 1: 803/928 · 2: 5614/5739 · 3: 5882/6170 |
| combate_sg4_noche.pad | **Tanzaku Castle** (castillo, luna, faroles y luciérnagas; 3 abajo) | Sakura (7, 4 abajo) / Rock Lee (4, 7 abajo) | 0: 73/198 · 1: 803/928 · 2: 4608/4733 · 3: 4858/5101 |

- **Anclas:** 0 título, 1 selección, 2 `escena=6`, 3 **`mem=0x80243A20,1`**: en 1v1 Fight se pone a 1 al acabar la carga de los personajes,
  justo antes del vuelo de cámara (port escena6 + 250…268; Dolphin + 368…431). Absorbe la carga: desde ahí el desfase es **0** en vuelo,
  entrada y combate de agua y noche, y **+1** en el combate de los cerezos; estable 15/15 (d−2…d+2, dos ejecuciones de cada lado).
- **Determinismo:** port, SCON4_PAD_LOG (col. 6 y 7) idéntico en dos ejecuciones (9996 frames los tres); Dolphin, 408/408 PNG, anclas.tsv y
  osreport (≈ 23 100 líneas) idénticos.
- **Cómo se llega:** la ruleta de escenarios de SCON4 gira sola y un SY- la para siempre en Aquarium (anillo de 31; con 14 SY+ no sale
  el 17 de abajo: sale Konoha Gates - Day); **en Dolphin P2 pierde pasos del cursor si se mueve mientras cargan los retratos de P1**
  (salían Tsunade, Neji, Kidōmaru): «+400 -» entre los pasos de P1 y los de P2. Generador: build/t716/c/gen_guiones.sh.
- **Estados** (ancla 3 + d): v = vuelo de cámara (+40) · e = entrada de P2 (+200) · q = quietos, libres (+680) · g = el B de P1 (+920) ·
  r = tras dos golpes (+1440) · w = los dos en el borde izquierdo (+2240; en los cerezos asoman los árboles).
- **La captura del usuario** (árboles detrás de los luchadores, Jiraiya a la izquierda) no sale con estos guiones: en 1v1 Fight la
  cámara del combate mira siempre a la puerta (también en la 2.ª ronda y saltando por encima del rival); los cerezos se ven en el vuelo,
  en la entrada de Jiraiya y en el borde izquierdo. Queda para la sesión (¿otro modo?).

## Escala 1: los 18 estados de combate (antes → después, frente a Dolphin MANUAL)
| estado | j* | SSIM | peor tesela | < 0,5 | dif. RGB | zona que más cambia |
|---|---|---|---|---|---|---|
| a-e | +0 | 0.9851 → 0.9990 | 0.603 → 0.945 | 0.09 → 0.00 % | 0.77 → 0.27 | fondo.centro 0.974 → 0.999 |
| a-g | +0 | 0.9748 → 0.9987 | 0.362 → 0.805 | 0.44 → 0.00 % | 1.68 → 0.31 | fondo.centro 0.961 → 0.998 |
| a-q | +0 | 0.9736 → 0.9985 | 0.227 → 0.837 | 0.44 → 0.01 % | 1.77 → 0.32 | fondo.centro 0.958 → 0.999 |
| a-r | +0 | 0.9742 → 0.9988 | 0.347 → 0.896 | 0.42 → 0.00 % | 1.76 → 0.31 | fondo.centro 0.955 → 0.998 |
| a-v | +0 | 0.9837 → 0.9989 | 0.685 → 0.925 | 0.13 → 0.00 % | 0.88 → 0.27 | suelo.der 0.974 → 0.999 |
| a-w | +0 | 0.9730 → 0.9987 | 0.472 → 0.895 | 0.48 → 0.00 % | 1.78 → 0.32 | fondo.centro 0.952 → 0.998 |
| c-e | +0 | 0.9563 → 0.9969 | 0.084 → 0.086 | 1.27 → 0.11 % | 2.28 → 0.56 | fondo.izq 0.875 → 0.996 |
| c-g | +0 | 0.9750 → 0.9911 | -0.009 → -0.010 | 0.82 → 0.74 % | 2.29 → 1.43 | fondo.der 0.967 → 0.997 |
| c-q | +1 | 0.9816 → 0.9980 | 0.543 → 0.858 | 0.11 → 0.00 % | 1.38 → 0.52 | fondo.centro 0.972 → 0.999 |
| c-r | +1 | 0.9821 → 0.9979 | 0.488 → 0.909 | 0.09 → 0.00 % | 1.40 → 0.54 | fondo.centro 0.973 → 0.998 |
| c-v | +0 | 0.9517 → 0.9951 | 0.331 → 0.662 | 1.45 → 0.07 % | 2.34 → 0.66 | hud.izq 0.807 → 0.996 |
| c-w | +1 | 0.9795 → 0.9976 | 0.372 → 0.653 | 0.27 → 0.02 % | 1.39 → 0.49 | suelo.centro 0.965 → 0.997 |
| n-e | +0 | 0.9845 → 0.9955 | 0.063 → 0.063 | 0.35 → 0.32 % | 0.82 → 0.45 | fondo.centro 0.950 → 0.979 |
| n-g | +0 | 0.9772 → 0.9970 | 0.176 → 0.171 | 0.29 → 0.14 % | 1.50 → 0.35 | fondo.centro 0.952 → 0.995 |
| n-q | +0 | 0.9786 → 0.9984 | 0.464 → 0.826 | 0.17 → 0.00 % | 1.52 → 0.30 | fondo.izq 0.965 → 0.998 |
| n-r | +0 | 0.9770 → 0.9985 | 0.496 → 0.870 | 0.16 → 0.00 % | 1.48 → 0.30 | fondo.centro 0.950 → 0.997 |
| n-v | +0 | 0.9851 → 0.9978 | 0.104 → 0.104 | 0.19 → 0.11 % | 0.79 → 0.32 | fondo.centro 0.979 → 0.999 |
| n-w | +0 | 0.9773 → 0.9982 | 0.214 → 0.780 | 0.20 → 0.01 % | 1.50 → 0.31 | fondo.centro 0.947 → 0.995 |

Frente a Dolphin rápido (la referencia de T7.15) después da 0,9957-0,9996 en todo salvo los cerezos de cerca, que «empeoran» o casi no
cambian (c-v 0,9718 → 0,9702; c-e 0,9712 → 0,9747): el Dolphin rápido recorta el LOD antes de elegir mag/min y amplía con NEAR el follaje
(CMPR sin mips, mag NEAR / min LINEAR), igual que hacía aurora (A). Antes, frente a los dos: rápido 0,9712/0,9718, manual 0,9563/0,9517
(el follaje, fondo.izq 0,941 → 0,875 y hud.izq 0,933 → 0,807 en el vuelo, por detrás del HUD).

**Lo que queda (todo azar o fase, ninguna zona de imagen):** c-g 0,991 (la nube de polvo bajo el pie de Jiraiya: Dolphin la tiene en ese
frame y el port no; suelo.centro 0,962), n-e 0,9955 (cejas y ojos de Rock Lee en su entrada; fondo.centro 0,979), n-v/n-g (luciérnagas
de Tanzaku Castle en otros sitios: el port sí las tiene), c-e (Jiraiya parpadea en el port y no en Dolphin; peor tesela 0,086 en el ojo).
Son los casos del polvo del estado 7 y del libro de Kakashi de B: HSD_Rand llega distinta tras las cargas.

## Los 10 estados de T7.15 (mismas copias y mismos desfases j* de T7.15; K = 0)
Frente a las referencias de T7.15 (Dolphin rápido):
| estado | j* | SSIM | peor tesela | < 0,5 | dif. RGB | zona que más cambia |
|---|---|---|---|---|---|---|
| 1 | +158 | 0.9982 → 0.9999 | 0.985 → 0.999 | 0.00 → 0.00 % | 1.10 → 0.15 | suelo.izq 0.997 → 1.000 |
| 2 | +17 | 0.9958 → 1.0000 | 0.975 → 0.999 | 0.00 → 0.00 % | 1.70 → 0.11 | fondo.centro 0.993 → 1.000 |
| 3 | -33 | 0.9650 → 0.9678 | -0.063 → -0.086 | 1.38 → 1.52 % | 3.67 → 2.41 | hud.centro 0.986 → 0.998 |
| 4 | +49 | 0.9309 → 0.9358 | -0.221 → -0.232 | 6.52 → 6.52 % | 4.29 → 2.62 | suelo.izq 0.932 → 0.939 |
| 5 | +49 | 0.9675 → 0.9725 | -0.112 → -0.095 | 2.41 → 2.43 % | 2.93 → 1.15 | suelo.centro 0.972 → 0.979 |
| 6 | +111 | 0.9693 → 0.9989 | 0.489 → 0.883 | 0.15 → 0.00 % | 1.53 → 0.37 | fondo.centro 0.944 → 0.998 |
| 7 | +0 | 0.8550 → 0.8710 | -0.229 → -0.230 | 12.55 → 12.26 % | 6.73 → 5.70 | suelo.izq 0.949 → 0.999 |
| 8 | +0 | 0.9032 → 0.9128 | -0.246 → -0.270 | 7.86 → 7.69 % | 3.81 → 2.75 | suelo.izq 0.860 → 0.880 |
| 9 | +224 | 0.9557 → 0.9982 | 0.222 → 0.872 | 0.79 → 0.00 % | 2.19 → 0.55 | fondo.izq 0.915 → 0.999 |
| 10 | +135 | 0.9600 → 0.9985 | 0.404 → 0.925 | 0.54 → 0.00 % | 2.12 → 0.57 | fondo.izq 0.927 → 0.999 |

Frente a Dolphin manual (antes → después): 1 0,9980 → 0,9995 · 2 0,9958 → 0,9994 · 3 0,9652 → 0,9675 · 4 0,9309 → 0,9355 ·
5 0,9676 → 0,9723 · 6 0,9693 → 0,9989 · 7 0,8555 → 0,8716 · 8 0,9038 → 0,9133 · 9 0,9557 → 0,9982 · 10 0,9600 → 0,9986.
Nada empeora en SSIM; la peor tesela de 3, 4 y 8 baja un poco (−0,01…−0,03) dentro de zonas que ya no casan por fase (Sakura que
habla, retratos, la pausa sobre el sapo animado). 3/4/5/7/8 siguen por debajo por contenido (fase, azar), no por imagen.

## Escala de ventana (1,4708 y 2,1458; la captura es la imagen entera reducida a 640×480) frente a Dolphin manual 1×
Las cifras absolutas son más bajas porque se compara una imagen supermuestreada y reducida con una de 1× (no es la misma imagen: T7.14);
lo que cuenta es el antes → después y que no aparezca nada nuevo.

| estado | 1,4708 antes → después | 2,1458 antes → después |
|---|---|---|
| 1 | 0.9881 → 0.9892 | 0.9939 → 0.9950 |
| 2 | 0.9802 → 0.9817 | 0.9898 → 0.9910 |
| 3 | 0.9458 → 0.9449 | 0.9575 → 0.9577 |
| 4 | 0.9124 → 0.9139 | 0.9241 → 0.9258 |
| 5 | 0.9476 → 0.9493 | 0.9603 → 0.9624 |
| 6 | 0.9160 → 0.9210 | 0.9416 → 0.9504 |
| 7 | 0.8295 → 0.8342 | 0.8435 → 0.8487 |
| 8 | 0.8849 → 0.8878 | 0.8949 → 0.8985 |
| 9 | 0.8939 → 0.8995 | 0.9217 → 0.9332 |
| 10 | 0.8999 → 0.9103 | 0.9307 → 0.9406 |
| a-e | 0.9165 → 0.9183 | 0.9274 → 0.9289 |
| a-g | 0.9339 → 0.9394 | 0.9493 → 0.9546 |
| a-q | 0.9313 → 0.9355 | 0.9466 → 0.9523 |
| a-r | 0.9341 → 0.9389 | 0.9493 → 0.9543 |
| a-v | 0.9467 → 0.9483 | 0.9577 → 0.9613 |
| a-w | 0.9310 → 0.9359 | 0.9474 → 0.9538 |
| c-e | 0.9190 → 0.9396 | 0.9323 → 0.9567 |
| c-g | 0.9357 → 0.9431 | 0.9460 → 0.9534 |
| c-q | 0.9368 → 0.9438 | 0.9494 → 0.9571 |
| c-r | 0.9380 → 0.9458 | 0.9500 → 0.9579 |
| c-v | 0.9113 → 0.9366 | 0.9207 → 0.9507 |
| c-w | 0.9444 → 0.9507 | 0.9578 → 0.9642 |
| n-e | 0.9256 → 0.9272 | 0.9359 → 0.9384 |
| n-g | 0.9359 → 0.9398 | 0.9556 → 0.9613 |
| n-q | 0.9365 → 0.9412 | 0.9582 → 0.9642 |
| n-r | 0.9355 → 0.9394 | 0.9556 → 0.9613 |
| n-v | 0.9554 → 0.9584 | 0.9656 → 0.9700 |
| n-w | 0.9359 → 0.9398 | 0.9559 → 0.9629 |

Todo mejora salvo el estado 3 a 1,4708 (0,9458 → 0,9449, fondo.der 0,868 → 0,858: la cara de Sakura, desfasada; en j = 0 sube, 0,9337 → 0,9356).
**Sombras a escala no entera** (% de píxeles casi negros en el suelo, y ≥ 288; T7.14): c-q 0,03 (1×) / 0,08-0,10 (1,4708 y 2,1458) frente a
Dolphin 0,04; a-q 0,02-0,03 frente a 0,03; n-q 0,57-0,63 frente a 0,64; 9 y 10, 0: sin la cuña negra.

## Validación
- **Nada del juego cambia por la imagen:** columnas 6 y 7 de SCON4_PAD_LOG idénticas entre la build del orquestador, la de A y la del
  árbol (A+B), a escala 1 y 2,1458, en los 3 guiones de combate y 4 de T7.15 (cerezos/agua/noche 9996 frames, entreno 5596, 2p 3996,
  4p 12 596, ita 3796).
- **ctest** del preset linux-gcc-ventana con el árbol (A+B, aurora 0001-0004): 68/68.
- Capturas de la build de A = las de la build del árbol, byte a byte (84 de 84 comparadas), y las mismas cifras en los 28 estados.

## Sesión del usuario (órdenes)

Todo desde `~/Projects/scon4-decomp`. Binario: el del orquestador tras integrar A y B (`build/port-linux-gcc-ventana/scon4-core`).
Carpeta de salida nueva por sesión: `S=build/t716/sesion/$(date +%H%M)`.

## 1. Jugar un escenario con ventana y grabar
El guion de sesión lleva el juego (título → 1v1 Fight → personajes → escenario) hasta el ancla de «personajes cargados» y desde ahí
manda tu mando (P1). **No toques el mando hasta que empiece el vuelo de cámara**: antes manda la tabla (lo que pulses se ignora).
**En SCON4 (sesion_sg4_*), DOS mandos conectados** (el 8BitDo y el Qanba, el segundo sin tocar): con uno solo, en cuanto acaba la tabla
P2 queda desconectado y SCON4 se pausa solo («PAUSED BY P2», build/t716/c/x/s_cerezos_par.png) y además Dolphin no lo puede repetir
(la tabla anclada tiene una sola cabecera de mandos). stderr dice quién es el jugador 1 (`scon4: jugador 1: «…»`). En G4NJDA
(sesion_g4_entreno, un mando) basta uno.
```
S=build/t716/sesion/$(date +%H%M); mkdir -p $S
G=sesion_sg4_cerezos      # o sesion_sg4_agua, sesion_sg4_noche (SG4JDA) · sesion_g4_entreno (G4NJDA, para la pausa)
ISO=SG4JDA                # G4NJDA con sesion_g4_entreno
python3 tools/pad/padgen.py tools/pad/ssim/$G.pad --anclada > $S/$G.anc
SCON4_UNIMPL=tolerant SCON4_SEED=0x00C0FFEE SCON4_PAD_REPLAY=$S/$G.anc SCON4_PAD_LOG=$S/pad.log SCON4_VENTANA_DIR=$S/datos \
  build/port-linux-gcc-ventana/scon4-core boot orig/$ISO/$ISO.iso --ventana --mando --grabar $S/partida.tsv 2> $S/sesion.err
```
- `sesion.err` guarda las líneas `ANCLA k f=…` (hacen falta para pasar la partida a Dolphin) y `SEED`.
- Para la **pausa** (`sesion_g4_entreno`, Ino contra el muñeco): abre y cierra la pausa como lo hiciste en T7.14 (START corto,
  START mantenido, START justo después de cerrar con A) y di de palabra qué esperabas en cada intento.
- Para los **cerezos**: en el combate la cámara mira a la puerta; los árboles se ven en el vuelo de cámara, en la entrada de Jiraiya
  y yendo los dos hacia la izquierda. Si consigues el encuadre de tu captura (los árboles detrás), recuerda cómo.
- Jugar libre sin guion (sin poder llevarlo a Dolphin): `SCON4_UNIMPL=tolerant build/port-linux-gcc-ventana/scon4-core boot orig/SG4JDA/SG4JDA.iso --ventana --mando --grabar F.tsv`.

## 2. Reproducir la partida en el port (exacta)
```
SCON4_UNIMPL=tolerant SCON4_SEED=0x00C0FFEE SCON4_PAD_REPLAY=$S/partida.tsv build/port-linux-gcc-ventana/scon4-core boot orig/$ISO/$ISO.iso --ventana
```
(Con `SCON4_PAD_LOG=$S/rep.log`, las columnas 6 y 7 tienen que salir iguales a `$S/pad.log`.)

## 3. Llevarla a Dolphin
```
python3 tools/verify/grabacion.py tools/pad/ssim/$G.pad $S/partida.tsv --port-err $S/sesion.err --salida $S/conv
# comprobación en el port: la tabla convertida da lo mismo que la partida (columnas 6 y 7)
SCON4_UNIMPL=tolerant SCON4_SEED=0x00C0FFEE SCON4_PAD_REPLAY=$S/conv.anc SCON4_PAD_LOG=$S/conv.log SCON4_VENTANA_OCULTA=1 SCON4_VENTANA_DIR=$S/datos \
  SCON4_MAX_FRAMES=$((16#$(tail -1 $S/partida.tsv | cut -d' ' -f1) + 10)) \
  build/port-linux-gcc-ventana/scon4-core boot orig/$ISO/$ISO.iso --ventana 2> $S/conv.err
# (los frames de la partida: SCON4_MAX_FRAMES = último + 10, porque el log acaba unos frames antes del valor de
#  SCON4_MAX_FRAMES, y se comparan solo los de pad.log)
diff <(grep -v '^#' $S/pad.log | cut -d' ' -f1,6,7) <(grep -v '^#' $S/conv.log | cut -d' ' -f1,6,7 | head -n $(grep -vc '^#' $S/pad.log)) && echo IGUALES
# Dolphin sin ventana (imágenes en $S/dol/run/frames; el mapa imagen → frame lógico en frames_map.tsv)
# N = último frame de la partida + ≈ 1000 en SG4JDA (+ ≈ 6000 en G4NJDA: los vídeos y las cargas de Dolphin)
tools/aislar.sh -m 4G tools/oracle/tdol_anclado.sh --seed 0x00C0FFEE $ISO $S/conv.bin $S/dol --frames N --every 5 --video OGL
```
Comparar frame a frame desde la última ancla: `build/t716/c/sesion/dol_sesion.sh ISO conv.bin SAL 3 desde hasta paso N` (pasada de
mapa + pasada de imágenes + ssim.py de cada par; espera el port en `x/s_SAL_conv` con todas las copias del tramo) y, para la pausa,
`build/t716/c/sesion/pausa_tramos.py PORT DOL 3 desde hasta` (en qué frames se ve el menú de la pausa en cada lado).

### La prueba de todo esto sin mando real (mando virtual de SDL, build/t716/c/sesion/prueba.sh)
| sesión | «usuario» | port: grabación tal cual / tabla convertida (col. 6 y 7) | Dolphin (tabla convertida) |
|---|---|---|---|
| sesion_g4_entreno + virtual_pausa.pad | START corto, A, START a los 6 frames, START mantenido 60, START, A, B | 5096/5096 iguales las dos | pausa en los mismos frames: +336 abre, +399/+400 cierra (A), el START de +407 no abre (ventana muerta), el mantenido de +440 abre en +442, el toque de +650 cierra en +652; 301 pares SSIM ≥ 0,959 |
| sesion_sg4_cerezos + virtual_cerezos.pad (UN mando) | anda, B, A, a la izquierda | grabación igual; convertida DISTINTA desde F+5 | — («PAUSED BY P2» en el port en vivo) |
| sesion_sg4_cerezos + virtual_cerezos2.pad (dos mandos) | igual | 8996/8996 iguales las dos | 201 pares SSIM 0,964-0,987 (build de antes, Dolphin rápido) |

(La lectura de la pausa coincide con T7.15: actúa por flanco y hay una ventana muerta justo tras cerrarla; un START que empieza ~40 frames
después de cerrar sí la abre aunque se mantenga.)

## Sesión con el usuario (06/11/26, 10:02-10:40)

Con ventana, dos mandos (8BitDo Ultimate 2 y Qanba Obsidian) y `build/t716/orq/sesion.sh cerezos|agua|noche|entreno` (las órdenes del §1
con `SCON4_MANDOS=build/t716/orq/mandos_sesion.ini`: atajos del port solo de teclado). Partidas en `build/t716/sesion/HHMM_<guion>/`.

- **Cerezos (Konoha Gates - Night):** «de lejos lucen muy bien»; de cerca, pixelados. La partida `1028_cerezos` (9 312 frames tras el ancla
  3), convertida con grabacion.py y reproducida en Dolphin (manual, OGL): **la misma pelea hasta el final**; 373 pares cada 25 frames,
  SSIM media 0,979, 240 ≥ 0,99; los bajos (0,39-0,47 en dos tramos de ~75 frames) son giros rápidos de cámara a un frame de fase. **El
  pixelado de cerca sale igual en Dolphin manual** (par de la copia 10500 del port, Jiraiya y Orochimaru pegados a los árboles: los mismos bloques en el follaje): es el mag NEAR que pide el juego
  (§ de A), fiel al hardware; el Dolphin del usuario no lo enseña por su anisotropía 16×. El usuario consiguió el encuadre de su captura
  (los árboles detrás de los luchadores) jugando.
- **Agua y noche (Tanzaku Castle):** «se ve bien de noche»; sin suelo oscurecido ni sombras negras.
- **La pausa: era un fallo del port, arreglado en el tramo.** Al acabar la tabla y pasar al vivo, los puertos 2-4 quedaban «sin mando»
  (err = −1 en su w2 y el bit de canal de w12 apagado) hasta que un mando pulsaba START para unirse (y ese START se traga). El juego veía
  desconectarse a P2 y se pausaba solo («PAUSED BY P2»): esa pausa solo la quita P2, así que START del 8BitDo (P1) no la cerraba y el X del
  Qanba (P2; su B de GameCube) sí. Además la grabación no se podía llevar a Dolphin (grabacion.py avisaba de w2/w12 distintas y la tabla
  convertida divergía desde F+5). Arreglo (`EntradaConfig.puertos_tabla`, entrada.c/entrada_sdl.c): los puertos que la tabla anclada
  deja conectados siguen conectados y en reposo en el vivo hasta que un mando los tome. Probado con un mando virtual (el caso de C): w12
  constante, sin pausa, tabla convertida = sesión. Con el arreglo el usuario: «respondiendo el Start cuando debe»; en el entrenamiento,
  «responde bien la pausa».
- **Abierto:** una pausa del PORT (atajo `toque:back`) saltó sola en la partida 1002 sin tocar Back, y en la misma partida el atajo
  grabar (`back+lb`) guardó `scon4-partida-006787.tsv`: algo dejó Back activo (¿el firmware del Qanba, que usa Back+botón para sus
  atajos?). Con atajos solo de teclado no se repitió. Y con la pausa del port puesta la ventana no se cierra con el botón de cerrar.
