<!-- RKO (10/12/26 14:31) — T9.17 (orq): la app scon4 de la Vita (SCON40000): búsqueda de la ISO, pantallas, memoria ampliada y LiveArea, probada en la PSTV y en la Vita de mano -->
# F9 · La app de la Vita: empaquetado (T9.17)

Hecho el 10/12/26 con el usuario, su **PSTV** y su **PSVita** de mano. Orquestador + A (la app: búsqueda de la ISO, pantallas, memoria), B (LiveArea
y paquete, juicio) y revisor R; semáforo 10; `build/t917/`. Informes: `build/t917/orq/informe_{a,b}.md`; hallazgos de R en `build/t917/AVISOS.md`
(«R (10/12/26 14:22)»). Tope 4 h (13:50 → 17:50).

**Decisiones del usuario (10/12/26):**
- Banco la PSTV y, al final, la Vita de mano (icono y LiveArea en las dos).
- Icono y LiveArea **de diseño propio**, sin arte del juego. El usuario los usará de plantilla para hacer los suyos.
- Aviso de «no encuentro la ISO» en el idioma del sistema.
- **La ISO se queda donde está** (`ux0:data/scon4/SG4JDA.iso`).
- El fallo de Kankurou B>B>B>B, en la primera prueba jugable (T9.18/T9.19).

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| App propia `scon4`, TITLEID **SCON40000** (libre: sin resultados en la wiki de títulos ni en la PSTV), `ATTRIBUTE2=12` | param.sfo del vpk comprobado por `livearea_chk.py` | pasa |
| Memoria libre al arrancar | **290,0 MiB** (con el banco, 120,0): ≈ +109 de ATTRIBUTE2 y el resto por el ejecutable más pequeño (0,95 MB frente a 53,6) | pasa |
| Búsqueda de la ISO del usuario (ID SG4JDA + sha1 del DOL 40bb9529… = 2.1.0 + FST mínimo) | encontrada en 375 ms (PSTV) y 392-397 ms (Vita) | pasa |
| Casos en modo de prueba: no encontrada, versión equivocada, dañada, otro juego (ignorado), inglés forzado | veredicto y textos correctos en la PSTV | pasa |
| START sale | registro «salida: START tras N frames» en la PSTV y en la Vita | pasa |
| uma0 / imc0 (solo informativo) | Vita: **uma0 se lee** (app safe), imc0 no montado; PSTV: ninguno montado | sondeado |
| LiveArea (icono 128×128, pic0 960×544, bg 840×500, startup 280×158, template.xml; PNG de 8 bits indexados) | vista en la PSTV (captura) y por el usuario en la Vita | pasa |
| Banco | param.sfo, flags y objetos iguales a HEAD (R) | no cambia |
| PC | objetos iguales salvo las pruebas nuevas `test_iso_buscar*` | no cambia |

## 2. Qué hay
- `port/src/vita/iso_buscar.{h,c}` + `iso_fs.c` — C portable (E/S por una tabla: sceIo* en la Vita, POSIX en el PC). Raíces en orden:
  `ux0:data/scon4/iso/` → `ux0:data/scon4/*.iso` → `uma0:data/scon4/iso/` → `imc0:data/scon4/iso/`. Dentro de cada raíz, los .iso/.gcm se ordenan
  por nombre, con un tope de 16 por raíz. Gana la 1.ª con ID SG4JDA y sha1 bueno. Si no hay ninguna buena: «versión equivocada» o «dañada» (DOL/FST
  fuera del fichero o por debajo de 0x440). Las de otro ID se ignoran y las que no se leen salen aparte. Las carpetas se crean con la lección del
  EACCES. **Modo de prueba** solo si existe `ux0:data/scon4/pruebas/modo_prueba.txt` (raíces de `pruebas/`; `idioma=es|en` fuerza el idioma).
- `app_main.c` + `app_pantalla.{h,cpp}` — memoria, carpetas, búsqueda, registro `ux0:data/scon4/registros/app.txt` (se reescribe en cada arranque),
  vitaGL e ImGui (el backend de T9.16a), pantallas en el idioma del sistema (`sceAppUtilSystemParamGetInt` LANG), START sale. Enlace en dos pasos con
  el trampolín, como el banco: envoltorios LIMPIO y T9.18 mete el juego sin cambiar el enlace.
- `app.cmake` (A) + `livearea.cmake` (B) — `function(scon4_app_vpk)` con `CMP0126 NEW` y `vita_create_self`/`vita_create_vpk` dentro, porque las
  macros de VitaSDK acumulan flags en el ámbito de quien llama.
- `tools/vita/livearea.py` (genera los PNG de diseño propio; `--imagen icon0=RUTA` convierte un PNG/JPG cualquiera) y `tools/vita/livearea_chk.py`
  (PNG, template.xml y param.sfo del vpk; `--autoprueba` con 23 casos). `tools/vita/iso_falsa.py`: ISO sintéticas de 20 KB para el modo de prueba.
- Pruebas del PC: `test_iso_buscar` (18 bloques, también con la ISO de verdad) y 13 mutantes que caen; `iso_falsa`.

## 3. Los arreglos del camino
- e1: el pie de la pantalla se pisaba, la franja de MODO DE PRUEBA se cortaba y `TextWrapped` partía «2.1.» / «0» (también parte tras «.» y «,»):
  partidor propio por espacios. uma0/imc0 no se sondeaban nunca.
- LiveArea en la PSTV: los 3 botones del sistema de arriba tapaban el «SCON4» del bg: fuera del bg (ya está en la puerta).
- R: tope global de 24 candidatos que podía esconder la ISO de la 2.ª raíz; cabecera a ceros salía «versión equivocada»; «no se lee» mezclado con
  «otro juego»; ATTRIBUTE2 dependía del orden de las macros (CMP0126 OLD). Arreglados en la e3. R4: vitaGL crea `ux0:data/shader_cache/` (como el banco).

## 4. Pendientes (para T9.18)
- **vitaGL se queda 200 MiB de RAM y todo el CDRAM** al iniciarse (`vglInitExtended`): tras él quedan 84 MiB libres. El juego tendrá que fijar el pool.
- **Arranque ≈ 5,5 s** hasta la primera pantalla: 4,7 s son `vglInitExtended`. Medir con el pool fijado.
- La LiveArea de la consola guarda en caché las imágenes viejas al reinstalar (el fichero de `ur0:appmeta` ya es el nuevo): se refresca al reiniciar.
- Arrancar el juego desde la ISO elegida; objetivos ALL de las macros (R6, sin efecto con `--target`).
