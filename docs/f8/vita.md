<!-- RKO (24/11/26 12:47) — T8.25 (orq): el sonido y los vídeos medidos en la Vita real (A la build y la simulación con sonido, B el mezclador, C el vídeo, R; la sesión con el usuario y vita-agent-use) -->
# T8.25 — El sonido y los vídeos en la PS Vita real

Vita del usuario: PCH-2003, HENkaku Ensō 3.65, 444 MHz pedidos por el banco (CapUnlocker y otros plugins del usuario estaban cargados,
como en T7.12b). Banco `scon4-banco` (preset `vita`, -O2 Thumb-2, TITLEID SCON40001), 29 pases el 24/11/26, lanzados y recogidos desde el
PC con **vita-agent-use** (instalado ese día a petición del usuario; ver «La sesión»). Resultados brutos en `build/t825/orq/vita/res/`;
cifras de PC en `build/t825/{a,b,c}/` (informes en `build/t825/orq/informe_*.md`). Este tramo mide y decide; no optimiza (F9).

## 1. Resumen
- **Todo sale bit a bit igual que en el PC en el ARM real**: la simulación con sonido (lockstep LS 1v1 y 4 jugadores, columnas 1-6; el montón
  difiere como en T7.12b, DAZ de ARM), con vídeos (LV: IGUAL también el montón), el mezclador (12/12 hashes) y el decodificador (5670/5670
  fotogramas y 5580/5580 tramas de audio).
- **Sonido:** MusyX dentro de la simulación ≈ 1,2-1,3 ms por tic de 5 ms (≈ 24 % de un núcleo; casi fijo: no depende de las voces); el
  mezclador del host 26-30 % de otro núcleo (la reverb/eco ≈ 45 % de eso aunque no haya envíos).
- **Vídeos:** 8ing cabe en tiempo real; Tomy va 2× lento, la apertura 1,75-2× y el final 3,6-3,7×; una cola por adelantado no cabe en memoria.
- **Decisiones del usuario (24/11/26):** sonido **completo con el mezclador en su propio núcleo + una opción «sonido reducido»** (sin reverb/eco y
  remuestreo lineal) apagada por defecto; vídeos: **acelerar (NEON) y repartir por GOP en 2 núcleos**, medir otra vez en F9; si el final no
  llega, saltarlo o apagar solo ese.

## 2. La build de la Vita, otra vez al día (A)
- Desde T8.17 no compilaba: **arm-vita-eabi usa enums cortos** (1 byte) y `SND_STUDIO_TYPE` (en `DSPstudioinfo`) y `MAC_STATE` (en
  `SYNTH_VOICE`) viven en estructuras de consola. Arreglo en el generador (`tools/musyx/cabeceras.py`: `NOMBRE_32BIT = 0x7FFFFFFF` al final de
  cada `typedef enum`) y `mx_tipos.h` regenerado. x86-64: el `.text` de scon4-core idéntico; la sonda de MusyX 1046/1046 en x86-64, ARM y MWCC
  (con el `mx_tipos.h` viejo, 7 distintas en ARM). No queda ningún otro enum dentro de una estructura de consola (R).
- `scon4_audio` compila para la Vita sin SDL; el banco enlaza `scon4_audio`, `banco_mezclador.c` y `banco_video.c`.
- **`%zu` no existe en la newlib de VitaSDK** (escribe «zu» y desalinea los argumentos): el resumen del mando anclado (`entrada.c`) leía un
  número como cadena y la Vita caía al salir del pase 7 (strlen; leído del psp2dmp). `%lu` con conversión en `entrada.c` y `anclada.c`; mismo
  texto en el PC. Era la «caída de Vita3K al salir» que vio A.
- RAM: ELF 53,6 MiB (RAM de consola 32 + ARAM del host 16), montón de newlib 64 MiB reservados (en uso ≤ 4,6), pila del hilo 12 MiB; la Vita
  marca **120 MiB libres de usuario, estables** en todos los pases.

## 3. Simulación con sonido (pases T/TS, A)
Tiempo por frame lógico (ms), combate salvo el menú; TS = con sonido (el C de MusyX), T = sin sonido.

