<!-- RKO (06/11/26 20:53) — T7.17 (orquestador): pasado de build/t717/c/efectos.md (C) y build/t717/a/censo.md (A); añadidas la medida de R con los parches 0006/0007 y la sesión con el usuario -->
<!-- RKO (06/11/26 11:50) — T7.17 (C): borrador de la tabla de los efectos (copias del EFB) frente a Dolphin manual; el orquestador lo pasa a docs/ -->
# T7.17 · Los efectos medidos frente a Dolphin

Mismo método que T7.16 (docs/verify/combate.md): semilla 0x00C0FFEE, tabla anclada, port con ventana OCULTA y capturas del EFB, Dolphin 2606
nogui con **`--video OGL -C Graphics.Hacks.FastTextureSampling=False`** (manual) por tdol_anclado.sh; `tools/verify/ssim.py` con zonas
(hud / fondo / suelo × izq / centro / der). Antes = `build/port-linux-gcc-ventana` (HEAD, T7.16 integrado); después = con los arreglos de A
(y B: el suyo es del escritor de .dff, no cambia el directo).

## Guiones (tools/pad/ssim/, sin CPU, dos mandos)
| guion | ISO | escenario | P1 / P2 | anclas port / Dolphin |
|---|---|---|---|---|
| combate_sg4_efectos.pad | SG4JDA (1v1 Fight) | Konoha Gates - Night (17 SY- desde Aquarium) | Rock Lee (7 abajo) / Naruto (8) | 0: 73/198 · 1: 803/928 · 2: 6452/6577 · 3: 6720/6993 |
| combate_g4_efectos.pad | G4NJDA (2人で対戦) | 三竦み | Rock Lee (5 abajo) / Naruto (8) | 0: 73/5226 · 1: 1009/6162 · 2: 3824/8977 · 3: 4092/9373 |

La pareja es la de la captura de las manchas (build/t717/orq/manchas_usuario.png). Desde el ancla 3 (mem=0x80243A20,1): desfase **0** en todo el
combate (SG4 ±1 por las capturas de una de cada 2; G4 0 exacto, build/t717/c/desfase.py cada 200 frames), y Dolphin repetible (anclas idénticas).

**La pelea** (reconocimiento en build/t717/c/recon/r1-r8 con SCON4_FRAMEDATA, x/r*_fd.tsv):
- SG4JDA: Naruto 4X (292, su modo: el aura naranja; pide chakra ≥ 1/2 y deja 75) → Lee 5 agarres (5Y = 400: +1800 de chakra, 22-25 de daño)
  → chakra lleno (0x3C00) → Lee 5X (289, la técnica final) → 4 agarres y 3 A → Naruto con el chakra lleno y ~20 de vida, **pegados a la valla
  con el encuadre de la captura del usuario** (copia 11151) → Naruto 5X en el modo (291 → 408: la técnica final del Kyuubi, el aura roja) →
  un agarre tras acercarse 300 frames (la 408 lo deja a ~70) → **KO** («Point!», victoria, fundido cruzado a la 2.ª ronda, «Get Ready») →
  pausa de P1 dos veces.
- G4NJDA: otras reglas (tools/framedata/tabla_entrada.py --iso orig/G4NJDA/G4NJDA.iso): el 4X de Naruto pide el chakra **lleno**, el agarre
  da 1260 de chakra y 14-15 de daño y el tiempo se acaba antes (≈ 4230 frames desde que quedan libres). Lee agarra 8 veces (el 1.º se queda
  corto), 5X (289 → 403), agarres hasta el KO («一本!»), fundido a la 2.ª ronda y la pausa.
- **La pausa de los combates de SCON4 pide START mantenido** (> 20 frames, «Hold Start to Pause», como ya decía T7.15): con START 4 no se abre;
  con START 40 sí («PAUSED BY P1 / Resume / Strings / Quit») y A la cierra.
- **La sustitución (kawarimi) no sale**: Z, L, R, X, Y, L+R y A+B al recibir un golpe en el suelo, en 10 tiempos (de 6 antes a 14 después
  del golpe) y con el chakra lleno (recon/r4-r6): nada. En G4NJDA, 5Z/4Z son de los combates por equipos. En el código (code_800180e8.c ~4210)
  hay un gasto de 1/4 de chakra (0xF00) **en el aire** tras un golpe con un bit de +0x550 que no he identificado: queda para la sesión.

## Estados (ancla k + d)
SG4JDA (e-): m1 fundido título → menú (0+410) · m2 fundido a blanco al elegir escenario (2−15) · m3 del blanco a la pantalla VS (2+20) ·
a Naruto 4X (3+720) · o1-o7 técnica final de Lee (3+2150 destello, 2170 corte con fondo negro, 2200 estela oscura, 2300 lluvia y líneas,
2380 desenfoque radial, 2390 destello blanco, 2410 humo) · va la valla (3+4430) · k1-k6 técnica final de Naruto (4445 destello, 4460 primer
plano, 4475 fondo negro, 4505 estela, 4550 aura roja, 4610 final) · x1-x4 KO (5400 golpe final, 5450 «Point!», 5650 fundido cruzado,
5710 «Get Ready») · p1, p2 la pausa (6600, 7130).
G4NJDA (g-): m1 (0+410) · o1-o6 técnica final de Lee (3+2485, 2508, 2538, 2628, 2718, 2748) · x1-x3 KO (4048, 4138 «一本!», 4348 fundido) ·
p1, p2 lo que abre START mantenido (5188, 5428).
K = 6 en combate (desfase 0), 40 en menús y fundidos con carga. Órdenes: build/t717/c/estados.sh EP capm [sg4|g4].

