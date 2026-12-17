/* RKO (27/09/26 00:30) — T5.1: game/slib_file.c (0x8000F068-0x8000F6D8, G4NJDA). Acceso a ficheros del juego: busca
 * primero en la caché de FPK (FPACK_*), luego en la FDB (SLIB_Fdb*) y, si no, lee del DVD según el modo
 * (lbl_80276FFC: 0 = DVD, 1 = no soportado). En el DOL es C++ (F_LoadSize está mangled; el resto, extern "C"). */
#include "game/sdk.h"
#include "game/slib.h"

EXTERN_C_BEGIN

void SLIB_OSFree(void* ptr) {
    lbl_80276FF8.v--;
    OSFreeToHeap(HSD_GetHeap(), ptr);
}

void* SLIB_OSAlloc(u32 size) {
    void* p = OSAllocFromHeap(HSD_GetHeap(), size);
    lbl_80276FF8.v++;
    return p;
}

u32 SLIB_GetFileEntryNum(char* path) {
    DVDFileInfo fi;
    s32 entry;
    u32 size;

    entry = DVDConvertPathToEntrynum(path);
    if (entry < 0) {
        return 0;
    }
    if (!DVDFastOpen(entry, &fi)) {
        return 0;
    }
    size = (fi.length + 0x1F) & ~0x1F;
    DVDClose(&fi);
    return size;
}

s32 F_GetLength(char* path) {
    s32 idx;
    u32 len;

    idx = fn_8000E768(path);
    if (idx >= 0) {
        return fn_8000E744(idx);
    }
    if (idx == -1) {
        return 0;
    }
    len = FPACK_GetLength(path);
    if (len != 0) {
        return len;
    }
    len = SLIB_FdbGetLength(path);
    if (len != 0) {
        return len;
    }
    switch (lbl_80276FFC.v) {
    case 0:
        return SLIB_GetFileEntryNum(path);
    case 1:
        return SLIB_UnsupportedFileMode(path);
    default:
        return 0;
    }
}

BOOL SLIB_ConvertPathToEntrynum(char* path) {
    return (u32)DVDConvertPathToEntrynum(path) >> 31;
}

s32 F_IsFile(char* path) {
    s32 idx;

    if (path == NULL) {
        return 0;
    }
    idx = fn_8000E768(path);
    if (idx >= 0) {
        return 0;
    }
    if (idx == -1) {
        return -1;
    }
    if (FPACK_IsFile(path) == 0) {
        return 0;
    }
    if (SLIB_FdbIsFile(path) == 0) {
        return 0;
    }
    switch (lbl_80276FFC.v) {
    case 0:
        return SLIB_ConvertPathToEntrynum(path);
    case 1:
        return SLIB_UnsupportedFileMode_2(path);
    default:
        return 0;
    }
}

void* fn_8000F2E0(char* path) {
    s32 len;
    void* buf;

    len = F_GetLength(path);
    if (len == 0) {
        return NULL;
    }
    buf = AudioMalloc(len);
    if (buf == NULL) {
        return NULL;
    }
    SLIB_LoadFile(path, buf);
    return buf;
}

void* fn_8000F348(char* path) {
    s32 len;
    void* buf;

    len = F_GetLength(path);
    if (len == 0) {
        return NULL;
    }
    buf = SLIB_OSAlloc(len);
    if (buf == NULL) {
        return NULL;
    }
    SLIB_LoadFile(path, buf);
    return buf;
}

void* SLIB_LoadMallocBFile(char* path) {
    s32 len;
    void* buf;

    len = F_GetLength(path);
    if (len == 0) {
        return NULL;
    }
    buf = M_Alloc_Full(lbl_80222BA8, len);
    if (buf == NULL) {
        return NULL;
    }
    SLIB_LoadFile(path, buf);
    return buf;
}

void* SLIB_LoadMallocFile(char* path) {
    s32 len;
    void* buf;

    len = F_GetLength(path);
    if (len == 0) {
        return NULL;
    }
    buf = F_LoadMalloc(lbl_80222BA8, len);
    if (buf == NULL) {
        return NULL;
    }
    SLIB_LoadFile(path, buf);
    return buf;
}

s32 SLIB_Return_0(void* dst, void* src, u32 size) {
    (void)dst, (void)src, (void)size;
    return 0;
}

u32 SLIB_SomeKindOfRead(char* path, void* buf, s32 offset, s32 size) {
    DVDFileInfo fi;
    u32 aligned;

    DVDOpen(path, &fi);
    aligned = (size + 0x1F) & ~0x1F;
    DVDReadPrio(&fi, buf, aligned, offset, 2);
    DVDClose(&fi);
    return aligned;
}

EXTERN_C_END

/* RKO (26/09/26 20:08) — T5.6: ya no es NONMATCHING. La forma del switch del original (`cmpwi 1; beq; bge; b; b`)
 * sale con casos vacíos para los modos 1 y 2 (en F_SetMode igual): probablemente código de depuración quitado. */
unsigned int F_LoadSize(char* path, void* buf, int offset, int size) {
    u32 r;

    r = fn_80010470(path, buf, offset, size);
    if (r != 0) {
        return r;
    }
    switch (lbl_80276FFC.v) {
    case 0:
        return SLIB_SomeKindOfRead(path, buf, offset, size);
    case 1:
        break;
    case 2:
        break;
    }
    return 0;
}

EXTERN_C_BEGIN

u32 F_Load(char* path, void* buf) {
    DVDFileInfo fi;
    u32 aligned;
    s32 read;

    DVDOpen(path, &fi);
    aligned = (fi.length + 0x1F) & ~0x1F;
    read = DVDReadPrio(&fi, buf, aligned, 0, 2);
    DVDClose(&fi);
    SLIB_FdbAutoCache(path, buf, read);
    return aligned;
}

u32 SLIB_LoadFile(char* path, void* buf) {
    u32 r;

    r = FPACK_Load(path, buf);
    if (r != 0) {
        return r;
    }
    r = SLIB_FdbLoad(path, buf);
    if (r != 0) {
        return r;
    }
    switch (lbl_80276FFC.v) {
    case 0:
        return F_Load(path, buf);
    case 1:
        return SLIB_UnsupportedFileMode_3(path, buf);
    default:
        return 0;
    }
}

s16 F_GetMode(void) {
    return lbl_80276FFC.v;
}

/* RKO (26/09/26 20:08) — T5.6: la TU llega hasta 0x8000F750 (cambio de modo e init de slib). */
void F_SetMode(s16 mode) {
    lbl_80276FFC.v = mode;
    switch (mode) {
    case 0:
        break;
    case 1:
        fn_8000ED3C();
        break;
    case 2:
        break;
    }
}

void fn_8000F714(s16 mode) {
    F_SetMode(mode);
    fn_8000EAA4(0, 0);
    FPACK_Init(0);
    fn_80010A1C(0);
}

EXTERN_C_END
