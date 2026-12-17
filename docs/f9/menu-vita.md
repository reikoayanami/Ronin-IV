<!-- RKO (08/12/26 18:03) — T9.16a (orq): el menú propio de la Vita (ImGui 1.91.9b sobre vitaGL, Imagen y Sonido, abrir/cerrar/salir), probado en la PSTV y por el usuario con el mando -->
# F9 · El menú propio de la Vita, 1.ª parte (T9.16a)

Hecho el 08/12/26 con el usuario y su **PSTV** (<IP de la LAN>; todo por vita-agent-use, sin FTP). Orquestador + A (ImGui en la Vita: backend vitaGL,
entrada, abrir/cerrar/salir, dibujo, pase MN del banco), B (modelo de opciones `vita_opciones`, el .ini, aplicar en caliente, `mx_aux`) y revisor R;
semáforo 10; `build/t916a/`. Informes: `build/t916a/orq/informe_{a,b}.md`; los hallazgos de R en `build/t916a/AVISOS.md` («R (08/12/26 16:31)»).
Tope 4 h (15:50 → 19:50). Banco SCON40011 «SCON4 banco menu». Los .ini de prueba solo en `ux0:data/scon4/pruebas/` (nunca `entreno.ini`).

**T9.16 partido en dos por el usuario (08/12/26):** **T9.16a** = ImGui en la Vita, abrir/cerrar, «Salir del port», pestañas Imagen y Sonido;
**T9.16b** = controles reasignables, entrenamiento, visor de hitboxes y frame data.

**Decisiones del usuario (08/12/26):** volcado de la tarjeta **como la GameCube** (por operación del CARD; sin cambios); el tirón al guardar (hilo de
E/S) → **T9.19**; banco = PSTV; tope 4 h. Tras probar la entrega 2: **MSAA oculto** en el menú hasta medirlo; en la Vita un **formato mal escrito =
16:9**; un **.ini roto arranca con los valores por defecto** (el viejo se aparta como `.roto` al guardar).

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| ImGui 1.91.9b (el de aurora, sin red) en la PSTV con backend propio | programa CG + VBO/IBO, caché GXP `gxp/imgui_<fnv64>.vglb`: 341 ms la 1.ª vez, 4,5 ms desde la caché | pasa |
| Menú cerrado | frame 283,63 ms frente a 283,58 sin menú; entrada 0,03 ms | **coste cero** |
| Menú abierto | CPU de ImGui 0,57-0,60 ms (p95 0,69) + envío 0,12 ms; GPU ≈ 2,5 ms (5,00 blit+menú − 2,45 blit); ≤ 2 listas, ≤ 5 draws, ≤ 1 870 vértices; atlas 256 KiB, montón +72 KiB | pasa |
| 4:3 en caliente (960×544 → 725×544) | 3,7 ms de CPU; VRAM libre 71 427 KiB al acabar (sin fuga) | pasa (tras R1) |
| Guardar el .ini dos y tres veces (también al relanzar) | `vo_guardar 0` en todos los cierres (e3) | pasa (tras R2) |
| .ini con formato basura (e4) | arranca 16:9 con todo por defecto, aviso en rojo en el menú, guarda y sale | pasa |
| «Salir del port» → «Sí, salir» | aplica, guarda y sale con `plat_salir` (e2, e3, e4 y el usuario) | pasa |
| **Prueba del usuario** con la tele y el mando | 81 min, 16 874 imágenes, menú abierto/cerrado y salida sin problemas; memoria libre 63 → 12 MiB = igual que una línea de 10 s | **pasa** |
| PC | los objetos de PC de `entreno_opciones`, `gxgl` iguales a HEAD (cmp, B, A y R por su cuenta); cambian solo `efectos.o` y `mx_aux.o` (`mxa_apagar`, solo si cambia el valor) | el PC no cambia |

## 2. Qué hay
- `port/src/vita/imgui_impl_vgl.{h,cpp}`: backend de ImGui sobre vitaGL (opengl3 + CG + VBO; no el opengl2, que compila en caliente). Quien llama
  **repone** FBO, viewport y scissor después (R1, abajo).
