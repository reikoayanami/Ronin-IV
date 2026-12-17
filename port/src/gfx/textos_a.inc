/* RKO (15/11/26 12:09) — T8.3b (A): el catálogo de A (textos.h): entreno_menu.cpp (em_*) y entreno_asistente.cpp (ea_*). Una línea por
 * cadena:   TX(id, "en español (= lo de antes de T8.3b, byte a byte)", "in English"). Lo edita solo A.
 * Terminología inglesa: hitbox / hurtbox (las esferas de recepción), active / startup / recovery, frame advantage, throw, input history,
 * controller, button, stick, C-stick, D-pad, trigger. Las claves de mandos.ini que se citan («[jugador.N] perfil = ...») se quedan como se
 * escriben en el fichero; las entradas capturadas («sur», «izq.arriba»…) las pasa al inglés entreno_asistente.cpp (entrada_en) al dibujarlas. */
/* RKO (15/11/26 12:38) — T8.3b (R): repaso del inglés (revisor): más natural en unas pocas ayudas y valores («grayed out», «with side bars: border»,
 * «Begin» para no confundir con el botón START, «saved as one analog input»…); tabla en build/t83b/r/informe.md. El español no cambia. */

/* ---- entreno_menu.cpp: título y pestañas */
TX(em_titulo, "Entrenamiento", "Training")
TX(em_pestana_visor, "Visor", "Overlay")
TX(em_pestana_colores, "Colores", "Colors")
TX(em_pestana_mandos, "Mandos", "Controllers")
TX(em_pestana_pantalla, "Pantalla", "Display")
TX(em_pestana_sonido, "Sonido", "Sound")
TX(em_pestana_interfaz, "Interfaz", "Interface")

/* ---- entreno_menu.cpp: las filas */
TX(em_f_cajas, "Cajas de golpe y esferas", "Hitboxes and hurtboxes")
TX(em_f_panel, "Panel de frame data", "Frame data panel")
TX(em_f_historial, "Historial de entrada", "Input history")
TX(em_f_tarjetas, "Tarjetas del mando", "Controller cards")
TX(em_f_esferas_apagadas, "Esferas desactivadas", "Disabled hurtboxes")
TX(em_f_rastro, "Rastro de los frames activos", "Active frame trail")
TX(em_f_rastro_frames, "Frames del rastro", "Trail frames")
TX(em_f_acomp, "Acompañantes", "Companions")
TX(em_f_ocultar_menus, "Ocultar con los menús del juego", "Hide during game menus")
TX(em_f_compacto, "Panel compacto (sin franjas)", "Compact panel (no side bars)")
TX(em_f_proyectiles, "Cajas de los proyectiles", "Projectile hitboxes")
TX(em_f_proy_golpea, "Proyectil que golpea", "Active projectile")
TX(em_f_agarres, "Rango de agarre", "Throw range")
TX(em_f_agarre_rango, "Agarre: fuera de rango", "Throw: out of range")
TX(em_f_agarre_conecta, "Agarre: conectaría", "Throw: would connect")
TX(em_f_p1, "Color de P1", "P1 color")
TX(em_f_p2, "Color de P2", "P2 color")
TX(em_f_p3, "Color de P3", "P3 color")
TX(em_f_p4, "Color de P4", "P4 color")
TX(em_f_golpea, "Caja que golpea", "Active hitbox")
TX(em_f_ocupada, "Caja ocupada", "Inactive hitbox")
TX(em_f_relleno, "Relleno de las esferas", "Hurtbox fill")
TX(em_f_grosor, "Grosor del trazo", "Outline thickness")
TX(em_f_escala, "Tamaño del panel", "Panel size")
TX(em_f_restablecer, "Restablecer los colores", "Reset colors")
TX(em_f_formato, "Formato de la imagen", "Aspect ratio")
TX(em_f_marcador, "Marcador", "HUD")
TX(em_f_franjas, "Franjas", "Side bars")
TX(em_f_marco, "Marco", "Border")
TX(em_f_vol_general, "Volumen general", "Master volume")
TX(em_f_vol_musica, "Volumen de la música", "Music volume")
TX(em_f_silencio, "Silencio", "Mute")
TX(em_f_sin_hueco, "Música sin hueco", "Gapless music")
TX(em_f_idioma, "Idioma", "Language")
TX(em_f_tema, "Color de las ventanas", "Window color")

