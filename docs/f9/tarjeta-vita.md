<!-- RKO (08/12/26 14:55) — T9.15 (orq): los guardados en la Vita, probados en la PSTV (pila del host al arrancar, secuencia .bak, cortes, Vita = PC) -->
# F9 · Los guardados: la tarjeta en la Vita (T9.15)

Hecho el 08/12/26 con el usuario y su **PSTV** (<IP de la LAN>; todo por vita-agent-use, sin FTP: con VitaShell delante no se puede lanzar el banco).
Orquestador + A (pila del host, tarjeta.c de la Vita, pase TJ del banco), B (oráculo del PC, cortes simulados, juicio; heredó lo de A cuando A
terminó) y revisor R; semáforo 10; `build/t915/`. Informes: `build/t915/orq/informe_{a,b,r}.md`. Tope 4 h (11:22 → 15:22), **ampliado por el
usuario a 16:07** para arreglar el fallo del camino de producción (§3.4). Tarjetas de prueba solo en `ux0:data/scon4/tarjeta_prueba/` (nunca las partidas).

**Decisiones del usuario:** (08/12/26) banco = la PSTV, tope 4 h; cortes = **solo cerrar la app** (nada de cortes de corriente); ante lo DISTINTO de
la entrega 4, que B lo diagnostique hasta 14:25; ante el fallo de producción, **arreglarlo ya y ampliar el tope 45 min**. Decisión del orquestador
(pendiente de que la confirme el usuario): el port vuelca la tarjeta **tras cada operación del CARD**, como la GameCube (§4).

## 1. Resultado
| Qué | Cifra | Veredicto |
|---|---|---|
| Guardar / cargar en la PSTV (tj1, tjc, tja autoguardado, misiones, pc1 hecha en el PC) | .frames iguales frame a frame; imagen y .gci = PC byte a byte (8b2b23e8…, 034dbae8…, d07cdaba…); 0 errores de E/S | **Vita = PC** |
| Vita → PC y PC → Vita | la partida de la PSTV se carga en el PC igual; pc1 (hecha en el PC) se carga en la PSTV igual | pasa |
| Con el sonido encendido (tjs, `sonido=1`) | imagen db0169f1… = PC con sonido; pila del host 15 348 B | pasa |
| Cortes en la PSTV cerrando la app a mitad del bucle (12) | 13 «comprobar» TARJETA BIEN, 0 rotas; el juego arranca y carga después | pasa |
| Cortes deterministas en cada paso (`corte=PASO`, 8) | 8/8 BIEN = lo esperado del PC; **corte antes de tmp→ruta: «.bak recuperados 1»** (recuperar_bak en el aparato) | pasa |
| Borrar con un .bak sobrante (arreglo de R; e5) | el .bak se quita al cargar (1/0/1 → 1/0/0); tras borrar, «FALTA»: **no resucita** | pasa |
| Camino de producción (raíz desviada a tarjeta_prueba, `prod=1`; e6) | 1.er arranque crea `…/A` y guarda = PC; 2.º la encuentra y carga = PC | pasa **tras el arreglo §3.4** |
| Coste de un guardado en la Vita (volcado entero: construir los .gci, FNV y escribir con la secuencia .bak) | p50 24-27 ms, máx 28-40 ms (n 5 por guardado) | ver §4 (tirón) |
| Pila del host (1 MiB en la Vita, reservada al arrancar) | 15 348 B al guardar (con y sin sonido), 256 B al cargar; guarda intacta | pasa |
| Cortes simulados en el PC (B: fork + _Exit en cada punto de E/S; A: SIGKILL) | 21 + 1 doble y 66; **0 rotas**; 4 mutantes, 4 detectados | pasa |
| El PC | lockstep 75 × (sin0, sin, nulo, ven), `--sonido`, aux hilo, ctest 138/161, check.sh (§5) | igual |

## 2. Lo hecho
- **Pila del host al arrancar (A, `gos_host.{c,h}`):** `GOS_HOST_PILA` = 8 MiB en el PC (igual) y **1 MiB en la Vita**; `gos_host_preparar()` la
  reserva al arrancar (scon4-core y el banco); en la Vita, una `gos_host_call` sin preparar es error de programa. Zona del host de `plataforma.c`
  256 KiB → 1 MiB + 320 KiB. Guarda pintada y medida de lo usado. **Causa real del cuelgue de T9.14:** la zona del host era de 256 KiB y se pedían 8 MiB.
