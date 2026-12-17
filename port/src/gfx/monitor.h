/* RKO (11/11/26 14:09) — T7.20 (B): el modo del monitor mientras se juega (ADR 006, «Ritmo con el monitor de 99,65 Hz sin VRR»:
 * una opción del port pasa el monitor a su modo de 59,94 Hz para el vsync perfecto). SCON4_VENTANA_MONITOR (ventana.c, USO).
 *
 * QUÉ HACE. Con Hyprland (HYPRLAND_INSTANCE_SIGNATURE) y la ventana visible, antes de crear la ventana: elige el monitor (el de
 * la ventana si `hyprctl clients -j` ya la lista por el pid; si no, el enfocado, que es donde Hyprland abre la ventana nueva; si
 * no hay ninguno enfocado y solo hay uno, ese), lee su configuración (`hyprctl monitors -j`: nombre, resolución, refresco,
 * posición, escala, transformación, profundidad de color, gestión de color), comprueba que tiene un modo de ≈HZ a esa misma
 * resolución y lo pone EN CALIENTE con `hyprctl keyword monitor <regla>` (en tiempo de ejecución: nunca se escribe ni se lee
 * ningún fichero de ~/.config/hypr ni de Omarchy; un `hyprctl reload` o el siguiente arranque de Hyprland vuelven a la regla
 * del usuario). Comprueba con `monitors -j` que el refresco ha cambiado; si no, lo devuelve ya y no hace nada más.
 *
 * LA RESTAURACIÓN, POR CUALQUIER CAMINO. La regla de antes (la misma resolución, posición, escala…, con el refresco de antes) se
 * vuelve a poner:
 *  - al salir normalmente o con error (exit → mon_restaurar, que ventana.c registra con atexit tras el cambio): espera a que esté
 *    hecha antes de seguir, así que el monitor está como estaba cuando el proceso termina;
 *  - si el proceso muere sin pasar por exit (SIGINT/Ctrl+C, SIGTERM, SIGKILL, abort, violación de segmento): un proceso GUARDIÁN
 *    hijo, creado justo antes del cambio, espera en un socket (socketpair) y, cuando el padre muere (el núcleo cierra su extremo:
 *    lee fin de fichero), restaura y termina. Va en su propia sesión (setsid: el Ctrl+C del terminal no le llega), ignora
 *    SIGINT/SIGHUP/SIGQUIT/SIGPIPE y con SIGTERM restaura y sale. Cierra todos los descriptores del padre (Wayland, Vulkan, la ISO)
 *    salvo el socket y el cerrojo, y tras el fork solo hace llamadas al sistema seguras en señales (read, fork, execve, waitpid,
 *    write, _exit) sobre órdenes ya preparadas por el padre;
 *  - si muere el guardián (kill -9), el padre restaura él mismo al salir;
 *  - si mueren los dos con SIGKILL, nadie puede: el monitor se queda en ≈HZ hasta que el usuario lo cambie (`hyprctl reload`
 *    vuelve a su configuración). Es el único caso sin cubrir.
 * Un CERROJO por sesión de Hyprland (un socket abstracto de Linux «scon4-monitor:<firma de Hyprland>», sin fichero; lo suelta el
 * núcleo al morir quien lo tiene) lo tienen el padre y el guardián mientras el monitor está cambiado: otro scon4-core que quiera
 * cambiar un monitor espera (hasta 5 s) a que la restauración termine antes de leer la configuración, para no tomar el 59,94 por
 * «lo de antes» (sesiones seguidas, con el guardián aún restaurando).
 *
 * Si no es Hyprland, no hay ese modo, hyprctl falla o tarda (3 s), el monitor está duplicado o el cerrojo no llega: aviso claro
 * en stderr y se sigue sin cambiar nada (MON_NADA). PRUEBAS sin tocar el monitor: SCON4_HYPRCTL=/ruta/al/falso sustituye a
 * `hyprctl` (port/tests/hyprctl_falso.py; prueba monitor_hyprctl). Solo Linux/POSIX (fork, socketpair, posix_spawn, socket
 * abstracto), como el resto del host de la ventana (ADR 005); nada de esto llega al juego. */
#ifndef SCON4_GFX_MONITOR_H
#define SCON4_GFX_MONITOR_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum MonResultado {
    MON_NADA = 0,     /* no se ha cambiado nada (no es Hyprland, sin ese modo, fallo…): el aviso ya está en stderr */
    MON_YA = 1,       /* el monitor ya estaba a ≈HZ: nada que restaurar */
    MON_CAMBIADO = 2, /* cambiado: mon_restaurar (o el guardián) lo devuelve */
} MonResultado;

typedef struct MonInfo {
    char nombre[64];      /* el del monitor en Hyprland = el conector DRM («DP-3») */
    int id;               /* id de Hyprland */
    int ancho, alto;
    double hz_antes, hz;  /* refresco antes y después (monitors -j) */
    char regla_antes[256]; /* `hyprctl keyword monitor` de la restauración */
    char regla[256];       /* la del cambio (vacía si MON_YA) */
} MonInfo;

/* «59.94», «59,94» o «1» (= 59,94) → hz; 0 si no vale (o «0»). */
double mon_leer_hz(const char* s);

/* Pasa el monitor a su modo de ≈hz (|Δ| ≤ 0,015 Hz) a la misma resolución. Antes de crear la ventana, desde el hilo principal.
 * Rellena info (si no es NULL) también con MON_YA. Llamarla una sola vez por proceso. */
MonResultado mon_activar(double hz, MonInfo* info);

/* Devuelve el monitor a como estaba y espera a que esté hecho (por el guardián; si no está, aquí). Idempotente; no hace nada si
 * no se cambió. En la pila del host (ventana.c la llama con gos_host_call desde su atexit). */
void mon_restaurar(void);

/* Con la ventana ya en pantalla: ¿está en el monitor cambiado? (`hyprctl clients -j`, por el pid). 1 sí, 0 no (aviso en stderr),
 * -1 no se sabe (aún no la lista o hyprctl falla). Solo informa. */
int mon_comprobar_ventana(void);

/* pid del guardián (para las pruebas); 0 si no hay */
int mon_guardian(void);

#ifdef __cplusplus
}
#endif
#endif