/* ---- entreno_menu.cpp: la ayuda de la fila seleccionada (pie) */
TX(em_a_cajas, "Cápsulas de las cajas de golpe y esferas de recepción (F3).", "Hitbox capsules and hurtbox spheres (F3).")
TX(em_a_panel, "Último movimiento, arranque / activos / recuperación y ventaja (F4).",
   "Last move: startup / active / recovery and frame advantage (F4).")
TX(em_a_historial, "Las últimas entradas de cada jugador, con sus frames (F5).", "Each player's latest inputs, with their frame counts (F5).")
TX(em_a_tarjetas, "El nombre del mando de cada jugador. Auto: con --mando.", "Each player's controller name. Auto: with --mando.")
TX(em_a_esferas_apagadas, "Las esferas que no reciben golpes ahora: en gris u ocultas.",
   "Hurtboxes that can't be hit right now: grayed out or hidden.")
TX(em_a_rastro, "Las cajas de los frames activos del último golpe, desvaneciéndose.",
   "The hitboxes of the last attack's active frames, fading out.")
TX(em_a_rastro_frames, "Cuántos frames activos dibuja el rastro como mucho.", "Maximum number of active frames shown in the trail.")
TX(em_a_acomp, "Clones, marionetas y compañeros: «acomp. N · nombre».", "Clones, puppets and partners: \"comp. N · name\".")
TX(em_a_ocultar_menus, "Sin cajas ni esferas mientras el juego tiene su menú de pausa.",
   "No hitboxes or hurtboxes while the game's pause menu is open.")
TX(em_a_compacto, "Una línea por jugador bajo las barras. Solo sin franjas negras laterales (ventana 4:3 o imagen panorámica).",
   "One line per player under the health bars. Only without black side bars (4:3 window or widescreen picture).")
TX(em_a_proyectiles, "Kunais, shuriken y técnicas a distancia: su caja, del color de su dueño y roja cuando golpea (con las cajas, F3).",
   "Kunai, shuriken and ranged jutsu: their hitbox, in the owner's color and red when it can hit (needs hitboxes, F3).")
TX(em_a_proy_golpea, "La caja de un proyectil que puede golpear. El canal A es la opacidad del relleno. A: editar el color.",
   "The hitbox of a projectile that can hit. The A channel is the fill opacity. A: edit the color.")
TX(em_a_agarres, "Sector de ±20° con el alcance del agarre de cada luchador: verde si su agarre conectaría pulsándolo ahora (con las cajas, F3).",
   "A ±20° sector with each fighter's throw reach: green if a throw input right now would connect (needs hitboxes, F3).")
TX(em_a_agarre_color, "El sector del rango de agarre. El canal A es la opacidad del relleno. A: editar el color.",
   "The throw range sector. The A channel is the fill opacity. A: edit the color.")
TX(em_a_jugador, "Esferas, tarjetas y cabecera del panel. A: editar el color.", "Hurtboxes, cards and panel header. A: edit the color.")
TX(em_a_caja_color, "El canal A es la opacidad del relleno. A: editar el color.", "The A channel is the fill opacity. A: edit the color.")
TX(em_a_relleno, "Opacidad del relleno de las esferas (0 = solo el trazo).", "Hurtbox fill opacity (0 = outline only).")
TX(em_a_grosor, "Multiplica el grosor del trazo de cajas y esferas.", "Scales the outline thickness of hitboxes and hurtboxes.")
TX(em_a_escala, "Multiplica el tamaño del panel y del historial.", "Scales the size of the panel and the input history.")
TX(em_a_restablecer, "Vuelve los colores, el relleno, el grosor y el tamaño a los de serie.",
   "Restores the colors, fill, thickness and size to their defaults.")
