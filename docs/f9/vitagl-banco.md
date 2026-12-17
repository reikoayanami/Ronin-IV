<!-- RKO (04/12/26 23:43) — T9.13b-2a (orq): gxgl sobre vitaGL en la PSTV; la puerta de SSIM con los 223 frames 1v1 no pasa (8 frames de personajes) -->
<!-- RKO (05/12/26 20:59) — T9.13b-2a2 (orq): § 8 añadido, la puerta pasa sobre vitaGL -->
# F9 · gxgl sobre vitaGL en el aparato (T9.13b-2a)

Hecho el 04/12/26 con el usuario y su **PSTV** (banco principal desde T9.13a). Orquestador + A (gxgl sobre vitaGL, pase R del banco), B (juicio en el
aparato y pase S de los sombreadores) y revisor R; semáforo 10; `build/t913b2/`. T9.13b-2 partido en dos por el usuario: **2a** = el render en el
banco en un hilo (este tramo) y **2b** = sceGxm, render en su núcleo y contratos de `gxcola`. Decisiones del usuario: vitaGL primero; puerta = **SSIM
como T9.10c** (personajes ≥ 0,98, escenario ≥ 0,96) sobre los **223 frames 1v1** (55 escenas de T9.10c) leídos en la PSTV; el coste se mide y no
decide; si a las 5 h no pasa, cerrar y explicar. Informes: `build/t913b2/orq/informe_{a,b,r}.md`. Datos del juego: nunca al repo.

## 1. Resultado
- **gxgl pinta en la PSTV sobre vitaGL** (el de VitaSDK tal cual, md5 75260450…; no hizo falta compilar otro) con el CG de gxsomb, la caché GXP y
  gxtex, y la imagen se lee: vscom frente a gxgl del PC **SSIM 0,9983 / 0,9974**, |RGB| medio 0,43-0,46.
- **La puerta NO PASA** (`build/t913b2/b/juicio/pstv_todo/tabla.txt`): 209 de 223 frames leídos; **escenario 209/209** ≥ 0,96 (media 0,9954,
  mín 0,9808); **personajes 201/209** ≥ 0,98 (media 0,9904, mín 0,9581). Faltan 14 frames: 5 escenas tiran la app en el primer frame.
  - Los 8 bajo 0,98: chr_vs_sin_kib f1-3 (0,9754 / 0,9581 / 0,9706), sg4_modo_1p_score f1-3 (≈ 0,978), chr_vs_loc_gai f3 y modo_1p_tiempo f2 (0,9795).
    **Frente a gxgl del PC caen igual** (sin_kib 0,9606): es la PSTV frente al PC, no la referencia. Mapas: personajes pequeños en plano lejano,
    diferencia en el contorno de la silueta, líneas finas en las juntas de triángulos del suelo y una franja en el horizonte. El color no
    (máx 1,99, 0 avisos): rasterizado / precisión en GXM.
  - Las 5 que se caen (siempre, en el 1.er gxgl_frame, y la consola sigue viva): t717_b_antiparpadeo ×2, t910c_b_d75_sg4_modo_1p_tiempo,
    sg4_modo_3mc_tiempo, sg4_modo_historia_capitulo y sg4_modo_reglas_opciones (los dos t717 con el arreglo de lotes vacíos, que no era).
- Coste (PSTV, vscom, un hilo, con la caché GXP, p50 / p95 ms): frame 40,6 / 54,0 · gxpaq 28,5 · gxtex 2,1 · gl 12,2 · **GPU (glFinish tras el
  swap) 58 / 62** · pared 123. Sin caché: 44 compilaciones de ≈ 450 ms. Memoria: 80 → 11 MiB; montón de newlib 112 MiB con vitaGL.

## 2. La cadena de causas (11 entregas de A, cada una medida en la PSTV)
1. `glPixelStorei` daba GL_INVALID_ENUM en vitaGL (leer y subir texturas): en la Vita no se llama.
2. **swap=0 cuelga la consola**: vitaGL solo libera sus búferes temporales al presentar (pool RAM a 0 en f42). Se rechaza. **ids=1 también agota
   RAM y VRAM** (f29): sin explicar, fuera.
3. libshacccg **quita los atributos que el sombreador no usa** (a_nrm) y deja huecos en las posiciones: programa nuevo con los mismos sombreadores
   y las posiciones seguidas antes de su único enlace. **Reenlazar el mismo programa colgaba la app.** No era la causa de la imagen; se queda.
4. **CAUSA PRINCIPAL: vitaGL lee los arrays del cliente al cerrar la escena (en el swap), no en glDrawElements.** El volcado (vértices, índices y
   uniformes con FNV) era igual al del PC lote a lote, y cada uno de los 22 programas reales pintaba bien solo: el fallo estaba entre dibujos. Con
   **VBO/IBO por lote (glBufferData, que vitaGL copia; `modo=1`, por defecto)** la imagen sale; la GPU baja de 176 a 58 ms.