## Antes → después, frente a Dolphin MANUAL
Antes = build del orquestador; después = el árbol con A (gxtrad.c y patches/aurora/0005-copias-efb-truncar-a-8-bits.patch) y B
(build/t717/c/linux-gcc-ventana, aurora 0001-0005; ctest 68/68). Escala 1 (métrica triple y la zona peor) y SSIM a escala de ventana
(1,4708 / 2,1458: imagen entera reducida a 640×480 frente a Dolphin 1×; cuenta el antes → después, no la cifra absoluta).

SG4JDA (combate_sg4_efectos.pad):
| estado | j* | SSIM | peor tesela | < 0,5 | dif. RGB | zona peor | 1,4708 | 2,1458 |
|---|---|---|---|---|---|---|---|---|
| e-a | +0 | 0.9944 → 0.9944 | 0.073 → 0.073 | 0.30 → 0.30 % | 0.93 → 0.93 | suelo.der 0.970 | 0.9461 → 0.9461 | 0.9523 → 0.9523 |
| e-k1 | +0 | 0.9977 → 0.9978 | 0.809 → 0.809 | 0.00 → 0.00 % | 1.13 → 0.98 | suelo.izq 0.997 | 0.9522 → 0.9523 | 0.9560 → 0.9560 |
| e-k2 | +0 | 0.9987 → 0.9987 | 0.897 → 0.897 | 0.00 → 0.00 % | 0.20 → 0.20 | suelo.der 0.997 | 0.9572 → 0.9573 | 0.9705 → 0.9705 |
| e-k3 | +0 | 0.9988 → 0.9991 | 0.899 → 0.900 | 0.00 → 0.00 % | 0.19 → 0.16 | suelo.der 0.998 | 0.9804 → 0.9807 | 0.9854 → 0.9856 |
| e-k4 | -1 | 0.8237 → 0.8244 | -0.130 → -0.128 | 10.11 → 10.11 % | 11.35 → 11.23 | suelo.centro 0.598 | 0.8132 → 0.8143 | 0.8088 → 0.8099 |
| e-k5 | -6 | 0.7468 → 0.7470 | -0.355 → -0.354 | 18.16 → 18.14 % | 21.73 → 21.64 | suelo.centro 0.403 | 0.7358 → 0.7361 | 0.7337 → 0.7339 |
| e-k6 | -1 | 0.6630 → 0.6632 | -0.255 → -0.254 | 29.44 → 29.42 % | 28.75 → 28.68 | fondo.centro 0.281 | 0.6527 → 0.6531 | 0.6506 → 0.6509 |
| e-m1 | +0 | 0.9784 → 0.9784 | -0.023 → -0.023 | 1.04 → 1.04 % | 0.99 → 0.99 | fondo.der 0.909 | 0.9578 → 0.9578 | 0.9694 → 0.9694 |
| e-m2 | +0 | 0.9440 → 0.9440 | -0.136 → -0.136 | 3.85 → 3.85 % | 1.74 → 1.74 | hud.centro 0.897 | 0.9274 → 0.9274 | 0.9372 → 0.9372 |
| e-m3 | +22 | 0.9995 → 0.9995 | 0.998 → 0.998 | 0.00 → 0.00 % | 0.12 → 0.12 | hud.der 0.999 | 0.9845 → 0.9845 | 0.9932 → 0.9932 |
| e-o1 | +0 | 0.9925 → 0.9925 | -0.026 → -0.026 | 0.44 → 0.44 % | 2.17 → 2.05 | suelo.centro 0.964 | 0.9457 → 0.9458 | 0.9498 → 0.9498 |
| e-o2 | +0 | 0.9980 → 0.9981 | 0.192 → 0.192 | 0.07 → 0.07 % | 0.17 → 0.17 | suelo.centro 0.991 | 0.9666 → 0.9666 | 0.9779 → 0.9779 |
| e-o3 | +0 | 0.9970 → 0.9974 | 0.927 → 0.927 | 0.00 → 0.00 % | 1.20 → 0.98 | fondo.centro 0.996 | 0.9702 → 0.9708 | 0.9730 → 0.9734 |
| e-o4 | +0 | 0.8556 → 0.8556 | -0.122 → -0.122 | 14.15 → 14.15 % | 6.21 → 6.21 | fondo.izq 0.771 | 0.8280 → 0.8280 | 0.8376 → 0.8376 |
| e-o5 | +0 | 0.7041 → 0.7042 | -0.454 → -0.453 | 26.02 → 26.02 % | 10.50 → 10.41 | fondo.der 0.423 | 0.6758 → 0.6759 | 0.6699 → 0.6700 |
| e-o6 | +1 | 0.6203 → 0.6204 | -0.307 → -0.306 | 34.23 → 34.23 % | 26.59 → 26.51 | suelo.centro 0.438 | 0.6067 → 0.6069 | 0.6038 → 0.6040 |
| e-o7 | -2 | 0.4254 → 0.4254 | -0.242 → -0.242 | 60.92 → 60.92 % | 62.24 → 62.24 | suelo.izq 0.331 | 0.4232 → 0.4232 | 0.4227 → 0.4227 |
| e-p1 | +0 | 0.9980 → 0.9980 | 0.870 → 0.870 | 0.00 → 0.00 % | 0.51 → 0.51 | suelo.der 0.995 | 0.9499 → 0.9499 | 0.9609 → 0.9609 |
| e-p2 | +0 | 0.9980 → 0.9980 | 0.884 → 0.884 | 0.00 → 0.00 % | 0.52 → 0.52 | suelo.centro 0.997 | 0.9538 → 0.9538 | 0.9638 → 0.9638 |
| e-va | +0 | 0.9970 → 0.9970 | 0.260 → 0.260 | 0.12 → 0.12 % | 0.54 → 0.54 | fondo.izq 0.990 | 0.9508 → 0.9508 | 0.9660 → 0.9660 |
| e-x1 | +0 | 0.3899 → 0.3899 | -0.410 → -0.410 | 63.98 → 63.98 % | 32.58 → 32.58 | fondo.izq 0.173 | 0.3861 → 0.3861 | 0.3870 → 0.3870 |
| e-x2 | +0 | 0.9530 → 0.9530 | 0.085 → 0.085 | 0.88 → 0.88 % | 2.27 → 2.27 | fondo.izq 0.916 | 0.9301 → 0.9301 | 0.9369 → 0.9369 |
| e-x3 | +0 | 0.9976 → 0.9977 | 0.585 → 0.586 | 0.08 → 0.08 % | 0.58 → 0.48 | fondo.centro 0.995 | 0.8994 → 0.8995 | 0.9121 → 0.9121 |
| e-x4 | +0 | 0.9981 → 0.9981 | 0.628 → 0.628 | 0.01 → 0.01 % | 0.53 → 0.53 | suelo.der 0.996 | 0.9563 → 0.9563 | 0.9648 → 0.9648 |

