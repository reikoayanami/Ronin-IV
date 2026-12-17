<!-- RKO (05/11/26 23:28) — T7.15 (C): la tabla de los 10 estados (docs/f7/verificacion.md §2.6) y las 5 confirmaciones en Dolphin -->
<!-- RKO (06/11/26 07:09) — T7.15 (orquestador): pasado a docs/ con la revisión de R (pausa, SSIM de bordes, repetición con el port integrado) -->
# T7.15 · Los 10 estados con mando anclado y semilla forzada, y las confirmaciones en Dolphin

Todo con la **misma semilla** (`SCON4_SEED=0x00C0FFEE` / `tdol_anclado.sh --seed 0x00C0FFEE`), la **misma tabla anclada**
(`padgen.py --anclada` para el port, `--anclada-bin`, ANC2, para el T-DOL) y Dolphin 2606 nogui con **`--video OGL`** (decisión del
orquestador de las 22:51: Vulkan/RADV cae con SIGSEGV en `libvulkan_radeon.so+0x13fb4b`; con OGL el estado del juego es el mismo y la
imagen difiere < 0,1 %; aquí, con OGL y con Vulkan salen las mismas cifras en los 9 estados que se pudieron medir con los dos).
Port: `scon4-core` con ventana OCULTA, escala 1, capturas del EFB (`SCON4_VENTANA_CAPTURAS`/`_LOTE`); Dolphin: XFB 640×480.
Métrica: `tools/verify/ssim.py` (SSIM de Wang sobre luma BT.601, gaussiana 11×11 σ 1,5; peor tesela 8×8; % de píxeles con SSIM local
< 0,5; diferencia media RGB). **Solo se mide**: la puerta (SSIM ≥ 0,90, peor tesela ≥ 0,60, dif. ≤ 12) es de T7.18.

## Guiones (tools/pad/ssim/)
| guion | ISO | camino | anclas (port / Dolphin) | estados |
|---|---|---|---|---|
| ssim_g4_titulo.pad | G4NJDA | sin mando | 0 escena=3: 73 / 5227 | 1 |
| ssim_sg4_titulo.pad | SG4JDA | sin mando | 0 escena=3: 73 / 198 | 2 |
| ssim_g4_entreno.pad | G4NJDA | título → しゅぎょう → 1人でしゅぎょう → Ino contra el muñeco → B en la esquina → pausa | 0 escena=3: 73/5227 · 1 escena=5: 1101/6255 · 2 escena=6: 3742/8896 | 3, 7, 8 |
| ssim_g4_2p.pad | G4NJDA | 1人から4人 → 2人で対戦 (ports 2): P1 Kakashi, P2 el 32 | 0: 73/5226 · 1: 1009/6162 · 2: 3484/8637 | 4, 6 |
| ssim_sg4_ita.pad | SG4JDA | Battle Mode → 1v1 Fight (ports 2): P1 Itachi, P2 Kisame | 0: 73/198 · 1: 803/928 · 2: 3278/3403 | 5, 10 |
| ssim_sg4_4p.pad | SG4JDA | Battle Mode → 4 Player Battle (ports 4): 8, 38, 1, 37 | 0: 73/198 · 1: 971/1096 · 2: 12220/12345 | 9 |

En todos, F(k) − F(k−1) es **igual** en el port y en Dolphin: las anclas de escena se disparan al armarse (la escena ya cambió); lo que
absorbe las cargas de Dolphin son las **esperas largas** del guion, y el desfase que queda es el de las cargas DENTRO de la escena.

## Los 10 estados
«ancla k + d»: frame lógico del estado (port Lp, Dolphin Ld = F + d). Desfase j* = la imagen de Dolphin que mejor casa es la de Ld + j*
(búsqueda en ±K alrededor del centro). **Estable** = el mismo j* en los frames d−2…d+2 del port, en dos ejecuciones del port y en dos de
Dolphin (15 de 15). Cifras en j* (y, entre paréntesis, el SSIM en j = 0).