5. `glReadPixels` de vitaGL no respeta la «y» de origen: `gxgl_leer` lee el FBO entero (640×528) y se queda con las 480 filas de arriba.
6. Las .dff de 34 MiB no cabían (el lector crece a saltos dobles): montón 112 MiB y pool circular de vitaGL 16 MiB.
Pistas que no eran: posiciones de uniforme como direcciones (UOK: «ausente» es solo −1; se queda), la paleta en un búfer estático (`modo=2`).

## 3. B: el juicio y los sombreadores
- Arnés `build/t913b2/b/juicio/juicio.sh` (lee los .efb de la PSTV; SSIM por zonas frente a aurora de T9.10c y frente a gxgl del PC; diagnóstico de
  COLOR aparte): en el PC haciendo de PSTV da lo de T9.10c (223/223). Mutantes: 5/7 los tumba la SSIM; **BGRA y personajes ×0,94 pasan la SSIM**
  (luma): los caza el COLOR (no es la puerta; decisión pendiente del usuario).
- **Pase S**: los 195 programas de `claves_precalentar.tsv` **compilan y enlazan en la PSTV, 0 fallos**; ≈ 1,76 s por par (×6 la estimación de
  T9.2): precalentar en frío ≈ 6 min el corpus, ≈ 30 s una escena de 16 programas; cargar de la caché en otro proceso 3,96 s y 0 compilaciones.
- **Límites del CG en GXM, medidos**: vértice hasta 223 vec4 de uniformes (cabe: sin UBO ni el bit de 31), fragmento 17 vec4 (cabe), varyings ≤ 6,
  5 muestreadores, 7 atributos.

## 4. Revisor R
El objeto de gxgl.c del PC es idéntico antes y después (comprobado por R y por A). Riesgo medio: las copias del EFB/XFB nunca se han probado en el
aparato (el pase R va sin copias). `gxgl_leer` en la Vita escribe w × 528 filas (el contrato de gxgl.h dice w × h). Fugas acotadas por programa
(el programa con hueco y vs/fs no se borran en la Vita). Para los 8 frames, tres causas plausibles en el código, sin probar: la z de la niebla por
varying × 2^23 (franja del horizonte), empates de Z en el contorno (formato de Z de vitaGL sin mirar; el PC usa D24) y el centro de píxel 1/12 /
precisión subpíxel / regla de relleno de GXM (las autopruebas tienen los bordes en píxel entero).

## 5. Pruebas del cierre
PC sin cambios (todo bajo `__vita__`, salvo el volcado con `GXGL_VOLCADO`): ctest 135/135 y 158/158, lockstep 75 IGUAL (sin0/sin/nulo y
diferido), check.sh OK, vídeos iguales, redes, banco de sombreadores, gxgl_red y envoltorios: `build/t913b2/orq/cierre.out`.

## 6. Para el usuario (decisiones abiertas)
- La puerta no pasa por **8 frames de personajes** (rasterizado de GXM frente al PC) y **14 frames sin leer** (5 escenas que tiran la app):
  ¿seguir buscando en 2a (las tres pruebas de R) o pasar a 2b (sceGxm directo, donde el rasterizado y la z se controlan) y repetir allí la puerta?
- ¿El COLOR entra en la puerta? (la SSIM de luma deja pasar un BGRA).
- Compilar CG en frío ≈ 1,8 s por programa: ¿pantalla «preparando», precalentar al instalar o caché distribuida?
- Si el port se queda con vitaGL, **siempre con VBO** (con arrays del cliente no sirve con datos que cambian dentro de la escena).

## 7. Incidencias
- La PSTV se colgó entera 3 veces (entregas 1 y 2 de A: ids=1 y swap=0; el usuario la reinició) y la app se cayó en 5 escenas: el orquestador
  corrió el final escena a escena con tope de tiempo (`build/t913b2/orq/una_a_una.sh`).
- Reglas: A editó una vez el CMakeLists compartido con python; B lanzó dos procesos en segundo plano con formas prohibidas (`( … & )`, `cd X && … &`).
- `subir.sh` decía «subidos» aunque fallara: corregido (realpath y cuenta de fallos).

<!-- RKO (05/12/26 20:59) — T9.13b-2a2 (orq): los fallos de vitaGL; la puerta pasa -->
## 8. T9.13b-2a2 (05/12/26): los fallos de vitaGL — la puerta PASA
Con la PSTV (<IP de la LAN> por cable y, tras un apagado a mitad, <IP de la LAN> por WiFi); A (vitaGL), B (oráculo en el PC y juicio) y R; semáforo
10; `build/t913b2a2/`. Decisiones del usuario del 05/12: (1) seguir buscando en vitaGL, (2) **el COLOR entra en la puerta** (`PUERTA_COLOR=1`:
|RGB| medio ≤ 2,0 en personajes y escenario), (3) compilar los CG al instalar (para 2b/T9.17, no en este tramo).