G4NJDA (combate_g4_efectos.pad):
| estado | j* | SSIM | peor tesela | < 0,5 | dif. RGB | zona peor | 1,4708 | 2,1458 |
|---|---|---|---|---|---|---|---|---|
| g-m1 | +0 | 0.9613 → 0.9613 | -0.136 → -0.136 | 3.34 → 3.34 % | 1.42 → 1.42 | fondo.der 0.856 | 0.9411 → 0.9411 | 0.9526 → 0.9526 |
| g-o1 | +0 | 0.9958 → 0.9959 | 0.137 → 0.135 | 0.25 → 0.25 % | 1.32 → 1.17 | suelo.centro 0.979 | 0.9522 → 0.9522 | 0.9565 → 0.9565 |
| g-o2 | +0 | 0.9993 → 0.9993 | 0.928 → 0.928 | 0.00 → 0.00 % | 0.09 → 0.09 | fondo.centro 0.998 | 0.9792 → 0.9792 | 0.9864 → 0.9864 |
| g-o3 | +0 | 0.9473 → 0.9478 | 0.154 → 0.153 | 2.03 → 2.03 % | 2.60 → 2.38 | suelo.izq 0.860 | 0.9197 → 0.9206 | 0.9146 → 0.9156 |
| g-o4 | +0 | 0.8486 → 0.8486 | -0.069 → -0.069 | 15.00 → 15.00 % | 6.48 → 6.48 | fondo.der 0.699 | 0.8219 → 0.8219 | 0.8297 → 0.8297 |
| g-o5 | +0 | 0.7253 → 0.7253 | -0.525 → -0.525 | 23.56 → 23.56 % | 11.42 → 11.33 | fondo.der 0.555 | 0.6909 → 0.6910 | 0.6885 → 0.6887 |
| g-o6 | +0 | 0.8081 → 0.8081 | -0.178 → -0.178 | 20.45 → 20.45 % | 10.34 → 10.34 | fondo.der 0.605 | 0.7594 → 0.7594 | 0.7794 → 0.7794 |
| g-p1 | +0 | 0.9989 → 0.9989 | 0.925 → 0.925 | 0.00 → 0.00 % | 0.39 → 0.39 | suelo.der 0.998 | 0.9361 → 0.9361 | 0.9577 → 0.9577 |
| g-p2 | +0 | 0.9990 → 0.9990 | 0.943 → 0.943 | 0.00 → 0.00 % | 0.37 → 0.37 | suelo.izq 0.999 | 0.9368 → 0.9368 | 0.9585 → 0.9585 |
| g-x1 | -3 | 0.5880 → 0.5880 | -0.390 → -0.390 | 41.33 → 41.33 % | 13.79 → 13.79 | suelo.izq 0.253 | 0.5834 → 0.5834 | 0.5856 → 0.5856 |
| g-x2 | +0 | 0.9992 → 0.9992 | 0.960 → 0.960 | 0.00 → 0.00 % | 0.35 → 0.35 | suelo.der 0.999 | 0.9463 → 0.9463 | 0.9684 → 0.9684 |
| g-x3 | +0 | 0.9989 → 0.9989 | 0.927 → 0.928 | 0.00 → 0.00 % | 0.40 → 0.33 | suelo.izq 0.998 | 0.9168 → 0.9168 | 0.9307 → 0.9307 |