| Escenario | T p50 | TS p50 | El sonido suma | Tic de MusyX (media, p99) | Voces media/máx |
|---|---:|---:|---:|---|---|
| 1v1 (chr_vs_kak_nej) | 29,7 | 35,0 | +5,3 (+18 %) | 1,19 ms, 1,72 | 2,8 / 9 |
| 3 jugadores, reverb/eco (modo_3mc_tiempo) | 45,9 | 51,8 | +5,9 (+13 %) | 1,23 ms, 1,80 | 3,2 / 11 |
| 4 jugadores (modo_4p_4p) | 80,4 | 86,4 | +6,0 (+7 %) | 1,28 ms, 1,93 | 5,7 / 32 |
| Menú (modo_reglas_opciones) | 18,1 | 22,4 | +4,3 | 1,12 ms, 1,26 | 0,6 / 3 |

- El tic de MusyX es **casi fijo** (1,12 ms con 0,6 voces, 1,28 con 5,7): limitar voces no lo abarata. Del +5,3 ms del 1v1, ≈ 3,8 son el tic;
  el resto, la cola de la DSP, el DTK y la AI virtual.
- PC (5800X3D, linux-gcc-base): 1v1 T 0,80 / TS 0,91 ms; tic ≈ 30 µs → la Vita va ≈ 37-40× más lenta, como en T7.12b.
- La simulación sigue sin caber en 16,68 ms ni sin sonido (T7.12b): la optimización es de F9.

## 4. El mezclador del host (pase M, B)
Una grabación MXG1 del hilo de audio del PC (`SCON4_AUDIO_GRABAR`, `port/include/audio/grabacion.h`) reproducida por el mezclador real
(`render.c` + `efectos.c`, sin SDL ni WAV); hash FNV-1a 64 de la salida = el del WAV del PC. **12/12 IGUAL en la Vita** (también FZ=0/1).

| Pase (por tic de 5 ms) | Total media | % de un núcleo |
|---|---:|---:|
| 1v1 completo | 1,32 ms (p99 2,66) | 26,4 % |
| 4 jugadores completo | 1,51 ms (p99 2,96) | 30,1 % |
| 3 jugadores reverb/eco completo | 1,46 ms | 29,3 % |
| menús completo | 1,37 ms | 27,4 % |
| 3 jugadores sin reverb/eco (`aux=0`) | 0,80 ms | 15,9 % (−46 %) |
| 4 jugadores remuestreo lineal | 1,32 ms | 26,4 % (−12 %) |
| 4 jugadores SRC de voz lineal | 1,50 ms | 30,0 % (nada) |
| 4 jugadores máx. 4 voces | 1,48 ms | 29,5 % (−2 %) |
| 4 jugadores todo reducido | 0,69 ms | 13,7 % (−54 %) |

- Desglose del 1v1: reverb/eco 0,60 ms (**con 0 envíos**), música ADP 0,38 de media (ráfagas de 1,3 por frame), remuestreo 2→3 0,12, voces
  0,10, salida 0,02. 18 tics de más de 5 ms reales: las lecturas de la ISO (ARAM y música), que en un port irían en otro hilo.
- Medir por fases cuesta 0,2 puntos (`fases=0`). En el PC: 25-31 µs por tic (≈ 0,6 %): la Vita va ≈ 50× más lenta en el mezclador.
- Lo que se oye (PC, B): `aux=0` solo cambia los modos con envíos (m3t SNR 10,9 dB; los demás, bit a bit iguales); remuestreo lineal: timbre
  casi igual (SNR espectral 34-48 dB); quitar voces se oye entera.

## 5. HVQM4 (pase V, C)
Los 4 .h4m de la ISO en orden (I y P, un SetBuffer por fichero, como `fn_800CB8CC`), el audio del vídeo trama a trama, tiempos por fotograma;
«hilo» = otro hilo fijado al núcleo 1; «carga» = el núcleo 0 copiando memoria (211 MB/s). Periodo: 33,33-33,37 ms.