**Resultado** (`build/t913b2a2/b/juicio/pstv_final/tabla.txt`): 223/223 frames leídos; **personajes 223/223 ≥ 0,98** (media 0,9952, mín 0,9861);
**escenario 223/223 ≥ 0,96** (media 0,9971, mín 0,9816); COLOR máx 1,49 / 1,44, 0 avisos; frente a gxgl del PC mín 0,9828. Las 55 escenas tienen
los mismos lotes y dibujos por frame que 2a (o que la prueba 1b para las que caían): ningún frame cortado.

Tres causas, cada una medida en el aparato (solo bajo `__vita__`; el objeto de gxgl.c del PC es idéntico, md5 8a50b6bc…):
1. **Las 5 escenas que caían: BC1 con mips.** `glCompressedTexImage2D` de vitaGL tira la app con la BC1 32×32×6 (la traza muere en «subir textura
   22: fmt 6 32x32 niveles 6»); el censo en el PC (gdb en gxtex.c, 55 escenas) dio que solo esas escenas suben BC1 32×32×6, 32×144 y 96×96. En la
   PSTV: bc1=4 (todas a RGBA8) y bc1=2 (las que tienen mips) corren, bc1=0/1 caen. Queda `gxgl_vita_bc1 = 2` por defecto (las de un nivel siguen
   comprimidas; las de mips ocupan ×8).
2. **Los 8 frames de personajes: GXM redondea las posiciones de pantalla a 1/16 de píxel** (radeonsi 1/256). B lo emuló en el PC (BV_SNAP=16):
   reproduce la firma de la PSTV con precisión 0,93, a 1/16 ni un rasterizador perfecto pasa y a 1/32 pasan los 223. Arreglo de A,
   **supermuestreo de una muestra** (`gxgl_vita_ss`, `ss=2`): EFB a 2×, `u_proy` desplazado para que la muestra (1,1) de cada 2×2 caiga en el
   k+7/12 de la GC, LOD +1 en todos los mapas, se lee esa muestra (= rasterizar a 1× con 1/32). sin_kib 0,9581 → 0,9868. Coste sin medir: ×4 el
   relleno y ≈ 11 MB de VRAM.
3. **Un frame sin la capa 2D (dinl_vscom f27): el montón agotado.** Con ss=2 la lectura pide ≈ 4 MiB más y la .dff de 34 MiB ocupa 64 MiB (el
   lector crece a saltos dobles): gxpaq devuelve `GXPAQ_ERR_MEMORIA` (rc −100) a mitad de frame (85 de 122 lotes) y el banco no miraba el rc.
   Arreglo: la .dff se encoge a su tamaño real al abrirla (`encoge=1`, ≈ 30 MiB libres) y la traza escribe el rc de `gxgl_frame` y el montón por
   frame. Con `encoge=0` se reproduce el corte y la traza dice «gxgl_frame rc -100 (lotes 85)».

Sin explicar (no tumban la puerta): puntos blancos en el cielo de sg4_modo_1p_tiempo (escenario 0,9859; salen también con bc1=4, así que no son la
conversión). Revisor R: correcto para lo que mide la puerta (ss=2 sin copias); latentes para 2b: el blit NEAREST de K× a 1× coge la fila 0 y
`u_proy` apunta a la 1 (½ píxel en «y» al presentar el XFB así), las copias del EFB a K× también suben el LOD y guardan K² muestras, ss=3/4 sin
control de memoria; fugas menores en banco_gl. Informes: `build/t913b2a2/orq/informe_{a,r}.md` (B se paró en el apagado; su juicio lo corrió el
orquestador con su arnés).

Pruebas del cierre (`build/t913b2a2/orq/cierre.out`): ctest 135/135 y 158/158, lockstep 75 IGUAL (sin0/sin/nulo y diferido), check.sh OK, vídeos
iguales, redes (texturas, triángulos, flujo, gxtev), bancos de sombreadores, gxgl_red, copias, oráculos de 13b-1, builds de la Vita y envoltorios
LIMPIO (repetidos tras el último cambio de banco_gl).

Incidencias: `tri.json` vivía en el scratchpad y desapareció con un reinicio (la entrega 1 esperó △ hasta el tope; ahora en `orq/`); el usuario
apagó el equipo a mitad de la puerta (24/55): se reanudó con `orq/reanudar.sh` (DESDE=25); la bajada salta los ficheros que ya existen y perdió los
.efb de sin_kib con ss=4 (una carpeta por tanda).