## Qué es cada diferencia (causa probada)
- **Las copias del EFB casan a escala 1.** Los estados que solo son efecto de copia (destello, corte con fondo negro, estela y desenfoque
  radial de las técnicas finales; fundido cruzado entre rondas; fundido título → menú; pausa) dan 0,992-0,999 con desfase 0, y la valla de
  la captura del usuario 0,997 (las sombras sobre la valla, iguales: son sombras proyectadas legítimas, B lo probó con el TEV).
- **Lo bajo es AZAR del juego, no imagen** (x1, o4-o7, k4-k6, g-o4-o6, g-x1, e-a, e-x2): HSD_Rand no casa tras las cargas. En el ancla 3,
  port 0xb0608b05 / Dolphin 0x251f6d17 (HSD_Rand, 0x80276EF8) y get_random 0x415ddb01 / 0xabdc9dda (0x80277030): RAM del port con
  SCON4_PAD_DUMP=6720 (x/rand_sg4/) y la línea LOCK de Dolphin (anclas.tsv); en el ancla 1, get_random aún casa (0xdac7e1c8) y HSD_Rand
  no (Dolphin lleva 125 frames más). Se ve en: la cámara de los agarres y del golpe del KO (otro ángulo: x1 0,39, g-x1 0,59; G4 d=997 del
  reconocimiento), el plano tras la explosión de la técnica final de Lee (o7: el port corta a Lee de cerca y Dolphin a un plano general, los
  dos con el mismo fundido desde la copia), las líneas de velocidad, la lluvia y las rocas (o4-o5, g-o3-o6), el polvo al pie de Naruto (e-a)
  y la estela con otra cámara (k4-k6). La imagen de esos frames (oscurecido, desenfoque radial, fundido) es la misma; lo que cambia es dónde.
- **Fase de animación en los menús** (m1 0,978 / g-m1 0,961: Sakura que entra y el «PRESS START» parpadeando; m2 0,944: retratos y nombres
  animados durante el fundido a blanco): el fundido casa; los elementos animados empezaron en otro frame respecto al ancla (cargas).
- **Arreglo de A (0005, truncar la muestra de la copia a 8 bits como Dolphin):** baja la dif. RGB de los estados que leen la copia de
  pantalla (o1 2,17 → 2,05; o3 1,20 → 0,98; k1 1,13 → 0,98; x3 0,58 → 0,48; g-o3 2,60 → 2,38; g-x3 0,40 → 0,33) y nada empeora.
- **Abierto (A): el fundido cruzado entre rondas a escala de ventana** baja más que el resto (e-x3 0,8994, g-x3 0,9168 a 1,4708, frente a
  ~0,95): port 1,4708 frente a port 1× da lo mismo (0,8999; x4 sin copia 0,9561), así que es del port escalado; no lo explica mezclar dos
  escenas (50/50 de dos estados sin copia: 0,961). En el recorte ×4 (x/crop_x3.png: port 1× | port 1,4708 | Dolphin) la capa del frame viejo
  sale a bloques de bordes duros a 1,4708 y suave a 1× y en Dolphin. 0005 no lo cambia (0,8994 → 0,8995).

## Los 28 estados de T7.15/T7.16 repetidos (frente a Dolphin manual, desfases y referencias de T7.16)
Antes (build del orquestador) = las cifras de cierre de T7.16, idénticas en los 28 a las tres escalas (est/h*__capm.tsv frente a
build/t716/c/est/fin1, a147, fin215). Después (el árbol): **nada empeora**; 24/28 iguales a escala 1, y los que cambian, a mejor en la
dif. RGB: los que leen la copia de pantalla (vuelo y entrada: a-e 0,27 → 0,22, a-v 0,27 → 0,25, c-v 0,66 → 0,63, n-e 0,45 → 0,37 con SSIM
0,9955 → 0,9957, n-v 0,32 → 0,29).

