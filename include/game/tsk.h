/* RKO (26/09/26 22:05) — T5.16: API del planificador de tareas (game/tsk.c). Las tareas reciben (datos, mensaje);
 * sus funciones se pasan con GFNP() y se guardan como punteros de consola. */
#ifndef GAME_TSK_H
#define GAME_TSK_H
#include "game/cxx.h"
#include "guest/gmem.h"

EXTERN_C_BEGIN
void TsksExec(int from, int to);
void TskExec(void* head);
int TskSendMsg(int msg);
int TskSendMsgTOT(int prio, int msg, int cnt);
int TskSendMsgCnt(int msg, int cnt);
int TskSendMsgFunc(void* data, int msg);
void TskReciveMsg(void);
void TskExecFunc(void* data);
void TskFree(void* data);
void* TskSetPrevMalloc(int prio, void* fn, u32 size); /* al final de la prioridad */
void* TskSetNextMalloc(int prio, void* fn, u32 size); /* al principio */
void* fn_80015004(int prio, void* fn, u32 size);      /* con M_Alloc_Full */
EXTERN_C_END
#endif