/* RKO (24/11/26 22:19) — T8.27 (orq): «16:9» pasa a llamarse «Panorámica» (petición del usuario): desde T8.27 sigue el aspecto de la pantalla entre 16:10 y 16:9 */
TX(em_a_formato, "Panorámica: más escenario a los lados, sin deformar; se ajusta a la pantalla (de 16:10 a 16:9). El HUD del juego queda en el 4:3 central. Se aplica al seguir el juego.",
   "Widescreen: more of the stage at the sides, undistorted; fits the screen (16:10 to 16:9). The game's HUD stays in the central 4:3. Applies on resume.")
TX(em_a_marcador, "El HUD del combate en panorámica: centrado en el 4:3 o estirado hasta los bordes, como en Dolphin. Se aplica al seguir.",
   "The fight HUD in widescreen: centered in the 4:3 area or stretched to the edges, as in Dolphin. Applies on resume.")
TX(em_a_franjas, "Lo que va a los lados de las pantallas que siguen en 4:3 (título, menús, selección): un marco o negro.",
   "What fills the sides of screens that stay 4:3 (title, menus, character select): a border or black.")
TX(em_a_marco, "El de serie o una imagen PNG 16:9 de la carpeta de marcos (SCON4_MARCOS_DIR o ~/.config/scon4/marcos/).",
   "The default one or a 16:9 PNG image from the borders folder (SCON4_MARCOS_DIR or ~/.config/scon4/marcos/).")
TX(em_a_vol_general, "El volumen de todo el sonido del port (0-100). Solo lo que se oye: el juego no lo ve.",
   "The volume of all the port's sound (0-100). Only what you hear: the game never sees it.")
TX(em_a_vol_musica, "El volumen de la música (0-100), por encima del general.", "The music volume (0-100), on top of the master volume.")
TX(em_a_silencio, "Todo callado, sin perder los volúmenes. En la pausa el port ya está callado.",
   "Mutes everything but keeps the volume levels. The port is already silent while paused.")
TX(em_a_sin_hueco, "No: como la consola (1-2 s de silencio cuando una pista vuelve a empezar). Sí: la música sigue sin el hueco.",
   "Off: like the console (1-2 s of silence when a track loops). On: the music keeps going with no gap.")
TX(em_a_idioma, "El idioma de la interfaz del port: menú, asistente, tarjetas, avisos y paneles. El texto del juego no cambia.",
   "The port's interface language: menu, wizard, cards, notices and panels. The game's own text doesn't change.")
TX(em_a_tema, "El color del menú y del asistente de mandos. Gris: el de siempre.", "The color of the menu and the controller wizard. Gray: the original look.")

/* ---- entreno_menu.cpp: los valores */
TX(em_v_si, "sí", "on")
TX(em_v_no, "no", "off")
TX(em_v_auto, "auto", "auto")
TX(em_v_en_gris, "en gris", "grayed out")
TX(em_v_ocultas, "ocultas", "hidden")
TX(em_v_solo_sin_franjas, "solo sin franjas", "only without side bars")
TX(em_v_al_seguir, "al seguir", "on resume")
TX(em_v_centrado, "centrado", "centered")
TX(em_v_estirado, "estirado", "stretched")
TX(em_v_solo_169, "solo en panorámica", "widescreen only")
TX(em_v_panoramica, "Panorámica", "Widescreen") /* RKO (24/11/26 22:19) — T8.27 (orq): el valor del selector de formato (en entreno.ini sigue siendo «16:9») */
TX(em_v_marco, "marco", "border")
TX(em_v_negras, "negras", "black")
TX(em_v_de_serie, "de serie", "default")
TX(em_v_con_franjas_marco, "con franjas: marco", "with side bars: border")
TX(em_v_no_esta, "no está", "missing")
TX(em_v_silencio, "silencio", "muted")
TX(em_v_restablecer, "Restablecer", "Reset")
/* los idiomas, cada uno en el suyo (los nombres no se traducen: así los encuentra quien no entiende el otro) */
TX(em_v_idioma_es, "Español", "Español")
TX(em_v_idioma_en, "English", "English")
/* los colores temáticos, en el orden de EntrenoOpciones.tema (eo_tema_nombre; tema.h de B) */
TX(em_v_tema_gris, "gris", "gray")
TX(em_v_tema_azul, "azul", "blue")
TX(em_v_tema_verde, "verde", "green")
TX(em_v_tema_amarillo, "amarillo", "yellow")
TX(em_v_tema_rojo, "rojo", "red")
TX(em_v_tema_naranja, "naranja", "orange")
TX(em_v_tema_rosa, "rosa", "pink")