| # | versión | estado (cambio frente a §2.6) | ancla + d | Lp / Ld | desfase j* | SSIM | peor tesela | < 0,5 | dif. RGB | ¿pasaría? |
|---|---|---|---|---|---|---:|---:|---:|---:|---|
| 1 | G4NJDA | **entrada del título** (el logotipo de Eighting es vídeo h4m, F8: el port no lo tiene) | 0 escena=3 + 76 | 149 / 5303 | **+158** estable | 0,9982 (0,29) | 0,985 | 0,00 % | 1,10 | sí |
| 2 | SG4JDA | título quieto (en +400, no en +120: Dolphin carga el título dentro de la escena 3) | 0 escena=3 + 400 | 473 / 598 | +13…+19 (quieta; parpadeo del rayo) | 0,9958 (0,991) | 0,975 | 0,00 % | 1,70 | sí |
| 3 | G4NJDA | menú principal, cursor en しゅぎょう | 0 escena=3 + 765 | 838 / 5992 | −30…−37 **no estable** (Sakura habla en bucle) | 0,9650 (0,949) | −0,063 | 1,38 % | 3,67 | no (tesela) |
| 4 | G4NJDA | selección con los dos cursores (Kakashi y el 32, sin confirmar) | 1 escena=5 + 534 | 1543 / 6696 | **+49** estable | 0,9309 (0,83) | −0,221 | 6,52 % | 4,29 | no (tesela) |
| 5 | SG4JDA | selección de 39 casillas (Itachi y Kisame, sin confirmar) | 1 escena=5 + 534 | 1337 / 1462 | **+49** estable | 0,9675 (0,86) | −0,112 | 2,41 % | 2,93 | no (tesela) |
| 6 | G4NJDA | presentación del escenario (三竦み), los dos luchadores, antes de su entrada | 2 escena=6 + 235 | 3719 / 8872 | **+111** estable | 0,9693 (0,22) | 0,489 | 0,15 % | 1,53 | no (tesela) |
| 7 | G4NJDA | entreno: el B de Ino conectando (frame exacto) | 2 escena=6 + 1213 | 4955 / 10109 | **0** estable | 0,8550 | −0,229 | 12,55 % | 6,73 | no |
| 8 | G4NJDA | entreno con la pausa abierta (START + 30) | 2 escena=6 + 1476 | 5218 / 10372 | 0 (quieta: las 61 j empatan) | 0,9032 | −0,246 | 7,86 % | 3,81 | no (tesela) |
| 9 | SG4JDA | 4 Player Battle: los cuatro en el escenario (vuelo de cámara) | 2 escena=6 + 289 | 12509 / 12634 | **+224** estable | 0,9557 (0,20) | 0,222 | 0,79 % | 2,19 | no (tesela) |
| 10 | SG4JDA | Itachi contra Kisame en el escenario (vuelo de cámara, antes de su entrada) | 2 escena=6 + 241 | 3519 / 3644 | **+135** estable | 0,9600 (0,23) | 0,404 | 0,54 % | 2,12 | no (tesela) |

- **Desfases**: +49 en las dos selecciones (la pantalla de selección de Dolphin arranca 49 frames después del cambio de escena: carga
  retratos); +111/+135/+224 en los combates (carga de escenario y personajes antes del vuelo de cámara: 対戦 más largo en Dolphin); +158
  en el título de G4NJDA (el destello blanco dura más: carga del título); 0 en el entrenamiento (las acciones van 900 frames después
  del ancla: los dos ya están libres). Para el entrenamiento valdría también `ancla mem=0x80243A20,1` (contrato v2; solo en el primer
  combate desde el arranque).
- **Lo que se ve distinto** (en j*): 7, falta en el port la nube de polvo bajo el pie de Naruto (efecto que no sale) y el destello del
  golpe difiere; 3, la boca y el parpadeo de Sakura (animación en bucle, desfasada); 4 y 5, los marcos y el brillo de los retratos;
  2/1, bordes del texto; 6/9/10, el agua y la hierba (filtrado/LOD de aurora, T7.16). En 6 (no es un estado, es de después), la entrada
  de Kakashi en Dolphin saca el libro (Icha Icha) y en el port no: o es una variante al azar (HSD_Rand ya llega distinta tras las
  cargas, B) o falta un modelo: mirarlo en T7.16.
  <!-- RKO (06/11/26 10:41) — T7.16 --> **Resuelto en T7.16** (docs/verify/combate.md, docs/f7/imagen.md §18): el polvo del 7 y el libro de
  Kakashi son **azar** (con el azar de Dolphin escrito en el port con gdb, salen igual: SSIM 0,999); el 7 bajo es **fase** (con
  `ancla mem=0x80243A20,1` tras escena=6, el golpe de Ino da 0,997); el agua, la hierba y los bordes eran el centro de píxel y el
  filtrado de aurora (parches 0003 y 0004): 6/9/10 pasan a 0,998-0,999. Desde T7.16 las referencias de imagen van con Dolphin manual
  (`-C Graphics.Hacks.FastTextureSampling=False`); regenerar las de estos 10 en T7.18.
  <!-- RKO (06/11/26 23:02) — T7.18 --> **Rehechos en T7.18** con Dolphin manual (dos ejecuciones de cada lado, deterministas): desfases iguales,
  salvo el 2 (imagen quieta con empates: +16) y el 3 (sin desfase estable: −33). **7 y 8 arreglados** con
  `tools/pad/ssim/ssim_g4_entreno_libres.pad` (ancla `mem=0x80243A20,1`, desfase 0 estable 15/15): 0,8676 → **0,9976** y 0,9111 →
  **0,9985**. Ahora forman parte de la puerta de imagen (tools/verify/estados.tsv, docs/verify/puerta.md).
