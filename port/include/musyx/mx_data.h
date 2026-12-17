/* RKO (18/11/26 20:31) — T8.9 (A): prototipos del C del port de synthdata.c y s_data.c (port/src/musyx/), con la convención de
 * mx_hw.h: punteros que la función desreferencia → puntero del host (DP); direcciones que solo se guardan o se pasan → u32 de consola;
 * los id, u16 como en libs/musyx (el asm hace clrlwi). Los «bool» de MusyX (unsigned long) son u32. */
#ifndef SCON4_MUSYX_MX_DATA_H
#define SCON4_MUSYX_MX_DATA_H

#include "musyx/mx_tipos.h"

/* ---- synthdata.c (A) ---- */
u32 dataInsertKeymap(u16 cid, u32 keymapdata);
u32 dataRemoveKeymap(u16 sid);
u32 dataInsertLayer(u16 cid, u32 layerdata, u16 size);
u32 dataRemoveLayer(u16 sid);
u32 dataInsertCurve(u16 cid, u32 curvedata);
u32 dataRemoveCurve(u16 sid);
u32 dataInsertSDir(SDIR_DATA* sdir, u32 smp_data);
u32 dataRemoveSDir(SDIR_DATA* sdir);
u32 dataAddSampleReference(u16 sid, ARAMInfo* aramInfo);
u32 dataRemoveSampleReference(u16 sid, ARAMInfo* aramInfo);
u32 dataInsertFX(u16 gid, FX_TAB* fx, u16 fxNum);
u32 dataRemoveFX(u16 gid);
u32 dataInsertMacro(u16 mid, u32 macroaddr);
u32 dataRemoveMacro(u16 mid);
s32 maccmp_801E9820(void* p1, void* p2);   /* locales del DOL (maccmp, smpcmp…): los comparadores de sndBSearch */
u32 dataGetMacro(u16 mid);
s32 smpcmp_801E98BC(void* p1, void* p2);
s32 dataGetSample(u16 sid, SAMPLE_INFO* newsmp);
s32 curvecmp_801E99FC(void* p1, void* p2);
u32 dataGetCurve(u16 cid);
u32 dataGetKeymap(u16 cid);
s32 layercmp_801E9AC4(void* p1, void* p2);
u32 dataGetLayer(u16 cid, gu16* n);
s32 fxcmp_801E9B50(void* p1, void* p2);
FX_TAB* dataGetFX(u16 fid);
void dataInit(u32 smpBase, u32 smpLength);

/* ---- s_data.c (A) ---- */
void dataInitStack(u32 aramBase, u32 aramSize);
void InsertData_801F1A9C(u16 id, POOL_DATA* data, u8 dataType, u32 remove);   /* local del DOL (InsertData) */
u32 sndPushGroup(void* prj_data, u16 gid, void* samples, void* sdir, void* pool);
u32 sndPopGroup(void);

#endif
