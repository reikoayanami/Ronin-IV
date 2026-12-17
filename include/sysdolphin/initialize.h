/* RKO (26/09/26 21:16) — T5.11: HSD (sysdolphin) initialize.c: arranque de HSD, XFB/FIFO de GX, heap de HSD y
 * callbacks de memoria. Decomp propio (doldecomp/kar solo como referencia de nombres, sin copiar código: T3.6). */
#ifndef SYSDOLPHIN_INITIALIZE_H
#define SYSDOLPHIN_INITIALIZE_H
#include "game/sdk.h"
#include "guest/gmem.h"

typedef struct DISC_STRUCT GXRenderModeObj {
    u32 viTVmode;           /* 0x00 */
    u16 fbWidth;            /* 0x04 */
    u16 efbHeight;          /* 0x06 */
    u16 xfbHeight;          /* 0x08 */
    u16 viXOrigin;          /* 0x0A */
    u16 viYOrigin;          /* 0x0C */
    u16 viWidth;            /* 0x0E */
    u16 viHeight;           /* 0x10 */
    u8 pad12[2];
    u32 xFBmode;            /* 0x14 */
    u8 field_rendering;     /* 0x18 */
    u8 aa;                  /* 0x19 */
    u8 sample_pattern[12][2]; /* 0x1A */
    u8 vfilter[7];          /* 0x32 */
    u8 pad39[3];
} GXRenderModeObj;
GMEM_ASSERT_SIZE(GXRenderModeObj, 0x3C);

/* reparto de la memoria (lbl_8024B1A4; lo que HSD_GetCurrentRenderPass devuelve según el mapa) */
typedef struct DISC_STRUCT HSD_MemReport {
    u32 total;          /* 0x00 memoria física */
    u32 system;         /* 0x04 fuera de la arena */
    u32 xfb;            /* 0x08 */
    u32 gxfifo;         /* 0x0C */
    u32 heap;           /* 0x10 */
    u8 unk14[8];
} HSD_MemReport;
GMEM_ASSERT_SIZE(HSD_MemReport, 0x1C);

typedef struct DISC_STRUCT GXColor {
    u8 r, g, b, a;
} GXColor;

/* estado de vídeo que se pasa a HSD_VIInit */
typedef struct DISC_STRUCT HSD_VIStatus {
    GXRenderModeObj rmode;  /* 0x00 */
    s32 black;              /* 0x3C */
    u8 vf;                  /* 0x40 filtro vertical en la copia */
    u8 pad41[3];
    s32 gamma;              /* 0x44 */
    GXColor clear_clr;      /* 0x48 */
    u32 clear_z;            /* 0x4C */
    u8 update_clr;          /* 0x50 */
    u8 update_alpha;        /* 0x51 */
    u8 update_z;            /* 0x52 */
    u8 pad53;
} HSD_VIStatus;
GMEM_ASSERT_SIZE(HSD_VIStatus, 0x54);

typedef struct DISC_STRUCT GXLightObj {
    u8 data[0x40];
} GXLightObj;

/* RKO (26/09/26 21:49) — T5.14: estado de vídeo de HSD (video.c, lbl_8024B1C0). 3 XFB con estado:
 * 0 sin XFB, 2 libre, 3 dibujando, 4 dibujado, 5 esperando, 6 listo para mostrar, 7 en pantalla, 8 copia del EFB. */
typedef struct DISC_STRUCT HSD_VIStatusChg {
    HSD_VIStatus vis;       /* 0x00 */
    u8 chg;                 /* 0x54 hay que reconfigurar VI */
    u8 pad55[3];
} HSD_VIStatusChg;
typedef struct DISC_STRUCT HSD_XFB {
    u32 addr;               /* 0x00 */
    s32 status;             /* 0x04 */
    HSD_VIStatusChg vi;     /* 0x08 estado de VI con que se dibujó */
} HSD_XFB;
typedef struct DISC_STRUCT HSD_EFB {
    s32 status;             /* 0x00 1 = pendiente de copiar (modo de un solo XFB) */
    HSD_VIStatusChg vi;     /* 0x04 */
} HSD_EFB;
typedef struct DISC_STRUCT HSD_VIData {
    HSD_VIStatusChg current; /* 0x000 */
    HSD_XFB xfb[3];          /* 0x058 */
    HSD_EFB efb;             /* 0x178 */
    s32 nb_xfb;              /* 0x1D4 */
    DISC_PTR(void) pre_cb;   /* 0x1D8 callbacks del juego (GFN) */
    DISC_PTR(void) post_cb;  /* 0x1DC */
    s32 dd_waiting;          /* 0x1E0 esperando GXDrawDone */
    s32 dd_arg;              /* 0x1E4 XFB de la copia en curso (-1 = EFB) */
    DISC_PTR(void) dd_cb;    /* 0x1E8 */
    s32 fps_period;          /* 0x1EC 60 (NTSC) o 50 */
    s32 fps;                 /* 0x1F0 frames mostrados en el último periodo */
    u8 pad1F4[0xC];
} HSD_VIData;
GMEM_ASSERT_SIZE(HSD_VIData, 0x200);

EXTERN_C_BEGIN
/* HSD_InitComponent, HSD_GXSetFifoObj, HSD_AllocateXFB/FIFO, HSD_GetHeap, HSD_GetCurrentRenderPass,
 * HSD_SetInitParameter: en game/sdk.h (los usa el juego) */
void HSD_DVDInit(void);
void HSD_GXInit(void);
void HSD_OSInit(void);
u32 HSD_SetCurrentRenderPass(void);
void HSD_StartRender(u32 pass);
void HSD_VICopyEFB2XFBPtr(HSD_VIStatus* vi, void* xfb, int mode);
void HSD_EndRender(void);
void _HSD_NeedCacheInvalidate(u32 flags);
void HSD_ObjInit(void);
EXTERN_C_END
#endif