- **La tarjeta en la Vita (A, `tarjeta.c` bajo `__vita__`; en el PC la misma secuencia con `-DTARJETA_SECUENCIA_BAK` solo para las pruebas):**
  .tmp → `sceIoSyncByFd` → cerrar → RUTA→.bak → .tmp→RUTA → fuera el .bak, con `sceIoRename` que nunca va a un destino que exista; `recuperar_bak`
  al arrancar. Volcado por `gos_host_call` (fila 44). Arreglado de paso: el código viejo borraba RUTA si RUTA→.bak fallaba (ventana de pérdida).
- **Pase TJ del banco (A; B añadió `borrar`, `sonido=1`, `prod=1`):** `guardar`/`cargar` (juego + tarjeta + .frames), `bucle` (reescribe V0/V1: la
  ventana para cerrar la app), `comprobar` (recupera + construye + veredicto, fila en `res/tj_<dir>.cortes.tsv`), `corte=PASO` (`_Exit(86)` justo
  antes de un paso). Manual: la cabecera de `port/src/vita/banco_tarj.c`.
- **Oráculo y cortes del PC (B):** `port/tests/test_tarjeta_corte.c` (ctest `tarjeta_corte`, `tarjeta_corte_bak`); `SCON4_TARJETA_CORTE=N` (solo
  PC: el banco de la Vita no la lee); de los 41 escenarios SCON4 del lockstep, 14 autoguardan con el autosave encendido.

## 3. Lo que enseñó la PSTV
1. **El hash del montón por frame** (`heap=1`) costaba 125 ms/frame en el banco: las líneas largas, con `heap=0` (se comparan las columnas 1-6).
2. **Los cortes al azar no caen donde hace falta:** en 12 cierres, ninguno entre RUTA→.bak y .tmp→RUTA → cortes deterministas (`corte=PASO`).
3. **Hallazgo 1 de R, partida borrada que resucita (vieja):** un .bak sobrante (corte antes de borrarlo, o `sceIoRemove` que falla) volvía a su
   sitio tras un CARDDelete. Arreglo de R (solo Vita): `recuperar_bak` quita el .bak si RUTA existe; el borrado quita antes su .bak. Probado en e5.
4. **Camino de producción: «Permission denied».** `crear_carpeta` (mkdir -p) recibe **EACCES, no EEXIST**, al pedir un tramo que ya existe y es del
   sistema (`ux0:data`) → el port se quedaba **sin tarjeta** la primera vez. Arreglo (orq, solo Vita): si mkdir falla y `stat` dice carpeta, seguir. e6: bien.
5. **El vpk de B salió con TitleID SCON40001** (su build no ponía `SCON4_BANCO_TITLEID`): la entrega 4 se instaló encima del «banco o3t» y se lanzó la
   app vieja (resultado DISTINTO falso). Comprobar SIEMPRE el TitleID del param.sfo y el md5 del eboot instalado (`fs download ux0:app/<ID>/eboot.bin`).

## 4. Pendientes
- **Volcar por operación del CARD** (fiel a la GameCube): cortar entre Create/Write/SetStatus al crear la partida deja un .gci entero pero el juego
  avisa de partida dañada, como una GameCube sin tarjeta en ese momento. Alternativa: volcar al acabar la operación del juego. **Decisión del usuario.**
- **Tirón al guardar:** el volcado va síncrono en el hilo del juego: 25-40 ms (1,5-2,5 frames a 60 Hz) por guardado; la simulación no cambia. Hilo
  de E/S aparte: decisión del usuario (T9.16+).
- Pila del host: no medidos el mando en vivo ni `au_cerrar` (sigue el atajo de T9.14: quitarlo cuando se toque salida.c). Con la zona nueva, la pila
  de hilo de reserva de 9 MiB ya no cabe (siempre sale la de 12 MiB).
- El bucle del reinicio (fila 45, bit 0x40 de la SRAM): **T9.18**.
- El «banco o3t» (SCON40001) de la PSTV quedó sustituido por el banco de la tarjeta: reinstalarlo si hiciera falta.

## 5. El PC no cambia (cierre)
Ver `build/t915/orq/cierre.out`: lockstep 75 (sin0/sin/nulo/ven), `--sonido` (sin0/ven) y `SCON4_MUSYX_AUX=hilo` IGUAL, sin0 byte a byte; ctest 138/138
y 161/161; check.sh; DOL idénticos; envoltorios LIMPIO frente a T9.14 (85 = 82 + 3; sceIoSyncByFd/Rename/Remove ya los importaba newlib). Todo lo nuevo
de la tarjeta va bajo `__vita__` o `TARJETA_SECUENCIA_BAK`; la inyección de B (`SCON4_TARJETA_CORTE`) no se arma sin la variable. El arreglo §3.4
(14:50) es posterior al lockstep pero solo cambia la rama `#elif defined(__vita__)`.
