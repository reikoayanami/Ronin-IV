/* RKO (11/12/26 06:53) — T9.18b (C): EL LOCKSTEP CON EL CÓDIGO DE LA APP (scon4, SCON40000: los tres hilos de app_juego.c, el sonido vivo de app_b.c).
 * Interfaz acordada en build/t918b/AVISOS.md (C 06:43, A 06:50): A llama a estas dos (débiles en app_juego.c: sin app_lockstep.c nada cambia).
 *
 * Se enciende con ux0:data/scon4/pruebas/app_lockstep.txt, una línea «nombre frames heap» (# = comentario), p. ej. «sg4_vscom 3000 60»:
 *   - la tabla del mando de ux0:data/scon4/esc/<nombre>.tsv (la del banco: T5.80) en vez del mando vivo (SCON4_PAD_REPLAY; fuera SCON4_PAD_LIVE);
 *   - SCON4_PAD_LOG = ux0:data/scon4/registros/<nombre>.LS.app3h.frames con el hash del montón cada «heap» frames (SCON4_PAD_HEAP);
 *   - SCON4_MAX_FRAMES = frames (el juego sale con 4 al llegar, como el banco).
 * La app va siempre con sonido: se compara con la referencia «con sonido» (build/ref_t918a/sonido = ref/<nombre>.LS.frames del banco) con
 * build/t918b/c/aparato/compara.py. Lo que la app deja de hacer (sin .ini, tarjeta, menú ni mando vivo) lo hace A al ver appl_activo().
 * Sin el fichero, o con una línea mala o sin la tabla, appl_activo() = 0 (la app como siempre) y el motivo queda en
 * registros/lockstep_entorno.txt. Solo la Vita (en el PC, el lockstep es tools/verify/lockstep.sh). */
#ifndef SCON4_VITA_APP_LOCKSTEP_H
#define SCON4_VITA_APP_LOCKSTEP_H
#include <stdio.h>

/* 1 si pruebas/app_lockstep.txt existe, se entiende y está su tabla; lo lee una sola vez (la primera llamada) */
int appl_activo(void);
/* pone el entorno del lockstep (tras el bloque de setenv de app_juego.c) y escribe en reg (si no es NULL) qué ha puesto */
void appl_entorno(FILE* reg);

#endif
