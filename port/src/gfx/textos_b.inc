/* RKO (15/11/26 12:09) — T8.3b (A, esqueleto para B): el catálogo de B (textos.h): interfaz.cpp, visor_paneles.cpp, visor_sobre.cpp,
 * sobre_soft.cpp y sobre.h. Una línea por cadena:   TX(iz_algo, "en español", "in English")
 * Prefijo del id = el de su fichero (iz_, vp_, vs_, ss_…). Lo edita solo B. */
/* RKO (15/11/26 12:38) — T8.3b (R): repaso del inglés (revisor): «SU»/«su» = startup (la abreviatura habitual; test_textos la admite solo en esos
 * ids), «x y z» como en español, «LAST» (con «LAST MOVE», «ongoing · action N» se montaba encima en el panel de 104 de ancho) y
 * «frame advance» (el término de los modos de entrenamiento). El español no cambia. */
/* RKO (15/11/26 12:14) — T8.3b (B): las cadenas de B. El español, byte a byte lo de antes de T8.3b. Terminología del inglés: la del menú de A
 * (hitbox / hurtbox, throw, startup / active / recovery, input, companion = acompañante) y la de los juegos de lucha (on hit / on block,
 * whiff, hitstun, blockstun). */

/* ---- interfaz.cpp: tarjetas del mando y rótulo de la pausa */
TX(iz_pulsa_start, "pulsa START", "press START")
TX(iz_desconectado, "desconectado", "disconnected")
TX(iz_pausa, "PAUSA", "PAUSED")
TX(iz_pausa_ayuda, "frame %u  ·  seguir: F1  ·  un frame: RB / F2  ·  menú: Back / START / F10",
   "frame %u  ·  resume: F1  ·  frame advance: RB / F2  ·  menu: Back / START / F10")
/* los nombres que pone el port (mandos.c, entrada_sdl.c) a lo que no trae nombre propio; los de mandos.ini y los de los mandos, tal cual */
TX(iz_teclado, "teclado", "keyboard")
TX(iz_teclado_serie, "teclado (de serie)", "keyboard (default)")
TX(iz_gamepad_serie, "gamepad (de serie)", "gamepad (default)")

/* ---- visor_paneles.cpp: el panel de estado y frame data */
TX(vp_libre, "LIBRE", "CAN ACT")
TX(vp_no_libre, "NO LIBRE", "CAN'T ACT")
TX(vp_golpe, "golpe", "hit")
TX(vp_bloqueo, "bloqueo", "block")
TX(vp_cpu, "CPU", "CPU")
TX(vp_vida, "VIDA", "HEALTH")
TX(vp_guardia, "GUARDIA", "GUARD")
TX(vp_chakra, "CHAKRA", "CHAKRA")
TX(vp_hit_blk, "hit %d  blk %d", "hit %d  blk %d")
TX(vp_hitstun_blockstun, "hitstun %d  blockstun %d", "hitstun %d  blockstun %d")
TX(vp_hitstun, "hitstun", "hitstun")
TX(vp_hit, "hit", "hit")
TX(vp_blockstun, "blockstun", "blockstun")
TX(vp_blk, "blk", "blk")
TX(vp_ultimo, "ÚLTIMO", "LAST")
TX(vp_en_curso, "en curso · ", "ongoing · ")
TX(vp_accion, "%sacc. %d", "%saction %d")
TX(vp_dano, "daño %s", "damage %s")
TX(vp_ventaja_en, "ventaja en %s", "advantage on %s")
TX(vp_en, "en %s", "on %s")
TX(vp_no_toco, "no tocó", "whiffed")
TX(vp_arranque, "arranque", "startup")
TX(vp_arr, "ARR", "SU")
TX(vp_activos, "activos", "active")
TX(vp_act, "ACT", "ACT")
TX(vp_recup, "recup.", "recov.")
TX(vp_rec, "REC", "REC")
/* la línea compacta (4:3) */
TX(vp_arr_c, "arr", "su")
TX(vp_act_c, "act", "act")
TX(vp_rec_c, "rec", "rec")
/* el historial de entrada */
TX(vp_entrada, "ENTRADA", "INPUT")
TX(vp_frames, "frames", "frames")
/* los acompañantes (la corta, si la larga no cabe) */
TX(vp_acomp, "acomp. %d · %s  acc. %d  vida %d%s", "comp. %d · %s  action %d  health %d%s")
TX(vp_acomp_corto, "acomp. %d · %s a%d v%d%s", "comp. %d · %s a%d h%d%s")
TX(vp_golpea, "  GOLPEA", "  ACTIVE")
TX(vp_golpea_corto, " G", " A")
/* lo secundario del panel entero: las líneas de visor2d_panel (port/src/visor/visor2d.c) que no van ya arriba; en español, idénticas a
 * las suyas (visor_paneles.cpp las compone igual) */