/* ---- entreno_menu.cpp: el pie */
TX(em_pie_color, "Arriba/abajo: canal  ·  izquierda/derecha: valor  ·  A o B: terminar", "Up/down: channel  ·  left/right: value  ·  A or B: done")
TX(em_pie_mandos, "Asignar los botones de un mando, paso a paso.", "Map a controller's buttons, step by step.")
TX(em_pie_teclas, "A: cambiar  ·  B: volver  ·  LB/RB: pestaña  ·  START: cerrar  ·  ", "A: change  ·  B: back  ·  LB/RB: tab  ·  START: close  ·  ")
TX(em_pie_sin_guardar, " (sin guardar)", " (unsaved)")

/* ---- entreno_asistente.cpp (el asistente de mandos, pestaña Mandos) */
TX(ea_sin_sdl, "Este port se ha compilado sin SDL3 (SCON4_SDL=OFF): no hay mandos.", "This port was built without SDL3 (SCON4_SDL=OFF): no controller support.")
/* los pasos que son palabras (A, B, X, Y, Z, L, R y START se quedan como están en el mando) */
TX(ea_paso_stick_arriba, "stick arriba", "stick up")
TX(ea_paso_stick_abajo, "stick abajo", "stick down")
TX(ea_paso_stick_izquierda, "stick izquierda", "stick left")
TX(ea_paso_stick_derecha, "stick derecha", "stick right")
TX(ea_paso_c_arriba, "C arriba", "C up")
TX(ea_paso_c_abajo, "C abajo", "C down")
TX(ea_paso_c_izquierda, "C izquierda", "C left")
TX(ea_paso_c_derecha, "C derecha", "C right")
TX(ea_rotulo_stick, "stick", "stick")
/* las entradas capturadas (entrada_pantalla): en español, el vocabulario de mandos.ini tal cual; en inglés, sus palabras */
TX(ea_ent_sur, "sur", "south")
TX(ea_ent_este, "este", "east")
TX(ea_ent_oeste, "oeste", "west")
TX(ea_ent_norte, "norte", "north")
TX(ea_ent_izq, "izq", "L-stick")
TX(ea_ent_der, "der", "R-stick")
TX(ea_ent_izq_dir, "izq.%s", "L-stick %s")
TX(ea_ent_der_dir, "der.%s", "R-stick %s")
TX(ea_ent_arriba, "arriba", "up")
TX(ea_ent_abajo, "abajo", "down")
TX(ea_ent_izquierda, "izquierda", "left")
TX(ea_ent_derecha, "derecha", "right")
TX(ea_ent_tecla, "tecla:%s", "key:%s")
TX(ea_sin_asignar, "(sin asignar)", "(unassigned)")
/* los avisos de la lista */
TX(ea_aviso_desconectado, "El mando se ha desconectado: no se ha guardado nada.", "The controller was disconnected: nothing was saved.")
TX(ea_aviso_cancelado, "Cancelado: no se ha guardado nada.", "Canceled: nothing was saved.")
TX(ea_aviso_descartado, "Descartado: no se ha guardado nada.", "Discarded: nothing was saved.")
/* el resultado de guardar (también a stderr, siempre en español) */
TX(ea_por_escribir, "no se puede escribir el fichero", "the file can't be written")
TX(ea_por_errores, "al releerlo tiene errores", "it has errors when read back")
TX(ea_por_sin_perfil, "al releerlo no está el perfil", "the profile is missing when read back")
TX(ea_por_distinto, "el perfil releído no es el escrito", "the profile read back isn't the one written")
TX(ea_msg_no_guardado, "No se ha podido guardar: %s (%s).", "Couldn't save: %s (%s).")
TX(ea_msg_no_releido, "Guardado en %s, pero no se ha podido volver a leer: el mando sigue con el perfil de antes hasta que reinicies el port.",
   "Saved to %s, but it couldn't be read back: the controller keeps its previous profile until you restart the port.")