Escala 1:
| estado | j* | SSIM | peor tesela | < 0,5 | dif. RGB | zona que más cambia |
|---|---|---|---|---|---|---|
| 1 | +158 | 0.9995 → 0.9995 | 0.997 → 0.997 | 0.00 → 0.00 % | 0.35 → 0.35 | hud.izq 1.000 → 1.000 |
| 2 | +17 | 0.9994 → 0.9994 | 0.991 → 0.991 | 0.00 → 0.00 % | 0.29 → 0.29 | hud.izq 0.999 → 0.999 |
| 3 | -33 | 0.9675 → 0.9675 | -0.087 → -0.087 | 1.52 → 1.52 % | 2.55 → 2.55 | hud.izq 0.999 → 0.999 |
| 4 | +49 | 0.9355 → 0.9355 | -0.232 → -0.232 | 6.51 → 6.51 % | 2.80 → 2.80 | hud.izq 0.972 → 0.972 |
| 5 | +49 | 0.9723 → 0.9723 | -0.095 → -0.095 | 2.43 → 2.43 % | 1.33 → 1.33 | hud.izq 0.995 → 0.995 |
| 6 | +111 | 0.9989 → 0.9989 | 0.881 → 0.881 | 0.00 → 0.00 % | 0.42 → 0.42 | hud.izq 0.999 → 0.999 |
| 7 | +0 | 0.8716 → 0.8716 | -0.233 → -0.233 | 12.22 → 12.22 % | 5.75 → 5.75 | hud.izq 0.994 → 0.994 |
| 8 | +0 | 0.9133 → 0.9133 | -0.271 → -0.271 | 7.62 → 7.62 % | 2.78 → 2.78 | hud.izq 0.986 → 0.986 |
| 9 | +224 | 0.9982 → 0.9982 | 0.868 → 0.870 | 0.00 → 0.00 % | 0.62 → 0.62 | hud.izq 0.999 → 0.999 |
| 10 | +135 | 0.9986 → 0.9986 | 0.924 → 0.924 | 0.00 → 0.00 % | 0.69 → 0.69 | hud.izq 0.998 → 0.998 |
| a-e | +0 | 0.9990 → 0.9991 | 0.945 → 0.945 | 0.00 → 0.00 % | 0.27 → 0.22 | fondo.izq 0.999 → 0.999 |
| a-g | +0 | 0.9987 → 0.9987 | 0.805 → 0.805 | 0.00 → 0.00 % | 0.31 → 0.31 | hud.izq 1.000 → 1.000 |
| a-q | +0 | 0.9985 → 0.9985 | 0.837 → 0.837 | 0.01 → 0.01 % | 0.32 → 0.32 | hud.izq 1.000 → 1.000 |
| a-r | +0 | 0.9988 → 0.9988 | 0.896 → 0.896 | 0.00 → 0.00 % | 0.31 → 0.31 | hud.izq 1.000 → 1.000 |
| a-v | +0 | 0.9989 → 0.9990 | 0.925 → 0.925 | 0.00 → 0.00 % | 0.27 → 0.25 | hud.centro 0.999 → 0.999 |
| a-w | +0 | 0.9987 → 0.9987 | 0.895 → 0.895 | 0.00 → 0.00 % | 0.32 → 0.32 | hud.izq 1.000 → 1.000 |
| c-e | +0 | 0.9969 → 0.9969 | 0.086 → 0.086 | 0.11 → 0.11 % | 0.56 → 0.56 | hud.izq 0.998 → 0.998 |
| c-g | +0 | 0.9911 → 0.9911 | -0.010 → -0.010 | 0.74 → 0.74 % | 1.43 → 1.43 | hud.izq 0.999 → 0.999 |
| c-q | +0 | 0.9980 → 0.9980 | 0.858 → 0.858 | 0.00 → 0.00 % | 0.52 → 0.52 | hud.izq 0.999 → 0.999 |
| c-r | +0 | 0.9979 → 0.9979 | 0.909 → 0.909 | 0.00 → 0.00 % | 0.54 → 0.54 | hud.izq 0.999 → 0.999 |
| c-v | +0 | 0.9951 → 0.9952 | 0.662 → 0.662 | 0.07 → 0.07 % | 0.66 → 0.63 | suelo.centro 0.997 → 0.997 |
| c-w | +0 | 0.9976 → 0.9976 | 0.653 → 0.653 | 0.02 → 0.02 % | 0.49 → 0.49 | hud.izq 0.999 → 0.999 |
| n-e | +0 | 0.9955 → 0.9957 | 0.063 → 0.063 | 0.32 → 0.32 % | 0.45 → 0.37 | hud.der 0.999 → 0.999 |
| n-g | +0 | 0.9970 → 0.9970 | 0.171 → 0.171 | 0.14 → 0.14 % | 0.35 → 0.35 | hud.izq 1.000 → 1.000 |
| n-q | +0 | 0.9984 → 0.9984 | 0.826 → 0.826 | 0.00 → 0.00 % | 0.30 → 0.30 | hud.izq 1.000 → 1.000 |
| n-r | +0 | 0.9985 → 0.9985 | 0.870 → 0.870 | 0.00 → 0.00 % | 0.30 → 0.30 | hud.izq 1.000 → 1.000 |
| n-v | +0 | 0.9978 → 0.9978 | 0.104 → 0.105 | 0.11 → 0.11 % | 0.32 → 0.29 | hud.izq 0.999 → 0.999 |
| n-w | +0 | 0.9982 → 0.9982 | 0.780 → 0.780 | 0.01 → 0.01 % | 0.31 → 0.31 | hud.izq 0.999 → 0.999 |