- **La peor tesela es negativa en casi todos**: con imágenes casi iguales (SSIM 0,93-0,97) basta un borde de texto o un brillo de 8×8
  desplazado. Los umbrales de §2.5 (peor tesela ≥ 0,60) se calibraron con defectos simulados sobre un frame de vídeo: hay que
  recalibrarlos en T7.18 con estos pares (est/<n>/port.png y dolphin.png) antes de usarlos como puerta.

### Determinismo (los 6 guiones de estados)
| guion | port: SCON4_PAD_LOG (col. 6 y 7) en dos ejecuciones | Dolphin: PNG (píxeles) en dos ejecuciones | Dolphin: anclas.tsv y LOCK/XFB por frame |
|---|---|---|---|
| ssim_g4_titulo | idéntico (596 frames) | 54/54 | idénticos (11 684 líneas comunes) |
| ssim_sg4_titulo | idéntico (596) | 63/63 | idénticos (2 141) |
| ssim_g4_entreno | idéntico (5 596) | 245/245 | idénticos (22 089) |
| ssim_g4_2p | idéntico (3 996) | 174/174 | idénticos (18 881) |
| ssim_sg4_ita | idéntico (3 796) | 173/173 | idénticos (8 315) |
| ssim_sg4_4p | idéntico (12 596) | 64/64 | idénticos (26 514) |

(«líneas comunes»: la cola del log depende del momento en que se para Dolphin.)

