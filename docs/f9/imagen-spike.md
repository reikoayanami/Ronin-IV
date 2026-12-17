<!-- RKO (26/11/26 10:20) — T9.2: el spike de la imagen en la Vita real (gxdec en el A9, microbanco de vitaGL frente a sceGxm) y la decisión del backend -->
# F9 · El spike de la imagen en la Vita (T9.2)

Medido el 26/11/26 en la Vita del usuario (CPU 444 MHz, bus 222, GPU 222, xbar 166; libshacccg en `ur0:data/`). Kit, LEEME y resultados crudos en
`build/t92/orq/vita/` (`res/`, `resumen_gl.md`; los `.dff` son datos del juego y nunca van al repo). Informes: `build/t92/orq/informe_{a,b,r}.md`.
**Decisión del usuario (26/11/26): backend mixto vitaGL + sceGxm, con fusión de dibujos obligatoria** (ADR 008, «Imagen»).

## 1. Qué se midió

- **Pase G del banco** (`port/src/vita/banco_gx.c`, `banco_gx_sinhash.c`): lee un `.dff` de combate de SCON4 (60 frames, grabado con CALL_DL sin poner en
  línea) y mide por frame gxdec con hash (`us_h`), sin hash (`us_sh`; guarda `GXDEC_SIN_HASH` en `gxdec.c`, objeto idéntico sin la macro),
  gxtrad_analizar + estado_gx (`us_est`), el visitante del censo y **la cota de la caché de DL** (`us_cache`: cada DL, por dirección y tamaño, se
  decodifica una vez). Opciones: en un hilo fijado a otro núcleo y con una carga de memcpy en un tercero. En Linux cuenta igual que el censo de T9.0.
- **Microbanco de vitaGL** (`port/src/vita/gl/glbanco.c`, SCON40004 con el vitaGL de VitaSDK y SCON40005 con vitaGL df63ce8 compilado fuera del repo):
  pases D (1000-6000 dibujos × 100-300 lotes, caminos `cli`/`vbo`/`map`/`gxm`, `glFinish` separa CPU «sub» de GPU «fin»), S (compilar CG en la
  consola y caché GXP), A (MSAA 0/2/4 con prueba del borde), E (copias del EFB), T (texturas residentes frente a subidas).
  `tools/vita/resumir_gl.py` ajusta sub = a + b·n + c·m por camino y proyecta a los casos del censo.

## 2. gxdec en el A9 (o2t, ms por frame)

| Escena | dibujos / lotes | con hash p50 | sin hash p50 | **caché de DL p50 / p99** | caché de DL con memcpy en otro núcleo |
|---|---|---|---|---|---|
| sg4_vscom (1v1) | 3035 / 261 | 35,6 | 21,3 | **5,6 / 6,1** | 8,2 / 9,0 (+47 %) |
| sg4_modo_ver_1v1 | 2190 / 109 | 24,7 | 14,0 | **4,0 / 5,5** | — |
| sg4_modo_4p_2cpu (4 jugadores) | 6303 / 194 | 46,9 | 34,8 | **7,8 / 8,6** | — |
| sg4_modo_4p_3mc (6 personajes) | 4116 / 215 | 62,9 | 35,6 | **9,2 / 9,4** | — |

- El A9 va **≈ 45×** el PC en gxdec (0,47 → 21,3 ms sin hash). **La caché de DL es obligatoria** (las DL son el 55 % de lo recorrido; 0 cambios de
  contenido y 0 órdenes de estado dentro de las DL en 1100 frames de prueba de R; el backend tendrá que validar la caché igualmente) y **el hash, fuera**
  salvo en lockstep. En frío (caché vacía) el primer frame cuesta 19-28 ms.
- En otro núcleo cuesta lo mismo; **con tráfico de memoria en paralelo, +47 %**: el bus compartido con la simulación es un riesgo real.

## 3. Enviar dibujos (CPU, vitaGL de VitaSDK; ms = a + b·n + c·m)

| Camino | b (µs por dibujo) | c (µs por lote) | 1v1 sg4_vscom | 6 personajes | 4 jugadores |
|---|---|---|---|---|---|
| `cli` (arrays del cliente) | 5,68 | 5,49 | 16,9 | 22,7 | 35,4 |
| `vbo` | 5,91 | 4,22 | 16,1 | 22,2 | 35,5 |
| `map` (bloques propios con vglBufferData) | 4,96 | 4,19 | 13,1 | 18,2 | 29,4 |
| **`gxm`** (sceGxm sobre el contexto de vitaGL) | **3,91** | **2,17** | **7,7** | **11,8** | **20,6** |

El vitaGL «fino» (df63ce8 con speedhacks) no cambia la conclusión (`map` 5,3 µs/dibujo, `gxm` 4,0). Con 6000 dibujos en modo libre todo se atasca
(≈ 270 ms) porque la GPU del banco sintético no da abasto (§5).

## 4. Lo demás

- **Sombreadores:** compilar en la consola **292 ms por par** (el primero 144 ms de vértice) → los 125 pipelines de un combate ≈ **37 s** la primera vez
  (la pantalla «preparando» será de ≈ 40 s, no 10-15); `vglInitExtended` con la carga de libshacccg, 3,5 s. Desde la caché GXP: leer 6,7 ms + 0,02 ms por
  programa (≈ 0,8 s los 125), **0 compilaciones** y 24/24 píxeles iguales.
- **MSAA:** 2x y 4x activos de verdad (690 y 1081 píxeles intermedios en el borde); su coste de GPU, sin medir con una escena real (§5).
- **Copias del EFB:** `glCopyTexSubImage2D` para la CPU hasta que acaba la GPU (k=1: 325 ms con la GPU cargada); **FBO + blit** no para (k=1: 7,4 ms de CPU).
- **Texturas:** residentes 0,54 ms por frame; subir 96 cada frame, 11 ms (8,7 sin DXT): **la caché de texturas es obligatoria** (ya prevista con ids/versiones).
- **Memoria:** pools de vitaGL por defecto RAM 200 MiB / VRAM 96 MiB.

## 5. Lo que NO vale

**Las cifras de GPU** («fin» 150-500 ms por frame): la geometría sintética del pase D eran triángulos enormes con muchísimo solapamiento (lo que vio el
usuario en pantalla), no la escena de SCON4. El coste real de la GPU (y de MSAA) se mide con el backend y la escena real (T9.13 y T9.19).

## 6. La decisión y lo que cambia para el plan

- **El núcleo del render** tiene ≈ 14 ms (16,68 × 0,85). Sin fusionar: 1v1 = G 6,1 + gxm 7,7 = 13,8 ms (al límite) y con vitaGL 19 ms; 6 personajes
  con gxm 21 ms. **Fusionar dibujos es obligatorio** (≈ 260 lotes para 3000 dibujos: con ≈ 300 dibujos fusionados, enviar ≈ 1-1,5 ms con gxm).
- **Backend mixto (decisión del usuario):** vitaGL para iniciar, texturas, FBO/copias y la caché de sombreadores; **sceGxm directo en el bucle de
  dibujo** (como el camino `gxm` del microbanco: programas GXP de la caché, búferes propios). Hay que mantener coherente la caché de estado de vitaGL
  cuando se dibuja por debajo (R: el camino gxm la deja desfasada).
- **T9.9** (paquetes de dibujo) incluye la fusión y la caché de DL validada; **T9.10** genera CG para la caché GXP; **T9.13** mide la GPU real.
- Riesgos: el bus compartido (+47 %), la G de 6 personajes (9,4 ms) que deja poco margen, y los ≈ 40 s de la primera vez.