TX(ea_donde_puerto, "sigue en P%d", "stays on P%d")
TX(ea_donde_sin, "no tiene puerto (START para jugar)", "has no port (START to play)")
TX(ea_msg_ok, "Guardado el perfil «%s» en %s (solo esa sección) y releído: «%s» %s y juega con el perfil nuevo al seguir.",
   "Saved profile \"%s\" to %s (only that section) and read it back: \"%s\" %s and plays with the new profile on resume.")
TX(ea_msg_otro, "Guardado el perfil «%s» en %s, pero a «%s» le toca otro perfil (%s), con más prioridad ([jugador.N] perfil = ... o guid): cámbialo a mano en mandos.ini.",
   "Saved profile \"%s\" to %s, but \"%s\" gets another profile (%s) with higher priority ([jugador.N] perfil = ... or guid): change it by hand in mandos.ini.")
TX(ea_ninguno, "ninguno", "none")
/* LISTA */
TX(ea_lista_titulo, "Asignar los botones de un mando", "Map a controller's buttons")
TX(ea_lista_fichero, "Fichero: %s", "File: %s")
TX(ea_lista_vacia, "No hay ningún mando conectado: conecta uno. (El teclado se cambia a mano en mandos.ini.)",
   "No controller connected: plug one in. (To change the keyboard, edit mandos.ini by hand.)")
TX(ea_col_puerto, "Puerto", "Port")
TX(ea_col_mando, "Mando", "Controller")
TX(ea_col_perfil, "Perfil", "Profile")
TX(ea_de_serie, " (de serie)", " (default)")
TX(ea_lista_pie, "A: asignar el mando elegido   ·   B: volver", "A: map the selected controller   ·   B: back")
/* PREPARADO */
TX(ea_prep_mando, "Mando: %s  (%04x:%04x)", "Controller: %s  (%04x:%04x)")
TX(ea_prep_sin_puerto, "sin puerto", "no port")
TX(ea_prep_gamepad, "gamepad: los botones se guardan por posición (sur, oeste...)", "gamepad: buttons are saved by position (south, west...)")
TX(ea_prep_crudo, "en crudo: los botones se guardan por número (b3, h0.arriba...)", "raw: buttons are saved by number (b3, h0.up...)")
TX(ea_prep_reescribe, "Se reescribe su perfil «%s» en %s: solo esa sección, con los botones nuevos; se quedan su zona muerta, su umbral y sus demás ajustes. El resto del fichero no cambia.",
   "Its profile \"%s\" in %s will be rewritten: only that section, with the new buttons; its dead zone, threshold and other settings are kept. The rest of the file doesn't change.")
TX(ea_prep_nuevo, "Se guarda como perfil nuevo «%s» en %s: solo esa sección; el resto del fichero no cambia.",
   "It will be saved as a new profile \"%s\" in %s: only that section; the rest of the file doesn't change.")
TX(ea_prep_pasos, "16 pasos: A, B, X, Y, Z, L, R, START y las cuatro direcciones del stick y del stick C. En cada paso suelta todo y pulsa lo que quieras para ese botón; si no pulsas nada en %d s, se queda sin asignar.",
   "16 steps: A, B, X, Y, Z, L, R, START and the four directions of the stick and the C-stick. At each step, release everything and press whatever you want for that button; if you press nothing within %d s, it stays unassigned.")
TX(ea_prep_aviso, "Mientras asignas, todo lo que pulses en este mando es del asistente. Con otro mando o con el teclado: B cancela, izquierda deshace el último paso, derecha salta este.",
   "While mapping, everything you press on this controller goes to the wizard. With another controller or the keyboard: B cancels, left undoes the last step, right skips this one.")