## Las 5 confirmaciones en Dolphin (OGL; imágenes en build/t715/c/conf/)
| confirmación | guion | qué se ve en el port | qué se ve en Dolphin | veredicto |
|---|---|---|---|---|
| pausa del entrenamiento con START «mantenido» (T7.14) | conf_pausa_g4.pad, conf_pausa_sg4.pad (y la variante de R, build/t715/rev/pausa/conf_pausa_r.pad) | un toque de 2 frames abre la pausa (+3); un START que empieza ~5 frames después de cerrarla con A se pierde, **y mantenerlo 200 frames tampoco la abre**; un toque 120 frames después de cerrar, sí | **lo mismo, en los mismos frames** (G4NJDA y SCON4 1P Practice) | **igual en Dolphin: es del juego.** START actúa por flanco, con una ventana muerta justo después de cerrar la pausa; mantenerlo no la abre en ningún lado. Lo que vio el usuario en T7.14 («se abre al mantener un segundo») no lo reproduce ninguno de los dos: lo más probable es que el primer toque cayera en la ventana muerta. Para cerrarlo: grabar su partida (`SCON4_PAD_RECORD`) y reproducirla (T7.16). (La primera lectura de C, «el primer START tras cerrar no la abre», mezclaba las dos variables; la corrigió R.) En los combates VS de SCON4 sí hay «Hold Start to Pause» (> 20 frames, sg4_vscom.pad) |
| dato de Tayuya (sg4_modo_3mc_score, rc 139) | conf_tayuya.pad (Score Attack de 3MC, modo 4; P1 = Naruto, **Tayuya**, Kimimaro; P1 quieto) | la CPU deja fuera a Naruto y el port cae con rc 139 (salto a NULL; volcado de core con #0 0x0) hacia f = 10 245 (última copia de SCON4_GXFIFO_LOG) | cae también en el mismo momento (f = 11 520, al quedar fuera Naruto; equipo de la CPU distinto por el azar): «DVDOpen(): file 'audio/bgm/m480.trk' was not found» y **«Unhandled Exception 3»** (ISI: fetch de 0x3c03f208; r26 = 0x802103A0, la tabla de la VM) | **igual en Dolphin: es del juego**, con matices (R): el mismo momento de juego (relevo tras caer Naruto, con Tayuya en el equipo), no el mismo frame ni el mismo combate; en Dolphin cae algo después de saltar fuera de la tabla de opcodes de la VM (lbl_802103A0, 101 entradas): coherente con «opcode fuera de tabla, dato de SCON4», no una prueba del mismo camino. Pendiente: volcar opcode y pc de la VM en los dos lados, y que el port avise «opcode fuera de tabla» en vez de saltar a NULL |
| cifra de la condición de misión (caja blanca) | conf_mision.pad | «Score [caja blanca] or more points!» | **la misma caja blanca** | **igual en Dolphin: es del juego** (la fuente de SCON4 no tiene esas cifras). SSIM 0,39 solo porque la misión sale con otro rival y otro escenario (azar del menú de SCON4) |
| Unlocked Items revuelto | conf_extra.pad (ancla 3 + 300 y + 500) | la lista revuelta | **revuelta igual** (SSIM 0,974 y 0,982), y Dolphin informa de **88 604 lecturas inválidas** (PC 0x80098D44: direcciones 0x0B-0x4A, sin MMU devuelve 0) | **igual en Dolphin: es del juego** (omake/0010.txg de SCON4 con 5 imágenes en vez de 15, T5.78) |
| casilla del número de Sound Test | conf_extra.pad (ancla 1 + 560) | casilla en blanco | **casilla en blanco** (SSIM 0,995) | **igual en Dolphin: es del juego** |

## Límites y lo que no sale
- **Dolphin con Vulkan (RADV) cae con SIGSEGV** (libvulkan_radeon.so+0x13fb4b) de forma determinista en la pantalla de equipos de
  4 Player Battle (imagen ≈ 9000) y en un combate de Score Attack de 3MC (imagen ≈ 9528); sin DCC/HiZ/borrados rápidos y con
  ubershaders, igual. Con `--video OGL`, no (B).
- **Contra la CPU no sale el mismo combate** aunque la semilla sea la misma (el azar se consume distinto en las cargas, B): los estados
  son de entrenamiento, de dos o cuatro mandos o de antes de que nadie se mueva. Las misiones de SCON4 salen con otro rival.
- **Las esperas tienen que ser largas**: en Dolphin cada confirmación de personaje carga ≈ 400 frames y se pierden las pulsaciones
  (y cada paso del cursor carga el retrato); la lista de escenarios gira sola (G4NJDA y SCON4) hasta tocar el stick.
- La 3.ª B de sg4_modo_extra_sonido.pad lleva al título si el camino dentro de Sound Test es más corto: en conf_extra.pad, dos B.

## Revisión (R)
- **Repetido con el port integrado** (build/port-linux-gcc-ventana, contrato v2, sin la conversión V1): ssim_g4_entreno, ssim_sg4_titulo
  y conf_pausa_g4 con las mismas anclas, el mismo SCON4_PAD_LOG, las mismas capturas y las mismas cifras (estado 7: 0,8550; estado 8:
  0,9032; estado 3: 0,9650 con −33; estado 2: 0,9958 con +17). Dolphin repetido (pausa): mismas anclas y PNG.
- **La SSIM depende de los bordes y de la herramienta.** `tools/verify/ssim.py` coincide con una SSIM de Wang escrita aparte hasta 1,7e-12
  (mismos bordes reflejados), pero Wang (`ssim_index.m`) y skimage usan solo ventanas enteras: frente a eso ssim.py sube hasta +0,0043, y
  frente a ffmpeg (`format=gray`) hasta 0,0054. **El estado 8 cruza el umbral:** 0,9032 (ssim.py), 0,9009 (ventanas enteras), 0,8978
  (ffmpeg). En T7.18 hay que fijar herramienta y bordes antes de usar la puerta.

## Cómo se repite (build/t715/c/)
```
export BIN=build/t715/c/linux-gcc-ventana/scon4-core SEED=0x00C0FFEE V1=1   # (V1: mi scon4-core lee la tabla v1; con el de A integrado, sin V1)
port.sh ISO tab/G.anc x/p_G_a FRAMES "0-FRAMES/20"          # reconocimiento del port
dol.sh G G_a --frames N --every 20                            # reconocimiento de Dolphin (OGL)
medir.sh G FRAMES_PORT IMAGENES_DOL "n:ancla:d:K[:centro]" …  # capturas de los dos lados (dos veces) + estado.py + determinismo
cap.sh G ETIQ FP FD "k:desde:hasta:paso" …                    # confirmaciones: mismos frames lógicos en los dos lados
tools/verify/ssim.py A.png B.png [--mapa M.png]               # la métrica triple de un par
```
