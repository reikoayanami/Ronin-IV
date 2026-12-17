/* RKO (18/11/26 20:16) — T8.9 (orq): esqueleto; C del port de musyx/ synthdata.c (0x801E7FF4-0x801E9CE0). Dueño: A.
 * RKO (18/11/26 20:32) — T8.9 (A): las tablas de datos de MusyX (2.0.3, el C de libs/musyx/src/musyx/runtime/synthdata.c, MIT, escrito sobre la RAM
 * de consola y contrastado con el asm de GNT4): tablas ordenadas por id con cuenta de referencias (keymaps, capas, curvas), macros en dos
 * niveles (MainTab por id >> 6 → tramo de SubTab), directorios de muestras (SDIR_TAB) y grupos de efectos, sus búsquedas con sndBSearch y
 * dataInit. Todo el estado vive en la .bss/.sbss del DOL (las locales llevan la dirección en el nombre). Las funciones no miran el
 * interruptor (mx_port.h): con gos_musyx() == 0 nadie las llama. */
#include "musyx/mx_port.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_data.h"

/* snd_service.c (sin C en T8.9): la búsqueda binaria de MusyX, con el comparador como puntero a función de consola (hwDisableIrq y
 * hwEnableIrq: mx_dolphin.h, por mx_hw.h) */
void* sndBSearch(void* key, void* base, s32 num, s32 len, void* cmp);

/* .bss/.sbss de synthdata.c en el DOL */
extern DATA_TAB dataKeymapTab_8025EF38[256];
extern LAYER_TAB dataLayerTab_8025F738[256];
extern DATA_TAB dataCurveTab_80260338[2048];
extern SDIR_TAB dataSmpSDirs_80264338[128];
extern FX_GROUP dataFXGroups_80264938[128];
extern MAC_MAINTAB dataMacMainTab_80264F38[512];
extern MAC_SUBTAB dataMacSubTabmem_80265738[2048];
extern SDIR_DATA gsym_80269738;           /* key$486 (dataGetSample) */
extern LAYER_TAB gsym_80269758;           /* key$532 (dataGetLayer) */
extern FX_TAB gsym_80269764;              /* key$544 (dataGetFX) */
extern GPTR(LAYER_TAB) gsym_80277B40;     /* result$533 (dataGetLayer) */
extern GPTR(DATA_TAB) gsym_80277B44;      /* result$521 (dataGetKeymap) */
extern DATA_TAB gsym_80277B48;            /* key$520 (dataGetKeymap) */
extern GPTR(DATA_TAB) gsym_80277B50;      /* result$513 (dataGetCurve) */
extern DATA_TAB gsym_80277B54;            /* key$512 (dataGetCurve) */
extern GPTR(SAMPLE_HEADER) gsym_80277B5C; /* sheader$488 (dataGetSample) */
extern GPTR(SDIR_DATA) gsym_80277B60;     /* result$487 (dataGetSample) */
extern GPTR(MAC_SUBTAB) gsym_80277B64;    /* result$471 (dataGetMacro) */
extern MAC_SUBTAB gsym_80277B68;          /* key$470 (dataGetMacro) */
extern gs32 gsym_80277B70;                /* main$469 (dataGetMacro) */
extern gs32 gsym_80277B74;                /* base$468 (dataGetMacro) */
extern gu16 dataFXGroupNum_80277B78;
extern gu16 dataMacTotal_80277B7A;
extern gu16 dataLayerNum_80277B7C;
extern gu16 dataKeymapNum_80277B7E;
extern gu16 dataCurveNum_80277B80;
extern gu32 dataSmpSDirCurrent_80277B84;  /* SDIR_DATA* (el último directorio que vio dataInsertSDir) */
extern gu16 dataSmpSDirNum_80277B88;

#define keymapTab dataKeymapTab_8025EF38
#define keymapNum dataKeymapNum_80277B7E.v
#define layerTab dataLayerTab_8025F738
#define layerNum dataLayerNum_80277B7C.v
#define curveTab dataCurveTab_80260338
#define curveNum dataCurveNum_80277B80.v
#define sdirs dataSmpSDirs_80264338
#define sdirNum dataSmpSDirNum_80277B88.v
#define sdirCurrent dataSmpSDirCurrent_80277B84.v
#define fxGroups dataFXGroups_80264938
#define fxGroupNum dataFXGroupNum_80277B78.v
#define macMain dataMacMainTab_80264F38
#define macSub dataMacSubTabmem_80265738
#define macTotal dataMacTotal_80277B7A.v