TX(ea_empezar, "Empezar", "Begin")
TX(ea_volver, "Volver", "Back")
/* CAPTURANDO */
TX(ea_capt_paso, "Paso %d de %d", "Step %d of %d")
TX(ea_capt_suelta, "Suelta todo...", "Release everything...")
TX(ea_capt_pulsa, "Pulsa: %s", "Press: %s")
TX(ea_capt_se_salta, "se salta en %.0f s", "skipping in %.0f s")
TX(ea_capt_sin_asignar, "%s: sin asignar", "%s: unassigned")
TX(ea_capt_repetida, "¡ya asignada a %s!", "already assigned to %s!")
TX(ea_capt_pie, "Con otro mando o el teclado: B cancela · izquierda deshace · derecha salta",
   "With another controller or the keyboard: B cancels · left undoes · right skips")
/* REVISAR */
TX(ea_rev_titulo, "Repasa lo asignado", "Review the mapping")
TX(ea_rev_pie, "A en un paso: repetirlo · B: descartar", "A on a step: redo it · B: discard")
TX(ea_rev_stick, "El stick se guarda entero (analógico) y la cruceta del mando también lo mueve.",
   "The stick is saved as one analog input, and the controller's D-pad moves it too.")
TX(ea_rev_c, "El stick C se guarda entero (analógico).", "The C-stick is saved as one analog input.")
TX(ea_rev_guardar, "Guardar en mandos.ini", "Save to mandos.ini")
TX(ea_rev_descartar, "Descartar", "Discard")
/* HECHO */
TX(ea_hecho_bien, "Hecho", "Done")
TX(ea_hecho_mal, "Atención", "Warning")
TX(ea_hecho_pie, "A o B: volver a la lista", "A or B: back to the list")

/* ---- RKO (20/11/26 06:59) — T8.17 (C): el volumen de los efectos, «Salir del port» y el aviso del sonido apagado */
TX(em_f_vol_efectos, "Volumen de los efectos", "Effects volume")
TX(em_a_vol_efectos, "El volumen de los efectos y las voces del juego (0-100), por encima del general.",
   "The volume of the game's sound effects and voices (0-100), on top of the master volume.")
TX(em_v_sin_sonido, "sonido apagado", "sound is off")
TX(em_a_sin_sonido, "El sonido está apagado en esta sesión (SCON4_SONIDO=0 o sin salida de audio): estas opciones no hacen nada.",
   "Sound is off in this session (turned off at startup, or no audio output): these options do nothing.")
TX(em_f_mono, "Salida mono", "Mono output")
TX(em_a_mono, "No: estéreo, como la consola. Sí: los dos canales juntos, para un solo altavoz o un oído. El juego no lo ve.",
   "Off: stereo, like the console. On: both channels together, for one speaker or one ear. The game never sees it.")
TX(em_f_salir, "Salir del port", "Quit the port")
TX(em_a_salir, "Cierra el port como al cerrar la ventana: guarda las opciones y la tarjeta de memoria.",
   "Closes the port as if you closed the window: saves the options and the memory card.")
TX(em_v_salir, "Salir", "Quit")
TX(em_v_seguro, "¿Seguro?", "Are you sure?")
TX(em_v_salir_si, "Sí, salir", "Yes, quit")
TX(em_v_salir_no, "No", "Cancel")
TX(em_pie_salir, "A o Intro: salir del port  ·  B o Esc: no salir", "A or Enter: quit the port  ·  B or Esc: stay")
/* RKO (24/11/26 19:31) — T8.27 (A): la pregunta sola de Back+Start mantenidos (entreno_menu.cpp, M.dialogo) */
TX(em_d_salir, "¿Salir del port?", "Quit the port?")
TX(em_v_salir_atajo, "o Back+Start 2 s", "or hold Back+Start 2 s") /* al lado del botón «Salir» de la fila de arriba */