- `port/src/vita/menu_vita.{h,cpp}`: el menú. **Select+Start mantenidos ≈ 0,6 s** abren y cierran (Select o Start sueltos se retienen 150 ms: el juego
  no ve ninguno al formar el combo; soltado antes sin combo llega una pulsación de 2 frames). Cruz elige, Círculo vuelve o cierra, L1/R1 cambian de pestaña.
  «Salir del port» arriba del todo, con confirmación («No» por defecto). Con el menú abierto el juego se queda quieto y el menú va a 60 Hz.
  Filas: Resolución interna (544/480/272), Aspecto (16:9/4:3), Supermuestreo (×1/×2; si no cabe → ×1, aviso y «pendiente»), [MSAA oculto:
  `MV_OCULTAR_MSAA`], Sonido reducido (sí/no, al momento). Cada fila dice cuándo se aplica (al momento / al cerrar / al relanzar).
- `port/src/vita/vita_opciones.{h,c}` + `vita_opciones_aplicar.c` (B): el modelo de filas (C puro, también en el PC); el .ini es el MISMO
  `entreno.ini` del PC con la sección `[imagen]` solo bajo `EO_IMAGEN` (`__vita__`); `vo_imagen_aplicar` entre frames en el hilo de render.
- `gxgl_cambiar_tam` (gxgl.c, solo bajo `GXGL_SS`) con control de VRAM previo; `mxa_apagar` (mx_aux) empieza de cero al reencender los auxiliares
  (pendiente de T9.14, cerrado).
- Pase **MN** del banco (`banco_menu.c`): `guion=`/`pulsar=`, `foto=`, `menu=0`, `congelar=N`, `fondo=vivo`, `salir=0`, `ini=`.
- Pruebas del PC: `gxgl_tam_gl` (+ mutante: 47 texturas de fuga), `test_vita_opciones`, `test_mx_aux` (reencender: 0 distintos; mutante 25 130 muestras).

## 3. Lo que salió mal
1. **R1 (A, bloqueante)**: el blit y el menú dejaban FBO 0, viewport 960×544 y scissor apagado, y gxgl no los repone al empezar el frame → con un EFB
   que no fuera 960×544 el juego salía ampliado y cortado. La entrega 2 lo dio por «TODO BIEN» **sin mirar la foto**; R lo vio en la foto. Arreglado
   en la e3 (se reponen como `gxgl_presentar` tras la foto y antes del swap); fotos 4:3 enteras con bandas, también arrancando con el .ini en 4:3.
2. **R2 (B, bloqueante)**: `std::rename` no pisa en la Vita (como ya sabía `tarjeta.c`) → el 2.º guardado fallaba. Arreglo: `fsync` + `remove` + rename
   solo bajo `__vita__`.
3. Entrega 1: las pulsaciones del guion se comían por el tiempo de las fotos (≈ 3 s) y la iteración lenta (≈ 280 ms) acortaba el Select+Start.
4. Menores de R: R4 aviso de truncado (arreglado), R5 Start/Select sueltos (arreglado), R6 estado estático entre pases (arreglado), R7 ss efectivo (arreglado).

## 4. Pendientes (para T9.16b-T9.19)
- **R3/MSAA sin medir en la PSTV** (por eso va oculto): una línea msaa=4x + cambio de tamaño + ss=2. Según B, en libvitaGL el color de los FBO va con
  `MSAA_DOWNSCALE` (1× en memoria) y la cuenta de 8 B/px vale.
- Integrar `mv_*` en el port de verdad (hilos=3: `vo_imagen_aplicar` con gxcola quieta; Start/Select retenidos).
- Tirón de `mxa_apagar` (libera y pide memoria en el hilo de audio) al cambiar «sonido reducido»: sin medir.
- El ss por defecto (hoy ×1) se decide en T9.19. ¿Juego quieto o vivo bajo el menú? (hoy quieto, como en el PC).
- El montón de newlib sube de 46 a 66-71 MB a lo largo de cada línea del banco (también sin menú): viene del .dff en bucle; sin investigar.

## 5. Lecciones
- **Mirar cada foto antes de dar algo por bueno** (R1).
- Si un backend toca el estado de GL, comprobar qué da por hecho quien pinta después (viewport, scissor, FBO); la foto lee el framebuffer enlazado.
- En la Vita, rename no pisa: todo guardado atómico pasa por un renombrar común.
- vitaGL libera en diferido: medir la VRAM unos frames después.
- Verificar siempre TitleID del param.sfo y md5 del eboot instalado (e1-e4: iguales).
