<!-- RKO (13/11/26 22:05) — T7.24a: marcos decorativos y marcador estirado (pestaña Pantalla) -->
# T7.24a · Marcos decorativos y marcador estirado

ADR 006, fila T7.24a (T7.24 partido por el usuario el 13/11/26: **a** marcos y marcador, con sesión; **b** cierre de F7 y F6). Hecho por
dos agentes (A el marcador y las opciones, B los marcos) y un revisor, con la sesión del usuario al final. Commit 3b73cd8. Todo es
presentación: el juego no cambia.

## 1. Cómo se usa
Menú de entrenamiento (pausa → F10/START/Back) → pestaña **Pantalla**: Formato · Marcador · Franjas · Marco.
| Opción | entreno.ini `[pantalla]` | Entorno | Por defecto | Se aplica |
|---|---|---|---|---|
| Marcador (solo combate a 16:9) | `marcador = centrado / estirado` | `SCON4_VENTANA_MARCADOR` | **centrado** (usuario, 13/11/26) | al seguir |
| Franjas | `franjas = marco / negras` | `SCON4_VENTANA_FRANJAS` | **marco** con la ventana visible; negras con la oculta | al momento |
| Marco | `marco = serie / NOMBRE.png` | `SCON4_VENTANA_MARCO` | `serie` (olas seigaiha) | al momento |

- **Carpeta de marcos:** `SCON4_MARCOS_DIR` o `~/.config/scon4/marcos/`. Un marco es un PNG (gris, paleta, RGB o RGBA; 8 o 16 bits)
  pensado para 16:9: se escala para cubrir la ventana y solo se ve lo que cae fuera de la imagen del juego. Uno que no carga (o de más de
  8192 px) da un aviso y deja las bandas negras.
- **Guardado:** formato y franjas solo se escriben en entreno.ini si se cambian en el menú (lo que viene del entorno o del valor por defecto
  de la ventana no se fija; hasta ahora una ejecución oculta podía dejar `formato = 4:3`).
- **Menú:** F10/START/Back reabren la última pestaña en la que se cerró (sesión con el usuario); F8, siempre Mandos.

## 2. Los marcos (B)
- **Dónde:** solo en la ventana, lo primero de la lista de fondo de ImGui (cajas, paneles, tarjetas y menú encima); nunca en el EFB ni en
  las capturas canónicas. En las bandas de fuera de la imagen (formato 4:3 en una ventana ancha) y en las de dentro (16:9 con un frame de
  clase MENÚ: título, menús, selección, carteles).
- **Sin parpadeo:** se enciende con una imagen 2D a pantalla entera o un frame de MENÚ; se apaga tras 3 frames seguidos de escena a lo ancho;
  fundido de 6 y 8 frames. En «ver» (12 599 frames), ni un apagado entre logotipos, título, menús y selección.
- **El de serie, código propio:** olas seigaiha en índigo casi negro, viñeta, tramado ordenado y un filo fino (línea oscura y otra de oro
  apagado) junto a la imagen; se genera al tamaño del escritorio al arrancar. El de ejemplo de la sesión, asanoha (hoja de cáñamo). Motivos
  tradicionales; nada de arte ni código de terceros.
- **Texturas:** `aurora_imgui_add_texture` (sin parchear aurora); caché por nombre, como mucho 16 marcos por ejecución (aurora no las
  suelta); se escalan con las UV al redimensionar o con F11.
- El port **ya no escribe imgui.ini** (aurora se lo daba a ImGui desde T7.21a): `io.IniFilename = nullptr`.

## 3. El marcador estirado (A)
`gxtrad_marcador`: con 16:9, en un frame que no es de MENÚ y sin imagen 2D a pantalla entera, el HUD (regla 4 de «v5»,
docs/f7/panoramica.md §2) va **tal cual**, estirado con la imagen, como el panorámico del FIFO Player de Dolphin; lo que lee la copia de
pantalla (refracción, aura) sigue al 4:3 central para casar con la escena. `SobreMarco.hud_estirado` → `sm_hud` = la imagen entera (el
panel compacto, pegado a los bordes bajo las barras). El menú de pausa del juego también se estira, como en Dolphin.

## 4. Validación
| Prueba | Resultado |
|---|---|
| Lockstep `ven` frente a T5.80 con estirado + marco + PNG cargado + capas del visor | A 8/8 + 8/8, B 6/6 + 6/6, R 9/9 (16:9) + 9/9 (4:3) IGUAL; sin0 4/4 |
| Capturas canónicas y `_sobre.png` por defecto frente a HEAD | 4:3 23/23 y 16:9 23/23 (A); 11/11 y 4/4 (R, con un binario de HEAD) |
| Puerta golden · ctest · check.sh · estado_host | 64/64 · 79/79 y 92/92 (prueba nueva `marcos`, 90 comprobaciones) · OK · al día |
| PNG malos (truncado, CRC, no PNG, 20000 px, inexistente) y uno válido de 16384² | aviso y negras; el enorme, ahora rechazado (parche de R: tope 8192) |
| Coste de la capa | p50 9 µs, p99 64 µs |

## 5. Sesión con el usuario (13/11/26)
«ver» a 16:9 (menús con el marco, combate, el estirado en la pausa) y «jugar» (VS de SCON4 con su 8BitDo). «Se ve bien»; **el marcador,
centrado por defecto**; «el marco de serie con las olas me gusta». Pidió que F10 recuerde la pestaña (hecho).

## 6. Lo que queda
- Al entrar en el combate con el estirado, el HUD sale un frame al centro (el frame de retraso de la clase MENÚ de T7.22b).
- Un PNG cambiado en disco no se relee hasta reiniciar; más de 16 marcos distintos en una ejecución salen negros.
- `dffview` y `hsdview` (aurora sin la interfaz) siguen escribiendo `<datos>/user/imgui.ini`.
- Al pasar de un menú al combate el marco se desvanece en ~11 frames sobre la imagen 3D (lo diseñado).