TX(vp_sec_accion, "accion %d (pedida %d)  frame %s  vel %.2f", "action %d (requested %d)  frame %s  vel %.2f")
TX(vp_sec_caja, "caja: espera %s  dur %s  %s", "hitbox: wait %s  dur %s  %s")
TX(vp_sec_sin_caja, "caja: -", "hitbox: -")
TX(vp_sec_golpea, "GOLPEA", "ACTIVE")
TX(vp_sec_activa, "activa (aturd 0)", "active (stun 0)")
TX(vp_sec_ocupada, "ocupada", "inactive")
TX(vp_sec_dano, "      dano %d  aturd %d  guardia %d  (%d cajas)", "      dmg %d  stun %d  guard %d  (%d hitboxes)")
TX(vp_sec_pos, "x %.1f  y %.1f  z %.1f  esferas %d (%d off)", "x %.1f  y %.1f  z %.1f  hurtboxes %d (%d off)")

/* ---- visor_sobre.cpp: la etiqueta del alcance del agarre */
TX(vs_agarra, "AGARRA %.1f/%.1f", "THROW %.1f/%.1f")
TX(vs_lejos, "lejos %.1f/%.1f", "too far %.1f/%.1f")
TX(vs_angulo, "ángulo %d°", "angle %d°")
TX(vs_no_agarrable, "no agarrable", "unthrowable")
TX(vs_no_aire, "no está en el aire", "not airborne")
TX(vs_aire, "en el aire / agachado", "airborne / crouching")

/* ---- RKO (12/12/26 12:48) — T10.10: red_pantalla.cpp, la espera y el aviso de la partida en red (ADR 009) */
TX(rp_esperando, "Esperando al otro jugador…", "Waiting for the other player…")
TX(rp_conectando, "Conectando con el otro PC…", "Connecting to the other PC…")
TX(rp_tarjeta, "Pasando la tarjeta de memoria…", "Sending the memory card…")
TX(rp_este_pc, "Este PC: %s, puerto %u", "This PC: %s, port %u")
TX(rp_otro_pc, "El otro PC: %s", "The other PC: %s")
TX(rp_retardo, "Retardo: %d frames", "Delay: %d frames")
TX(rp_cortafuegos, "Si Windows pregunta por el cortafuegos, permite el acceso. Si no ves su aviso, sal de la pantalla completa (F11).",
   "If Windows asks about the firewall, allow access. If you can't see its prompt, leave full screen (F11).")
TX(rp_cancelar, "Cancelar", "Cancel")
TX(rp_pie_cancelar, "B o Esc: cancelar y volver al port sin red", "B or Esc: cancel and go back to the port without network")
TX(rp_no_se_juega, "No se juega en red", "The network match can't start")
TX(rp_terminada, "Partida en red terminada", "Network match over")
TX(rp_detalle, "Lo que ha pasado (la consola dice lo mismo):", "What happened (also printed on the console, in Spanish):")
TX(rp_aceptar, "Aceptar", "OK")
TX(rp_pie_aceptar, "A o Intro: volver al port sin red", "A or Enter: go back to the port without network")