Escala de ventana:
| estado | 1,4708 antes → después | 2,1458 antes → después |
|---|---|---|
| 1 | 0.9892 → 0.9892 | 0.9950 → 0.9950 |
| 2 | 0.9817 → 0.9817 | 0.9910 → 0.9910 |
| 3 | 0.9449 → 0.9449 | 0.9577 → 0.9577 |
| 4 | 0.9139 → 0.9139 | 0.9258 → 0.9258 |
| 5 | 0.9493 → 0.9493 | 0.9624 → 0.9624 |
| 6 | 0.9210 → 0.9210 | 0.9504 → 0.9504 |
| 7 | 0.8342 → 0.8342 | 0.8487 → 0.8487 |
| 8 | 0.8878 → 0.8878 | 0.8985 → 0.8985 |
| 9 | 0.8995 → 0.8995 | 0.9332 → 0.9332 |
| 10 | 0.9103 → 0.9103 | 0.9406 → 0.9406 |
| a-e | 0.9183 → 0.9183 | 0.9289 → 0.9290 |
| a-g | 0.9394 → 0.9394 | 0.9546 → 0.9546 |
| a-q | 0.9355 → 0.9355 | 0.9523 → 0.9523 |
| a-r | 0.9389 → 0.9389 | 0.9543 → 0.9543 |
| a-v | 0.9483 → 0.9483 | 0.9613 → 0.9613 |
| a-w | 0.9359 → 0.9359 | 0.9538 → 0.9538 |
| c-e | 0.9396 → 0.9396 | 0.9567 → 0.9567 |
| c-g | 0.9431 → 0.9431 | 0.9534 → 0.9534 |
| c-q | 0.9438 → 0.9437 | 0.9571 → 0.9571 |
| c-r | 0.9458 → 0.9458 | 0.9579 → 0.9579 |
| c-v | 0.9366 → 0.9366 | 0.9507 → 0.9507 |
| c-w | 0.9507 → 0.9506 | 0.9642 → 0.9642 |
| n-e | 0.9272 → 0.9273 | 0.9384 → 0.9385 |
| n-g | 0.9398 → 0.9398 | 0.9613 → 0.9613 |
| n-q | 0.9412 → 0.9412 | 0.9642 → 0.9642 |
| n-r | 0.9394 → 0.9394 | 0.9613 → 0.9613 |
| n-v | 0.9584 → 0.9584 | 0.9700 → 0.9700 |
| n-w | 0.9398 → 0.9398 | 0.9629 → 0.9629 |

## Validación
- **Nada del juego cambia por la imagen:** columnas 6 y 7 de SCON4_PAD_LOG iguales antes/después a 1 y 2,1458 y entre escalas en los dos
  guiones de efectos (14 296 y 10 596 frames) y en los 9 guiones de los 28 estados (cerezos/agua/noche 9996, entreno 5596, 2p 3996, 4p 12 596,
  ita 3796, títulos 596).
- **Determinismo:** port, dos ejecuciones con las mismas col. 6 y 7; Dolphin, dos ejecuciones (una de cada 20 imágenes y la de las
  referencias) con anclas.tsv idéntico y las líneas LOCK idénticas (16 080 y 17 037 frames).
- Capturas de la build final de A (build/t717/a/linux-gcc-ventana) = las de la build del árbol de C, byte a byte (120 de 120, SG4 a escala 1).
- ctest del preset linux-gcc-ventana con el árbol: 68/68. tools/pad/test_padgen.py: bien (81 guiones).

## Sesión del usuario (órdenes)
Todo desde `~/Projects/scon4-decomp`, con `build/t717/c/sesion.sh MODO [BIN]` (BIN por defecto el del orquestador; tras integrar A, el mismo).
Salida en `build/t717/sesion/HHMM_<modo>/`. Atajos del port solo de teclado (`build/t716/orq/mandos_sesion.ini`).
1. **Ver los efectos con ventana** (sin mando; lo que solo se ve en directo y a escala de ventana):
   `build/t717/c/sesion.sh ver-sg4` (≈ 4 min) y `build/t717/c/sesion.sh ver-g4` (≈ 3 min). Mirar: el aura de Naruto (4X)
   y su estela, el corte negro y el desenfoque radial de las técnicas finales, la valla con Lee y Naruto pegados (¿manchas «raras»?),
   el fundido cruzado entre rondas (lo que más baja a escala de ventana: ¿se ve granulado o «a cuadros»?), «Point!» / «一本!» y la pausa.
2. **Jugar** Lee contra Naruto con DOS mandos (P1 el 8BitDo, P2 el Qanba): `build/t717/c/sesion.sh jugar-sg4` (o `jugar-g4`). No tocar los
   mandos hasta el vuelo de cámara. Qué probar: (a) la **sustitución** (kawarimi): ¿con qué botón y cuándo? (aquí no ha salido con Z, L, R,
   X, Y ni L+R al recibir un golpe en el suelo; el código apunta a «en el aire tras un golpe», con 1/4 de chakra); (b) Naruto con el aura roja
   pegado a la valla (el encuadre de la captura), (c) la técnica final de los dos y un KO, (d) la pausa (START mantenido).
3. **Llevar la partida a Dolphin**: las órdenes del §3 de docs/verify/combate.md con `G=sesion_sg4_efectos` (o `sesion_g4_efectos`) y
   `S=` la carpeta de la sesión. Recordar que el azar (HSD_Rand) no casa tras las cargas: cámaras de agarre/KO y partículas distintas.

---

# Censo de las copias del EFB (T7.17, A)

## Método
- **Estático:** en todo el C y el asm del juego y de HSD solo hay **dos sitios con GXCopyTex**: `scr_copy` de
  src/game/code_800854d0.c (fn_80085B2C, órdenes 6/7/8/0xA) y HSD_ShadowStartRender/… de src/sysdolphin/baselib/shadow2.c.
  Más la copia a pantalla de HSD_VICopyEFB2XFBPtr (src/game/video.c), que pone antes el filtro y la gamma de TODAS las copias.