| Vídeo | Fotograma total, media (p95) | I p50 | P p50 | Cola mínima por adelantado |
|---|---|---:|---:|---|
| 8ing (hilo, carga) | 23,8 ms (33,5) | 42,6 | 22,3 | 3 fotogramas, 1,3 MiB: **cabe** |
| Tomy (hilo, carga) | 68,3 ms (141) | 59,1 | 51,9 | 77 fotogramas, 34 MiB, 6,8 s de espera |
| apertura (mismo hilo / otro hilo) | 58,3 / 58,2 ms (106) | 92 | 50 | 967 fotogramas, **425 MiB** |
| apertura (hilo, carga; pase 29) | 66,0 ms | — | — | — |
| final, 600 fotogramas (hilo, carga) | 124,7 ms (168) | 190,6 | 111,4 | 469 fotogramas, 206 MiB |
| final entero (hilo, carga; pase 29) | 119,9 ms (157) | — | — | — |

- **Pase 29: los 5670 fotogramas y las 5580 tramas iguales a `build/hvqm4_ref` en ARM** (832,7 s). Audio del vídeo: 0,6 ms por trama.
- Otro núcleo no penaliza (apertura 58,3 frente a 58,2); la carga del bus, ≈ +13 % (58 → 66).
- En la simulación (pase TV, escena 1 con vídeos): mediana 14 ms por frame lógico, media 33,1, p95 95, p99 122 → los vídeos irían a mitad de velocidad.
- PC (C): media 0,4-2,8 ms por fotograma → la Vita ≈ 36-49× más lenta (apertura 36×, final 43×, Tomy 49×).
- Ni la apertura ni el final caben con una cola (con el banco cargado la Vita marca 120 MiB libres de usuario). **Camino elegido (usuario):** NEON en el
  decodificador + decodificar por GOP en 2 núcleos (cada GOP empieza por un I; las tablas de InitDecoder son de solo lectura) con una cola de ≈ 1
  GOP (30 × 450 KiB ≈ 13 MiB por núcleo); medir otra vez; si el final no llega, saltarlo o apagar solo ese.

## 6. La sesión (con el usuario y vita-agent-use)
- **vita-agent-use** (github shoui520/vita-agent-use @ae140b9, GPL-3; herramienta de la lista del usuario del 18/11) instalado a petición del
  usuario tras una revisión de seguridad (sin conexiones externas; el PC emparejado lee todas las particiones; UDP 8846 sin autenticación);
  compilado con VitaSDK + Mbed TLS 3.6.7; NoSleep activado a la vez. Desde el PC: subir (`fs upload`, no crea carpetas: `fs mkdir`; no acepta
  enlaces simbólicos), instalar el .vpk, lanzar el banco, pulsar botones (`input submit`: TRIÁNGULO = cadena) y recibir volcados de fallo y
  diálogos al momento (`serve`). El usuario solo tuvo la Vita encendida.
- `escenarios.txt` reordenado por prioridad (simulación, mezclador, vídeo corto, opcionales) para encadenar con TRIÁNGULO y poder cortar.
- Una caída (pase 7, al salir: `%zu`), leída del psp2dmp con el lector de T7.12b; arreglada, reinstalada y la cadena seguida desde el 8.
- **Las `res/` de la Vita no se versionan** (tiempos del juego): `build/t825/orq/vita/res/`.

## 7. Pendientes (F9)
- Saltar la reverb/eco cuando no hay envíos y su cola está a cero, si sale bit a bit igual (≈ −45 % del mezclador en casi todo el juego).
- La opción «sonido reducido» en el menú del port de la Vita (`aux=0` + remuestreo lineal; apagada por defecto).
- El mezclador en su propio núcleo con un hilo de audio de verdad: **el trampolín de las llamadas al sistema es global y de un solo hilo**
  (C lo apaga mientras corren sus hilos, sin corrutinas vivas): con el juego en marcha hará falta uno por hilo (p. ej. TPIDRURO en `trampolin.S`).
- Vídeo: NEON + GOP en 2 núcleos; la lectura de la ISO (hasta 11,6 ms por fotograma) en su propio hilo.
- El FIR 2→3 y la reverb en NEON; vita-o3/vita-arm sin probar en el aparato.
- `build/t825/vita3k.sh` no funciona (Vita3K valida `-r` con el config de XDG_CONFIG_HOME): usar `build/t825/a/v3k/vita3k.sh`.