/* ---- tablas ordenadas por id (keymaps, capas, curvas): inserción con cuenta de referencias y borrado al llegar a 0 ----
 * La cuenta (num) se lee una vez tras hwDisableIrq, como el asm; el desplazamiento copia de la última hacia i. */
u32 dataInsertKeymap(u16 cid, u32 keymapdata) {
    s32 i, j, n;

    hwDisableIrq();
    n = keymapNum;
    for (i = 0; i < n && keymapTab[i].id < cid; ++i)
        ;
    if (i < n) {
        if (cid != keymapTab[i].id) {
            if (n < 256) {
                for (j = n - 1; j >= i; --j) keymapTab[j + 1] = keymapTab[j];
                ++keymapNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            keymapTab[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (n < 256) {
        ++keymapNum;
    } else {
        hwEnableIrq();
        return 0;
    }
    keymapTab[i].id = cid;
    keymapTab[i].data = keymapdata;
    keymapTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

u32 dataRemoveKeymap(u16 sid) {
    s32 i, j;

    hwDisableIrq();
    for (i = 0; i < keymapNum && keymapTab[i].id != sid; ++i)
        ;
    if (i != keymapNum && --keymapTab[i].refCount == 0) {
        for (j = i + 1; j < keymapNum; j++) keymapTab[j - 1] = keymapTab[j];
        --keymapNum;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

u32 dataInsertLayer(u16 cid, u32 layerdata, u16 size) {
    s32 i, j, n;

    hwDisableIrq();
    n = layerNum;
    for (i = 0; i < n && layerTab[i].id < cid; ++i)
        ;
    if (i < n) {
        if (cid != layerTab[i].id) {
            if (n < 256) {
                for (j = n - 1; j >= i; --j) layerTab[j + 1] = layerTab[j];
                ++layerNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            layerTab[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (n < 256) {
        ++layerNum;
    } else {
        hwEnableIrq();
        return 0;
    }
    layerTab[i].id = cid;
    layerTab[i].data = layerdata;
    layerTab[i].num = size;
    layerTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

u32 dataRemoveLayer(u16 sid) {
    s32 i, j;

    hwDisableIrq();
    for (i = 0; i < layerNum && layerTab[i].id != sid; ++i)
        ;
    if (i != layerNum && --layerTab[i].refCount == 0) {
        for (j = i + 1; j < layerNum; j++) layerTab[j - 1] = layerTab[j];
        --layerNum;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

/* como dataInsertKeymap con 2048 entradas; con el id ya presente, hwEnableIrq ANTES de subir la cuenta (el orden del asm) */
u32 dataInsertCurve(u16 cid, u32 curvedata) {
    s32 i, j, n;

    hwDisableIrq();
    n = curveNum;
    for (i = 0; i < n && curveTab[i].id < cid; ++i)
        ;
    if (i < n) {
        if (cid != curveTab[i].id) {
            if (n < 2048) {
                for (j = n - 1; j >= i; --j) curveTab[j + 1] = curveTab[j];
                ++curveNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            hwEnableIrq();
            curveTab[i].refCount++;
            return 0;
        }
    } else if (n < 2048) {
        ++curveNum;
    } else {
        hwEnableIrq();
        return 0;
    }
    curveTab[i].id = cid;
    curveTab[i].data = curvedata;
    curveTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

u32 dataRemoveCurve(u16 sid) {
    s32 i, j;

    hwDisableIrq();
    for (i = 0; i < curveNum && curveTab[i].id != sid; ++i)
        ;
    if (i != curveNum && --curveTab[i].refCount == 0) {
        for (j = i + 1; j < curveNum; j++) curveTab[j - 1] = curveTab[j];
        --curveNum;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

/* ---- directorios de muestras ----
 * dataInsertSDir: si el directorio no está, lo añade (hasta 128) con todas sus cuentas a 0; devuelve 1 también si ya estaba (0 solo con la
 * tabla llena). Siempre deja dataSmpSDirCurrent = sdir (lo usa dataAddSampleReference). */
u32 dataInsertSDir(SDIR_DATA* sdir, u32 smp_data) {
    s32 i;
    SDIR_DATA* s;
    u16 n, j;

    for (i = 0; i < sdirNum && sdirs[i].data != GADDR(sdir); ++i)
        ;
    sdirCurrent = GADDR(sdir);
    if (i == sdirNum) {
        if (sdirNum < 128) {
            hwDisableIrq();
            n = 0;
            for (s = sdir; s->id != 0xFFFF; ++s) ++n;
            for (j = 0; j < n; ++j) sdir[j].ref_cnt = 0;
            sdirs[sdirNum].data = GADDR(sdir);
            sdirs[sdirNum].numSmp = n;
            sdirs[sdirNum].base = smp_data;
            ++sdirNum;
            hwEnableIrq();
            return 1;
        }
        return 0;
    }
    return 1;
}

/* lo quita solo si ninguna de sus muestras tiene referencias */
u32 dataRemoveSDir(SDIR_DATA* sdir) {
    s32 j, index;
    SDIR_DATA* data;

    for (index = 0; index < sdirNum && sdirs[index].data != GADDR(sdir); ++index)
        ;
    if (index != sdirNum) {
        hwDisableIrq();
        for (data = sdir; data->id != 0xFFFF; ++data)
            if (data->ref_cnt != 0) break;
        if (data->id == 0xFFFF) {
            for (j = index + 1; j < sdirNum; ++j) sdirs[j - 1] = sdirs[j];
            --sdirNum;
            hwEnableIrq();
            return 1;
        }
        hwEnableIrq();
    }
    return 0;
}

/* Primera referencia a la muestra sid: la del directorio actual (dataSmpSDirCurrent) se sube a la ARAM (hwSaveSample) y queda con
 * cuenta 1; si ya tenía referencias en cualquier directorio, solo sube esa cuenta. En cada directorio solo se mira la primera
 * entrada con ese id. Si la muestra no está en el directorio actual, el asm escribe en NULL+8 (sdir = NULL): aquí, DP(NULL) también
 * cae (en la consola, la escritura en la página nula). */
u32 dataAddSampleReference(u16 sid, ARAMInfo* aramInfo) {
    u32 i;
    gu32 header;
    SDIR_DATA* data;
    SDIR_DATA* sdir = NULL;
    SDIR_TAB* sdirTab = NULL;

    for (i = 0; i < sdirNum; ++i) {
        for (data = DP(SDIR_DATA, sdirs[i].data); data->id != 0xFFFF; ++data) {
            if (data->id == sid) {
                if (data->ref_cnt != 0) {
                    ++data->ref_cnt;
                    return 1;
                }
                if (sdirCurrent == sdirs[i].data) {
                    sdir = data;
                    sdirTab = &sdirs[i];
                }
                break;
            }
        }
    }
    if (sdir == NULL) gmem_fault(4, __FILE__, __LINE__);   /* el fallo del asm (lwz de NULL+4) */
    sdir->addr = sdir->offset + sdirTab->base;
    header.v = GADDR(&sdir->header);
    hwSaveSample(&header, (gu32*)((u8*)sdir + 8), aramInfo);
    sdir->ref_cnt = 1;
    return 1;
}

u32 dataRemoveSampleReference(u16 sid, ARAMInfo* aramInfo) {
    u32 i;
    SDIR_DATA* sdir;

    for (i = 0; i < sdirNum; ++i) {
        for (sdir = DP(SDIR_DATA, sdirs[i].data); sdir->id != 0xFFFF; ++sdir) {
            if (sdir->id == sid && sdir->ref_cnt != 0) {
                --sdir->ref_cnt;
                if (sdir->ref_cnt == 0) hwRemoveSample((void*)&sdir->header, sdir->addr, aramInfo);
                return 1;
            }
        }
    }
    return 0;
}

/* ---- grupos de efectos: el grupo nuevo pone vGroup = 31 en todos sus efectos; el repetido solo sube la cuenta ---- */
u32 dataInsertFX(u16 gid, FX_TAB* fx, u16 fxNum) {
    s32 i;
    s32 n = fxGroupNum;

    for (i = 0; i < n && gid != fxGroups[i].gid; ++i)
        ;
    if (i == n) {
        if (n < 128) {
            hwDisableIrq();
            fxGroups[fxGroupNum].gid = gid;
            fxGroups[fxGroupNum].fxNum = fxNum;
            fxGroups[fxGroupNum].fxTab = GADDR(fx);
            fxGroups[fxGroupNum].refCount = 1;
            for (i = 0; i < fxNum; ++i, ++fx) fx->vGroup = 31;
            fxGroupNum++;
            hwEnableIrq();
            return 1;
        }
    } else {
        ++fxGroups[i].refCount;
    }
    return 0;
}

u32 dataRemoveFX(u16 gid) {
    s32 i, j;

    for (i = 0; i < fxGroupNum && gid != fxGroups[i].gid; ++i)
        ;
    if (i != fxGroupNum) {
        --fxGroups[i].refCount;
        if (fxGroups[i].refCount == 0) {
            hwDisableIrq();
            for (j = i + 1; j < fxGroupNum; j++) fxGroups[j - 1] = fxGroups[j];
            --fxGroupNum;
            hwEnableIrq();
        }
        return 1;
    }
    return 0;
}

/* ---- macros: MainTab[mid >> 6] = {num, subTabIndex} → tramo ordenado de SubTab. En 2.0.3 no se comprueba el tope de 2048 (solo un
 * aserto que el DOL no lleva): dataMacTotal puede pasarse y escribir tras SubTab, como el asm ---- */
u32 dataInsertMacro(u16 mid, u32 macroaddr) {
    s32 main, pos, base, i;

    hwDisableIrq();
    main = mid >> 6;
    if (macMain[main].num == 0) {
        pos = base = macMain[main].subTabIndex = macTotal;
    } else {
        base = macMain[main].subTabIndex;
        for (i = 0; i < macMain[main].num && macSub[base + i].id < mid; ++i)
            ;
        if (i < macMain[main].num) {
            pos = base + i;
            if (mid == macSub[pos].id) {
                macSub[pos].refCount++;
                hwEnableIrq();
                return 0;
            }
        } else {
            pos = base + i;
        }
    }
    for (i = 0; i < 512; ++i)
        if (macMain[i].subTabIndex > base) macMain[i].subTabIndex++;
    for (i = macTotal - 1; i >= pos; --i) macSub[i + 1] = macSub[i];
    macSub[pos].id = mid;
    macSub[pos].data = macroaddr;
    macSub[pos].refCount = 1;
    macMain[main].num++;
    macTotal++;
    hwEnableIrq();
    return 1;
}

/* devuelve siempre 0 (también si la quita) */
u32 dataRemoveMacro(u16 mid) {
    s32 main, base, i;

    hwDisableIrq();
    main = mid >> 6;
    if (macMain[main].num != 0) {
        base = macMain[main].subTabIndex;
        for (i = 0; i < macMain[main].num && mid != macSub[base + i].id; ++i)
            ;
        if (i < macMain[main].num) {
            if (--macSub[base + i].refCount == 0) {
                for (i = base + i + 1; i < macTotal; ++i) macSub[i - 1] = macSub[i];
                for (i = 0; i < 512; ++i)
                    if (macMain[i].subTabIndex > base) --macMain[i].subTabIndex;
                --macMain[main].num;
                --macTotal;
            }
        }
    }
    hwEnableIrq();
    return 0;
}

/* ---- búsquedas (sndBSearch con el comparador de consola; las claves y los resultados son locales estáticas del DOL) ---- */
s32 maccmp_801E9820(void* p1, void* p2) { return ((MAC_SUBTAB*)p1)->id - ((MAC_SUBTAB*)p2)->id; }

u32 dataGetMacro(u16 mid) {
    MAC_SUBTAB* result;

    gsym_80277B70.v = mid >> 6;
    if (macMain[gsym_80277B70.v].num != 0) {
        gsym_80277B74.v = macMain[gsym_80277B70.v].subTabIndex;
        gsym_80277B68.id = mid;
        result = (MAC_SUBTAB*)sndBSearch((void*)&gsym_80277B68, (void*)&macSub[gsym_80277B74.v], macMain[gsym_80277B70.v].num, sizeof(MAC_SUBTAB),
                            GFNP(maccmp_801E9820));
        DP_SET(GV(gsym_80277B64), result);
        if (result != NULL) return result->data;
    }
    return 0;
}

s32 smpcmp_801E98BC(void* p1, void* p2) { return ((SDIR_DATA*)p1)->id - ((SDIR_DATA*)p2)->id; }

/* la primera muestra sid con referencias, por orden de directorio */
s32 dataGetSample(u16 sid, SAMPLE_INFO* newsmp) {
    s32 i;
    SDIR_DATA* result;
    SAMPLE_HEADER* sheader;

    gsym_80269738.id = sid;
    for (i = 0; i < sdirNum; ++i) {
        result = (SDIR_DATA*)sndBSearch((void*)&gsym_80269738, (void*)DP(SDIR_DATA, sdirs[i].data), sdirs[i].numSmp, sizeof(SDIR_DATA),
                            GFNP(smpcmp_801E98BC));
        DP_SET(GV(gsym_80277B60), result);
        if (result != NULL && result->ref_cnt != 0) {
            sheader = &result->header;
            DP_SET(GV(gsym_80277B5C), sheader);
            newsmp->info = sheader->info;
            newsmp->addr = result->addr;
            newsmp->offset = 0;
            newsmp->loop = sheader->loopOffset;
            newsmp->length = sheader->length & 0xFFFFFF;
            newsmp->loopLength = sheader->loopLength;
            newsmp->compType = sheader->length >> 24;
            if (result->extraData) newsmp->extraData = sdirs[i].data + result->extraData;
            else newsmp->extraData = 0;
            return 0;
        }
    }
    return -1;
}

s32 curvecmp_801E99FC(void* p1, void* p2) { return ((DATA_TAB*)p1)->id - ((DATA_TAB*)p2)->id; }

u32 dataGetCurve(u16 cid) {
    DATA_TAB* result;

    gsym_80277B54.id = cid;
    result = (DATA_TAB*)sndBSearch((void*)&gsym_80277B54, (void*)curveTab, curveNum, sizeof(DATA_TAB), GFNP(curvecmp_801E99FC));
    DP_SET(GV(gsym_80277B50), result);
    return result != NULL ? result->data : 0;
}

/* (con curvecmp: el id está en +4 en las dos) */
u32 dataGetKeymap(u16 cid) {
    DATA_TAB* result;

    gsym_80277B48.id = cid;
    result = (DATA_TAB*)sndBSearch((void*)&gsym_80277B48, (void*)keymapTab, keymapNum, sizeof(DATA_TAB), GFNP(curvecmp_801E99FC));
    DP_SET(GV(gsym_80277B44), result);
    return result != NULL ? result->data : 0;
}

s32 layercmp_801E9AC4(void* p1, void* p2) { return ((LAYER_TAB*)p1)->id - ((LAYER_TAB*)p2)->id; }

u32 dataGetLayer(u16 cid, gu16* n) {
    LAYER_TAB* result;

    gsym_80269758.id = cid;
    result = (LAYER_TAB*)sndBSearch((void*)&gsym_80269758, (void*)layerTab, layerNum, sizeof(LAYER_TAB), GFNP(layercmp_801E9AC4));
    DP_SET(GV(gsym_80277B40), result);
    if (result != NULL) {
        n->v = result->num;
        return result->data;
    }
    return 0;
}

s32 fxcmp_801E9B50(void* p1, void* p2) { return ((FX_TAB*)p1)->id - ((FX_TAB*)p2)->id; }

/* el FX_TAB del efecto fid en el primer grupo que lo tenga (NULL si no está) */
FX_TAB* dataGetFX(u16 fid) {
    s32 i;
    FX_TAB* ret;

    gsym_80269764.id = fid;
    for (i = 0; i < fxGroupNum; ++i) {
        ret = (FX_TAB*)sndBSearch((void*)&gsym_80269764, (void*)DP(FX_TAB, fxGroups[i].fxTab), fxGroups[i].fxNum, sizeof(FX_TAB), GFNP(fxcmp_801E9B50));
        if (ret != NULL) return ret;
    }
    return NULL;
}

void dataInit(u32 smpBase, u32 smpLength) {
    s32 i;

    sdirNum = 0;
    curveNum = 0;
    keymapNum = 0;
    layerNum = 0;
    fxGroupNum = 0;
    macTotal = 0;
    for (i = 0; i < 512; ++i) {
        macMain[i].num = 0;
        macMain[i].subTabIndex = 0;
    }
    hwInitSampleMem(smpBase, smpLength);
}
