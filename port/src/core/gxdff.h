/* RKO (24/10/26 19:11) — T7.10: el volcado .dff de la FIFO del port desde scon4-core (gxdff.c). Esqueleto del orquestador; lo completa el
 * agente del límite de frame (A1): variables SCON4_GXFIFO_DFF / SCON4_GXFIFO_DFF_FRAMES, documentadas en docs/manual.html. */
/* RKO (24/10/26 19:23) — T7.10 (A1): completado. Las variables, en la cabecera de gxdff.c. */
#ifndef PORT_CORE_GXDFF_H
#define PORT_CORE_GXDFF_H

/* Lee las variables del volcado .dff. Llamar después de gxfifo_entorno() y gxdiag_entorno(). Devuelve 0, o 2 con un mensaje.
 * RKO (24/10/26 19:23) — T7.10 (A1): pone también el contexto de las líneas de SCON4_GXFIFO_LOG con el límite de copia (frame
 * lógico y escena), haya volcado o no. */
int gxdff_entorno(void);

/* RKO (24/10/26 19:23) — T7.10 (A1): para el manejador de señales de scon4-core (on_fatal), antes del informe de UNIMPL. Fuera
 * del escritor, termina el .dff (queda válido con los frames grabados hasta ahí) y devuelve 0. Si la señal llega mientras el
 * escritor trabaja en un frame: con SIGTERM o SIGINT apunta la señal y devuelve 1 (el manejador debe volver sin más: al acabar
 * ese frame, gxdff cierra el .dff y la vuelve a lanzar); con cualquier otra (un fallo, quizá dentro del escritor) no lo toca,
 * avisa y devuelve 0. */
int gxdff_senal(int sig);

#endif