/* ---- RKO (12/12/26 12:48) — T10.10: entreno_menu.cpp, la pestaña Red (partida en red por la LAN; ADR 009) */
TX(em_pestana_red, "Red", "Network")
TX(em_f_red_este, "Este PC", "This PC") /* RKO (12/12/26 18:17) — T10.11b: el nombre y la IP (antes, «IP de este PC») */
TX(em_f_red_puerto, "Puerto", "Port")
TX(em_f_red_retardo, "Retardo (frames)", "Delay (frames)")
TX(em_f_red_crear, "Crear partida", "Host a match")
TX(em_f_red_ip, "IP del otro PC", "Other PC's IP")
TX(em_f_red_unirse, "Unirse por IP", "Join by IP") /* T10.11b: antes «Unirse a la partida» (ahora también se elige de la lista) */
TX(em_v_red_crear, "Crear", "Host")
TX(em_v_red_unirse, "Unirse", "Join")
TX(em_v_red_sin_red, "sin red", "no network")
TX(em_v_red_sin_ip, "primero, la IP", "enter the IP first")
TX(em_a_red_este, "El nombre y la IP de este PC. Quien busque partidas verá la tuya; si no le sale, dile la IP.",
   "This PC's name and IP. Players searching will see your match; if not, tell them the IP.")
TX(em_a_red_puerto, "El puerto UDP de la partida: el mismo en los dos PC. Si creas tú, el cortafuegos de este PC tiene que dejarlo pasar.",
   "The match's UDP port: the same on both PCs. If you host, this PC's firewall must let it through.")
TX(em_a_red_retardo, "Frames de retardo de la entrada: con más, el juego va más suave si la red falla; con menos, responde antes. Manda el del que crea (2 en casa).",
   "Input delay in frames: more is smoother on a bad network, less responds faster. The host's value is used (2 at home).")
TX(em_a_red_crear, "Cierra esta partida y abre el port otra vez esperando al otro jugador (2 min como mucho). Guarda opciones y tarjeta.",
   "Closes this game and reopens the port waiting for the other player (2 min at most). Saves options and memory card.")
TX(em_a_red_ip, "A: editar con el mando (izquierda/derecha, el número; arriba/abajo, su valor; A o B, terminar). Con el ratón y el teclado, se escribe.",
   "A: edit with the controller (left/right pick a number, up/down change it, A or B finish). With mouse and keyboard, type it.")
TX(em_a_red_unirse, "Cierra esta partida y abre el port otra vez conectado a esa IP y ese puerto. Guarda opciones y tarjeta.",
   "Closes this game and reopens the port connected to that IP and port. Saves options and memory card.")

/* ---- RKO (12/12/26 18:17) — T10.11b: entreno_menu.cpp, la lista de partidas de la LAN en la pestaña Red */
TX(em_f_red_lista, "Partidas en tu red", "Matches on your network")
TX(em_v_red_buscando, "buscando…", "searching…")
TX(em_v_red_retardo, "retardo", "delay")
TX(em_v_red_otra_version, "otra versión del port", "different port version")
TX(em_v_red_otra_iso, "otra ISO", "different ISO")
TX(em_v_red_otras_opciones, "otras opciones (sonido…)", "different options (sound…)")
TX(em_v_red_otro_protocolo, "otra versión de la red", "different network version")
TX(em_a_red_lista, "Las partidas de tu red que esperan jugador salen aquí solas. Si no sale la del otro PC, únete por IP.",
   "Matches on your network waiting for a player show up here. If the other PC's doesn't, join by IP.")
TX(em_a_red_partida, "A: unirse a esta partida. Cierra esta y abre el port otra vez conectado a ella. Guarda opciones y tarjeta.",
   "A: join this match. Closes this game and reopens the port connected to it. Saves options and memory card.")
TX(em_a_red_partida_no, "Esta partida no se puede jugar desde este PC: los dos necesitan el mismo port, la misma ISO y las mismas opciones de sonido.",
   "This match can't be played from this PC: both need the same port, the same ISO and the same sound options.")