- **Dinámico:** gxtrad compilado con `-DGXTRAD_CENSO` (apagado en todos los presets) y `SCON4_GXTRAD_CENSO=F`: cada BP 0x52
  con sus registros (0x49/0x4A/0x4B/0x4D/0x4E, PE 0x43, filtro 0x53/0x54, AA 0x01, borrado 0x4F-0x51) y cada dibujo que lee un
  destino de copia (etapa del TEV, indirecta o Z; texgen; IND_CMD). Los **75 escenarios** de T5.80 con la ventana oculta
  (build/t717/a/censo.sh; salida en censo/*.censo; resumen con py/censo_resumen.py en censo_resumen.txt): **1 099 074 frames**.
  sg4_modo_3mc_score sale con rc 139 como en T5.80 (sin censo: muere antes del atexit).

## Las copias (75 escenarios)
| tipo | BP 0x52 | origen → destino | formato | borra | dónde | cuántas |
|---|---|---|---|---|---|---|
| **XFB** (GXCopyDisp) | 0x004803 | 640×480 → XFB, escala vertical 1,0 | — | sí (negro, Z 0xFFFFFF) | 74 esc., cada frame | 1 099 074 |
| **pantalla a textura** (scr_copy) | 0x010243 | 640×480 → 320×240 con la caja de 2×2 (mipmap) | RGB565 | no | 74 esc., casi cada frame, destino fijo 0x010B1D80 | 1 043 241 |
| **sombra de HSD** | 0x010803 | 256×256 → 256×256 | R4 (leída como I4) | sí | 41 esc. (combate), 88 destinos (uno por luchador) | 529 062 |

En TODAS: formato de píxel del EFB RGB8_Z24 (PE 0), clamp arriba y abajo, gamma 1,0, sin antialias (muestras 0x666666) y el filtro
vertical **antiparpadeo 8,8,10,12,10,8,8 (suma 64)** que deja HSD_VICopyEFB2XFBPtr (vi.vf = 1). Ninguna copia de Z, de intensidad,
RGBA8, RGB5A3 ni con otro formato del EFB; ningún GXSetZTexture ni textura indirecta.

## Quién las lee
| lectura | mode0 | texgen | dónde | qué es |
|---|---|---|---|---|
| sombra R4 como **I4 256×256**, mag NEAR / min LINEAR, CLAMP | 0x000180 | 0x006: STQ desde la posición (proyectada) | 41 esc., 47,3 M dibujos; 1-3 sombras por dibujo (genmode 0x4413/0x4814/0x4C15/0x5016) | sombras de los luchadores sobre suelo, valla, muros |
| pantalla RGB565 320×240 NEAR/NEAR | 0x200100 | 0x282: STQ desde tex0 | 74 esc., 57 480 | pantalla de carga congelada (読み込み中) |
| pantalla, LIN_MIP_LIN (max_lod 0) | 0x0001D0 | 0x282 | 43 esc., 2,4 M | estela del vuelo de cámara / entrada al combate, aura de Naruto (4X) |
| pantalla, LINEAR | 0x000090 | 0x280: ST desde tex0 | 18 esc., 2,6 M | anillos, discos y cuerdas de refracción (fn_8014DC18, fn_8014F6F8, fn_8014A394, fn_80155530) |
| pantalla, LINEAR en el mapa 1 | 0x000090 | 0x300: ST desde tex1 | 3 esc., 2 901 | la misma refracción con textura de efecto en el mapa 0 (variante 0x800 \| 0x01000000) |

Todas por una etapa del TEV con el puntero exacto del destino (desplazamiento 0). Los 3 «solapes parciales» que da el censo
(sg4_modo_1p_tiempo +0x5280, sg4_modo_historia +0x420/−0x7C00) son **falsos**: destinos de sombra de una ronda anterior cuyo
montón se reutilizó; el mismo dibujo casa con desplazamiento 0 con el destino nuevo (mismas cuentas, mismos frames).

## Frente a Dolphin (mismo .dff: dffcopias/dffview --entero frente al FIFO Player 2606, OGL, FastTextureSampling=False)
| caso (.dff) | qué lee | SSIM (antes = aurora 0001-0004 → después = +0005) | dif. RGB |
|---|---|---|---|
| vs_60 (vscom 60-75) | pantalla de carga congelada (NEAR) | 0,9999-1,0000 | 0,03-0,04 |
| vsn_2785 (vscom 2785-2840) | estela LIN_MIP_LIN | 0,9986-0,9988 = | 0,52-0,56 → 0,50-0,54 |
| kt_2176 (chr_ent_kan_tem 2176-2190) | anillo de refracción LINEAR (realimentado) | 0,9988-0,9997 = | 0,03-0,22 = |
| ro_3908 (sg4_modo_reglas_opciones 3908-3925) | refracción con tex1 (texgen 0x300) | 0,9973-0,9985 = | 0,44-0,52 → 0,44-0,52 |
| cer_4300 (T7.16) | sombras | md5 iguales antes/después | — |
Contenido de la copia: sombras R4 iguales a Dolphin salvo 1 píxel de borde de la silueta (rasterizado); pantalla RGB565: Dolphin = caja
2×2 truncada de su frame (0/76 800 distintos); aurora antes 5 340 (7 %), después 0. A 1,4708 y 2,1458: sin cuña (negros 1,01-1,20 %
frente a Dolphin 1,22-1,32 %).

## Encargo extra: el fundido cruzado entre rondas a escala de ventana (parche 0006)
Lee la copia de pantalla congelada (320×240 con la caja, la del KO) con NEAR (mode0 0x200100, texgen 0x282, mezcla), como la pantalla de
carga: en la consola, bloques de 2×2 píxeles lógicos. aurora copiaba a K·320×240 → bloques de 2/K píxeles lógicos. 0006: las copias con
mipmap van a su tamaño lógico con la media de la huella de cada texel. Escala 1: md5 iguales (14/14 en el fundido, copias iguales).
| caso | 1,4708 antes → después | 2,1458 antes → después |
|---|---|---|
| e-x3 (.dff, copia 12371) | 0,9000 → 0,9690 | 0,9127 → 0,9756 |
| e-x3 en directo frente al juego real en Dolphin (referencia de C) | 0,8995 → 0,9683 (dif. 4,10 → 1,86) | — |
| g-x3 (.dff, copia 8441) | 0,9168 → 0,9609 | 0,9307 → 0,9731 |
| pantalla de carga (vs_60) | 0,9790 → 0,9984 | 0,9803 → 0,9986 |
| estela, refracción (vsn, kt, ro) | iguales o +0,001 | iguales o +0,001 |

## Con los parches 0006 y 0007 (revisor R; C midió solo con el 0005)

Antes = cierre de T7.16 (aurora 0001-0004); después = 0001-0006 (el 0007 con «consola» da lo mismo). Frente a Dolphin manual 1×.
A escala 1 nada cambia (180/180 capturas iguales al 0005).

| conjunto | 1,4708 | 2,1458 |
|---|---|---|
| 36 estados de efectos | e-x3 (fundido entre rondas) 0,8994 → **0,9683**; g-x3 0,9168 → **0,9609**; e-o1 0,9457 → 0,9554; e-o3 0,9702 → 0,9765; e-k1 0,9522 → 0,9626; g-o3 0,9197 → 0,9334; el resto igual | e-x3 0,9121 → **0,9748**; g-x3 0,9307 → 0,9731; e-o3 0,9730 → 0,9855; g-o1 0,9565 → 0,9755 |
| 28 estados de T7.15/T7.16 | a-e 0,9183 → **0,9671**, n-e 0,9272 → **0,9701**, n-v 0,9584 → 0,9665; 19/28 iguales | a-e 0,9289 → 0,9760, n-e 0,9384 → 0,9786; 22/28 iguales |
| pantalla de carga congelada | 0,9789 → **0,9984** | 0,9802 → 0,9986 |

Sin cuña negra (exceso de negro del port ≤ 0,07 puntos, salvo e-o7: cámara al azar).

**Las dos opciones del 0007** (`SCON4_VENTANA_COPIAS`), fundido e-x3, captura nativa:

| | consola | interna |
|---|---|---|
| 3× frente a Dolphin a 3× (Scaled EFB Copy) | 0,8980 | **0,9870** |
| 1,4708 frente a Dolphin 1× | **0,9690** | 0,9048 |
| 2,1458 frente a Dolphin 1× | **0,9756** | 0,9164 |

«consola» se parece a la consola a 1× (bloques de 2×2 píxeles lógicos al ampliar la copia de 320×240 con NEAR); «interna», a Dolphin
a resolución alta. **Por defecto «interna»** (`aurora_comun.cpp`), elegida por el usuario.

## Sesión con el usuario (06/11/26, 13:35-17:30)

Con ventana, MangoHUD en la franja izquierda (`build/t717/orq/mangohud_sesion.conf`) y `build/t717/c/sesion.sh ver-sg4|jugar-sg4`.
- **Los efectos:** «se ve bien, sin errores» (aura de Naruto, técnicas finales, valla con sus sombras, KO, pausa).
- **Los rótulos «Point!»** «muy pixelados»: **fiel**. Es un quad con una textura C8 de 110×62, ampliación LINEAR, que la consola ya
  amplía ×3,8; a 2,1458 cada texel son ~8 píxeles del host y se ve la escalera de la interpolación. Port 2× y 3× frente a Dolphin a
  resolución interna 2 y 3: SSIM del rótulo 0,9974 y 0,9956 (build/t717/a/point/point_lado_a_lado.png). Suavizarlo sería un realce.
- **Los modelos pixelados en las transiciones:** era el 0006 (copias a su tamaño lógico). Opción en el 0007; con «interna»: «queda muy
  bien, se disimula mejor el modelo pixelado» → por defecto.
- **El filtro antiparpadeo** (`SCON4_VENTANA_ANTIPARPADEO=1`, parche 0008): probado; «no me gusta mucho, me marea un poco» → apagado por
  defecto (como Dolphin por defecto). Encendido casa con Dolphin `DisableCopyFilter=False` (SSIM 0,997-0,999).
- **Mandos nuevos:** Steam Controller (28de:1302; SDL lo abre por HIDAPI y descarta el mando virtual de Steam, 28de:11ff) y Xbox Wireless
  Controller Pulse Red (045e:0b12, «xboxone»; sticks en reposo hasta el 4,2 %: zona muerta 7 %). Perfiles en el mandos.ini del usuario con
  la distribución del 8BitDo. Con Steam abierto, su configuración de escritorio puede colar ratón y teclas en la ventana.
- **La sustitución (kawarimi)** no salió: queda por encontrar su entrada.
