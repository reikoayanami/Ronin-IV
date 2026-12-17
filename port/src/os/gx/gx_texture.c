/* RKO (23/10/26 21:05) — T7.8: objetos de textura y TLUT, regiones de caché, registros SU (GXTexture.c del SDK,
 * libs/dolphin/src/gx/GXTexture.c). Partido de port/src/os/gx.c sin cambiar nada del comportamiento: las funciones de
 * gx.c cuya homóloga está en GXTexture.c, en el orden de gx.c y con sus comentarios. Lo compartido (__GXData,
 * ayudantes, prototipos entre ficheros) está en gx_interno.h. */
/* RKO (24/10/26 17:26) — T7.9 (P2): la FIFO de las texturas como el SDK (GXTexture.c casa en G4NJDA; la verdad es el asm,
 * build/G4NJDA/asm/dolphin/gx/GXTexture.s): __SetSURegs, GXLoadTexObjPreLoaded y GXLoadTlut escriben ya sus BP, y
 * GXSetTexRegionCallback/GXSetTlutRegionCallback son nuevas. Las demás de GXTexture.c del DOL (GXInitTexObj*,
 * GXInitTlutObj, regiones, lectores) no escriben en la FIFO; las del SDK que el DOL no tiene (GXSetTexCoordScaleManually,
 * GXSetTexCoordCylWrap, GXInitTexPreLoadRegion, GXPreLoadEntireTexture…) no se portan. */
#include "gx_interno.h"

/* RKO (27/09/26 10:54) — T5.24: invalidaciones de caché de GX que piden los cargadores de HSD (sin efecto sin render) */
/* RKO (23/10/26 22:20) — T7.8 (R): ya escribe su FIFO como el SDK (GXTexture.c casa en G4NJDA; está en el alcance de
 * T7.8 de docs/progress.md): __GXFlushTextureState, BP 0x66001000 y 0x66001100 (invalidar la caché de texturas, las
 * dos mitades) y __GXFlushTextureState. Antes, 0 escrituras frente a 8 del asm (ppcdiff --fifo GXInvalidateTexAll,
 * caso 0). */
void GXInvalidateTexAll(void) {
    guest___GXFlushTextureState();
    gxi_write_ras_reg(0x66001000u);
    gxi_write_ras_reg(0x66001100u);
    guest___GXFlushTextureState();
}

/* RKO (24/10/26 17:24) — T7.9 (P2): GXSetTexRegionCallback (80184BA4) y GXSetTlutRegionCallback (80184BB8), nuevas (eran
 * UNIMPL; las llama __GXInitGX con los callbacks por defecto de gx_init.c): guardan f en texRegionCallback (+0x4C8) o
 * tlutRegionCallback (+0x4CC) de __GXData y devuelven el anterior, sin FIFO. Los callbacks son direcciones de consola: el
 * llamador pasa GFNP(fn) y GXLoadTexObj/GXLoadTlut los llaman con GFNCALL (regla de T5.24). */
void* GXSetTexRegionCallback(void* f) {
    gu32* p = gxd32(GXD_TEXRGNCB);
    u32 old = p->v;

    p->v = GA_RAW(f);
    return GP_RAW(void, old);
}

void* GXSetTlutRegionCallback(void* f) {
    gu32* p = gxd32(GXD_TLUTRGNCB);
    u32 old = p->v;

    p->v = GA_RAW(f);
    return GP_RAW(void, old);
}

/* RKO (02/10/26 14:19) — T5.47: GXGetTexBufferSize (GXTexture.c del SDK): bytes de una textura (con sus niveles de mip
 * si mipmap == 1) en teselas de 32 B (64 B en RGBA8 y Z24X8). Desplazamientos de tesela por formato según la tabla de
 * salto del DOL (formatos > 0x3C o sin entrada: 0); aritmética de 32 bits como el asm. */
u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 max_lod) {
    u32 sx, sy, tile, size, n;

    switch (fmt) {
    case 0x00: case 0x08: case 0x0E: case 0x20: case 0x30:
        sx = 3;
        sy = 3;
        break;
    case 0x01: case 0x02: case 0x09: case 0x11: case 0x22: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x39:
    case 0x3A:
        sx = 3;
        sy = 2;
        break;
    case 0x03: case 0x04: case 0x05: case 0x06: case 0x0A: case 0x13: case 0x16: case 0x23: case 0x2B: case 0x2C:
    case 0x3C:
        sx = 2;
        sy = 2;
        break;
    default:
        sx = 0;
        sy = 0;
        break;
    }
    tile = (fmt == 0x06 || fmt == 0x16) ? 0x40 : 0x20;
    if (mipmap != 1) return tile * ((((u32)w + (1u << sx) - 1) >> sx) * (((u32)h + (1u << sy) - 1) >> sy));
    size = 0;
    for (n = max_lod; n != 0; n--) {
        size += tile * ((((u32)w + (1u << sx) - 1) >> sx) * (((u32)h + (1u << sy) - 1) >> sy));
        if (w == 1 && h == 1) break;
        w = w > 1 ? (u16)(w >> 1) : 1;
        h = h > 1 ? (u16)(h >> 1) : 1;
    }
    return size;
}

/* __SetSURegs (estática en el SDK, fn_80184BCC): tamaño de la textura del mapa tmap en suTs0/suTs1[tcoord] (con el bit
 * de envoltura de cada eje), a la FIFO y bpSentNot = 0. Con el nombre de fntable para que deje de ser UNIMPL. */
void guest___SetSURegs_80184BCC(u32 tmap, u32 tcoord) {
    u32 g = gxd();
    u32 ti = g + (tmap << 2), ts = g + (tcoord << 2);
    u32 img = DP(gu32, ti + GXD_TIMAGE0)->v, mode;

    gx_ins(ts + GXD_SUTS0, 0, 16, img & 0x3FF);
    gx_ins(ts + GXD_SUTS1, 0, 16, (img >> 10) & 0x3FF);
    mode = DP(gu32, ti + GXD_TMODE0)->v;
    gx_ins(ts + GXD_SUTS0, 16, 1, (mode & 3) == 1);
    gx_ins(ts + GXD_SUTS1, 16, 1, ((mode >> 2) & 3) == 1);
    /* RKO (24/10/26 17:24) — T7.9 (P2): y ya los escribe, como el asm: BP suTs0[tcoord] y BP suTs1[tcoord], releídos tras
     * guardarlos (antes, 0 escrituras: en T7.8 GXBegin, GXCallDisplayList y __GXSetDirtyState se validaron con
     * __GXSetSUTexRegs en --stub por esto). */
    gxi_write_ras_reg(DP(gu32, ts + GXD_SUTS0)->v);
    gxi_write_ras_reg(DP(gu32, ts + GXD_SUTS1)->v);
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* __GXSetSUTexRegs (fn_80184C6C): si tcsManEnab != 0xFF, recorre las etapas indirectas (iref) y las de TEV (tref) y
 * pone el tamaño de las coordenadas no manuales (__SetSURegs) */
void guest___GXSetSUTexRegs(void) {
    u32 g = gxd(), gm, nind, ntev, i, tmap = 0, tcoord = 0, iref, tref, map;

    if (DP(gu32, g + GXD_TCSMANENAB)->v == 0xFF) return;
    gm = DP(gu32, g + GXD_GENMODE)->v;
    ntev = ((gm >> 10) & 0xF) + 1;
    nind = (gm >> 16) & 7;
    for (i = 0; i < nind; i++) {
        switch (i) {
        case 0:
            iref = gxd32(GXD_IREF)->v;
            tmap = iref & 7;
            tcoord = (iref >> 3) & 7;
            break;
        case 1:
            iref = gxd32(GXD_IREF)->v;
            tmap = (iref >> 6) & 7;
            tcoord = (iref >> 9) & 7;
            break;
        case 2:
            iref = gxd32(GXD_IREF)->v;
            tmap = (iref >> 12) & 7;
            tcoord = (iref >> 15) & 7;
            break;
        case 3:
            iref = gxd32(GXD_IREF)->v;
            tmap = (iref >> 18) & 7;
            tcoord = (iref >> 21) & 7;
            break;
        default:
            break;
        }
        if ((gxd32(GXD_TCSMANENAB)->v & PPC_SLW(1, tcoord)) == 0) guest___SetSURegs_80184BCC(tmap, tcoord);
    }
    for (i = 0; i < ntev; i++) {
        g = gxd();
        map = DP(gu32, g + GXD_TEXMAPID + (i << 2))->v & ~0x100u;
        tref = DP(gu32, g + GXD_TREF + ((i >> 1) << 2))->v;
        tcoord = (i & 1) ? (tref >> 15) & 7 : (tref >> 3) & 7;
        if (map != 0xFF && (DP(gu32, g + GXD_TCSMANENAB)->v & PPC_SLW(1, tcoord)) == 0 &&
            (DP(gu32, g + GXD_TEVTCENAB)->v & PPC_SLW(1, i)) != 0)
            guest___SetSURegs_80184BCC(map, tcoord);
    }
}

typedef struct DISC_STRUCT GXTexObjBE {
    u32 mode0;    /* 0x00 */
    u32 mode1;    /* 0x04 */
    u32 image0;   /* 0x08 */
    u32 image3;   /* 0x0C */
    u32 userData; /* 0x10 */
    u32 fmt;      /* 0x14 */
    u32 tlutName; /* 0x18 */
    u16 loadCnt;  /* 0x1C */
    u8 loadFmt;   /* 0x1E */
    u8 flags;     /* 0x1F: 1 = mipmap, 2 = no CI */
} GXTexObjBE;
GMEM_ASSERT_SIZE(GXTexObjBE, 0x20);

/* C real: rellena el GXTexObj (RAM de consola). max_lod de mode1 = fctiwz(16 · (31 - cntlzw(max(w, h)))) con la
 * conversión u32 → float del asm (w = h = 0: 0xFFFFFFFF → satura); image3 = (image >> 5) & 0x1FFFFF sin comprobar
 * image (no se desreferencia); teselas por formato (fmt & 0xF, tabla de salto) para loadCnt. */
void GXInitTexObj(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap) {
    GXTexObjBE* t = (GXTexObjBE*)obj;
    u32 sx, sy, lmax;

    memset(obj, 0, 0x20);
    t->mode0 = gx_field(t->mode0, 0, 2, wrap_s);
    t->mode0 = gx_field(t->mode0, 2, 2, wrap_t);
    t->mode0 = gx_field(t->mode0, 4, 1, 1);
    if (mipmap != 0) {
        t->flags |= 1;
        t->mode0 = gx_field(t->mode0, 5, 3, fmt - 8 <= 2 ? 5 : 6);
        lmax = w > h ? (u32)w : (u32)h;
        lmax = lmax ? 31 - (u32)__builtin_clz(lmax) : 0xFFFFFFFFu;
        t->mode1 = gx_field(t->mode1, 8, 8, (u32)PPC_FCTIWZ(PPC_FMULS(16.0f, (f32)(f64)lmax)));
    } else {
        t->mode0 = gx_field(t->mode0, 5, 3, 4);
    }
    t->fmt = fmt;
    t->image0 = gx_field(t->image0, 0, 10, (u32)w - 1);
    t->image0 = gx_field(t->image0, 10, 10, (u32)h - 1);
    t->image0 = gx_field(t->image0, 20, 4, fmt);
    t->image3 = gx_field(t->image3, 0, 21, GA_RAW(image) >> 5);
    switch (fmt & 0xF) {
    case 0x0: case 0x8: /* I4, C4 */
        t->loadFmt = 1;
        sx = 3;
        sy = 3;
        break;
    case 0x1: case 0x2: case 0x9: /* I8, IA4, C8 */
        t->loadFmt = 2;
        sx = 3;
        sy = 2;
        break;
    case 0x3: case 0x4: case 0x5: case 0xA: /* IA8, RGB565, RGB5A3, C14X2 */
        t->loadFmt = 2;
        sx = 2;
        sy = 2;
        break;
    case 0x6: /* RGBA8 */
        t->loadFmt = 3;
        sx = 2;
        sy = 2;
        break;
    case 0xE: /* CMPR */
        t->loadFmt = 0;
        sx = 3;
        sy = 3;
        break;
    default:
        t->loadFmt = 2;
        sx = 2;
        sy = 2;
        break;
    }
    t->loadCnt = (u16)(((u32)PPC_SRAW((s32)((u32)w + (1u << sx) - 1), sx) *
                        (u32)PPC_SRAW((s32)((u32)h + (1u << sy) - 1), sy)) & 0x7FFF);
    t->flags |= 2;
}

/* C real: mode0/mode1 del GXTexObj. lod_bias a [-4, 3.99] y min/max_lod a [0, 10] con las comparaciones del asm (NaN
 * pasa sin cambiar); filtro de reducción por la tabla GX2HWFiltConv del DOL (min_filt sin comprobar). bit 8 = !edge_lod
 * (r7), bit 21 = bias_clamp (r6). */
void GXInitTexObjLOD(void* obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp,
                     u8 edge_lod, u32 max_aniso) {
    GXTexObjBE* t = (GXTexObjBE*)obj;
    s32 v;

    if (lod_bias < -4.0f)
        lod_bias = -4.0f;
    else if (lod_bias >= 4.0f)
        lod_bias = 3.99f;
    v = PPC_FCTIWZ(PPC_FMULS(32.0f, lod_bias));
    t->mode0 = gx_field(t->mode0, 9, 8, (u32)v);
    t->mode0 = gx_field(t->mode0, 4, 1, mag_filt == 1 ? 1 : 0);
    t->mode0 = gx_field(t->mode0, 5, 3, *DP(u8, DV_ADDR_GX2HWFiltConv_80276B68 + min_filt));
    t->mode0 = gx_field(t->mode0, 8, 1, edge_lod != 0 ? 0 : 1); /* r7 (clrlwi.) */
    t->mode0 = gx_field(t->mode0, 17, 1, 0);
    t->mode0 = gx_field(t->mode0, 18, 1, 0);
    t->mode0 = gx_field(t->mode0, 19, 2, max_aniso);
    t->mode0 = gx_field(t->mode0, 21, 1, bias_clamp); /* r6 */
    if (min_lod < 0.0f)
        min_lod = 0.0f;
    else if (min_lod > 10.0f)
        min_lod = 10.0f;
    v = PPC_FCTIWZ(PPC_FMULS(16.0f, min_lod));
    if (max_lod < 0.0f)
        max_lod = 0.0f;
    else if (max_lod > 10.0f)
        max_lod = 10.0f;
    t->mode1 = gx_field(t->mode1, 0, 8, (u32)v);
    v = PPC_FCTIWZ(PPC_FMULS(16.0f, max_lod));
    t->mode1 = gx_field(t->mode1, 8, 8, (u32)v);
}

/* GXGetTexObjFmt (80184770) y GXGetTexObjMipMap (80184778): lectores del GXTexObj (C real; los usa el callback de
 * región por defecto) */
u32 GXGetTexObjFmt(void* obj) { return ((GXTexObjBE*)obj)->fmt; }
u8 GXGetTexObjMipMap(void* obj) { return (((GXTexObjBE*)obj)->flags & 1) == 1; }

/* C real: pone en el byte alto de mode0/mode1/image0/image3 del GXTexObj y de image1/image2 de la región los ids de
 * registro BP del mapa id (tablas GXTex*Ids del DOL); con textura CI (flags bit 1 a 0), el de la región de TLUT que
 * devuelve tlutRegionCallback(tlutName). Todo eso va a la FIFO; en __GXData quedan tImage0/tMode0[id], dirtyState |= 1
 * y bpSentNot = 0. */
typedef void* (*GXTlutRegionCallbackFn)(u32 idx);
void GXLoadTexObjPreLoaded(void* obj, void* region, u32 id) {
    GXTexObjBE* t = (GXTexObjBE*)obj;
    gu32* rg = (gu32*)region;
    u32 g, cb;

    t->mode0 = gx_field(t->mode0, 24, 8, *DP(u8, DV_ADDR_GXTexMode0Ids + id));
    t->mode1 = gx_field(t->mode1, 24, 8, *DP(u8, DV_ADDR_GXTexMode1Ids + id));
    t->image0 = gx_field(t->image0, 24, 8, *DP(u8, DV_ADDR_GXTexImage0Ids + id));
    rg[0].v = gx_field(rg[0].v, 24, 8, *DP(u8, DV_ADDR_GXTexImage1Ids + id));
    rg[1].v = gx_field(rg[1].v, 24, 8, *DP(u8, DV_ADDR_GXTexImage2Ids + id));
    t->image3 = gx_field(t->image3, 24, 8, *DP(u8, DV_ADDR_GXTexImage3Ids + id));
    /* RKO (24/10/26 17:24) — T7.9 (P2): los seis BP de la textura van ya a la FIFO, como el asm: mode0, mode1, image0 del
     * objeto, image1 e image2 de la región e image3 del objeto, releídos de la memoria tras ponerles el id; con textura CI,
     * también el BP de la TLUT (tlutObj.tlut de la región de TLUT, +4) tras ponerle su id. */
    gxi_write_ras_reg(t->mode0);
    gxi_write_ras_reg(t->mode1);
    gxi_write_ras_reg(t->image0);
    gxi_write_ras_reg(rg[0].v);
    gxi_write_ras_reg(rg[1].v);
    gxi_write_ras_reg(t->image3);
    if (!(t->flags & 2)) {
        gu32* tl;

        cb = gxd32(GXD_TLUTRGNCB)->v;
        /* Mientras GXInit no sea C real en el port, tlutRegionCallback está a 0: se usa el de por defecto, el que
         * instala __GXInitGX (en la consola nunca es 0 aquí). */
        /* RKO (24/10/26 17:24) — T7.9 (P2): con __GXInitGX en C (P3, T7.9) el callback ya está puesto; el respaldo queda
         * solo como protección del port (en la consola, un callback 0 saltaría a la dirección 0). */
        tl = cb ? (gu32*)GFNCALL(GXTlutRegionCallbackFn, cb)(t->tlutName)
                : (gu32*)guest___GXDefaultTlutRegionCallback(t->tlutName);
        tl[1].v = gx_field(tl[1].v, 24, 8, *DP(u8, DV_ADDR_GXTexTlutIds + id));
        gxi_write_ras_reg(tl[1].v);
    }
    g = gxd();
    DP(gu32, g + (id << 2) + GXD_TIMAGE0)->v = t->image0;
    DP(gu32, g + (id << 2) + GXD_TMODE0)->v = t->mode0;
    DP(gu32, g + GXD_DIRTYSTATE)->v |= 0x1;
    DP(gu16, g + GXD_BPSENTNOT)->v = 0;
}

/* C real: región de caché = texRegionCallback(obj, id) y GXLoadTexObjPreLoaded. Mientras GXInit no sea C real en el
 * port, texRegionCallback está a 0: se usa el de por defecto, el que instala __GXInitGX (en la consola nunca es 0).
 * RKO (24/10/26 18:45) — T7.9 (R): GXInit y __GXInitGX ya son C (T7.8-T7.9) y el callback está puesto desde el arranque: el respaldo solo
 * protege al port (en la consola, un callback 0 saltaría a la dirección 0; en ppcdiff sale como «ventana solo asm»). */
typedef void* (*GXTexRegionCallbackFn)(void* obj, u32 id);
void GXLoadTexObj(void* obj, u32 id) {
    u32 cb = gxd32(GXD_TEXRGNCB)->v;
    void* r = cb ? GFNCALL(GXTexRegionCallbackFn, cb)(obj, id) : guest___GXDefaultTexRegionCallback(obj, id);

    GXLoadTexObjPreLoaded(obj, r, id);
}

/* C real: rellena el GXTlutObj del juego (0xC B): +0 = formato (bits 10-11) sobre 0; +4 = (lut >> 5) en bits 0-20 e id
 * BP 0x64 en el byte alto (bits 21-23 se conservan, como el asm); +8 = número de entradas (u16). lut no se lee. */
void GXInitTlutObj(void* obj, void* lut, u32 fmt, u16 n_entries) {
    gu32* o = (gu32*)obj;

    o[0].v = 0;
    o[0].v = gx_field(o[0].v, 10, 2, fmt);
    o[1].v = gx_field(o[1].v, 0, 21, GA_RAW(lut) >> 5);
    o[1].v = gx_field(o[1].v, 24, 8, 0x64);
    ((gu16*)&o[2])->v = n_entries;
}

/* C real: región de TLUT = tlutRegionCallback(name) (como en GXLoadTexObjPreLoaded, el de por defecto si el de
 * __GXData es 0 mientras GXInit no sea C real); los dos BP de carga (obj+4 y región+0) van a la FIFO entre dos
 * __GXFlushTextureState. Después: los 10 bits bajos de obj+0 = los de la región+0 (dirección de TMEM) y la región
 * guarda una copia del objeto (+4 = obj+0, +8 = obj+4, +C = obj+8), con obj+4 leído antes de escribir la región.
 * RKO (24/10/26 18:45) — T7.9 (R): GXInit ya es C real (T7.8-T7.9): el respaldo del callback 0 solo protege al port. */
void GXLoadTlut(void* obj, u32 name) {
    gu32* o = (gu32*)obj;
    u32 cb = gxd32(GXD_TLUTRGNCB)->v;
    gu32* r = cb ? (gu32*)GFNCALL(GXTlutRegionCallbackFn, cb)(name) : (gu32*)guest___GXDefaultTlutRegionCallback(name);
    u32 w0, w1;

    guest___GXFlushTextureState();
    /* RKO (24/10/26 17:24) — T7.9 (P2): y ya van: BP loadTlut0 (obj+4) y BP loadTlut1 (región+0), como el asm */
    gxi_write_ras_reg(o[1].v);
    gxi_write_ras_reg(r[0].v);
    guest___GXFlushTextureState();
    o[0].v = gx_field(o[0].v, 0, 10, r[0].v);
    w0 = o[0].v;
    w1 = o[1].v;
    r[1].v = w0;
    r[2].v = w1;
    r[3].v = o[2].v;
}

/* C real: GXInitTexObj y luego textura CI: flags (+0x1F) sin el bit 2 (no CI) y tlutName (+0x18) = tlut_name (9.º
 * argumento, en la pila del llamador en el DOL). */
void GXInitTexObjCI(void* obj, void* image, u16 w, u16 h, u32 fmt, u32 wrap_s, u32 wrap_t, u8 mipmap, u32 tlut_name) {
    GXTexObjBE* t = (GXTexObjBE*)obj;

    GXInitTexObj(obj, image, w, h, fmt, wrap_s, wrap_t, mipmap);
    t->flags &= ~2;
    t->tlutName = tlut_name;
}

/* __GetImageTileCount (801842B0): teselas por fila y por columna de una imagen de w × h (0 cuenta como 1) según el
 * formato (tabla de salto del DOL, la misma que GXGetTexBufferSize; > 0x3C sin signo o sin entrada: 1 × 1 píxel por
 * tesela) y bloques por tesela (2 en RGBA8 y Z24X8, 1 en el resto). */
void guest___GetImageTileCount(u32 fmt, u16 w, u16 h, gu32* row, gu32* col, gu32* cmp) {
    u32 sx, sy;

    switch (fmt) {
    case 0x00: case 0x08: case 0x0E: case 0x20: case 0x30:
        sx = 3;
        sy = 3;
        break;
    case 0x01: case 0x02: case 0x09: case 0x11: case 0x22: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x39:
    case 0x3A:
        sx = 3;
        sy = 2;
        break;
    case 0x03: case 0x04: case 0x05: case 0x06: case 0x0A: case 0x13: case 0x16: case 0x23: case 0x2B: case 0x2C:
    case 0x3C:
        sx = 2;
        sy = 2;
        break;
    default:
        sx = 0;
        sy = 0;
        break;
    }
    if (w == 0) w = 1;
    if (h == 0) h = 1;
    row->v = (u32)PPC_SRAW((s32)((u32)w + (1u << sx) - 1), sx);
    col->v = (u32)PPC_SRAW((s32)((u32)h + (1u << sy) - 1), sy);
    cmp->v = (fmt == 0x06 || fmt == 0x16) ? 2 : 1;
}

/* tamaño de caché → código del registro (32K = 3, 128K = 4, 512K = 5) */
static u32 gx_cache_size(s32 size, u32 prev) {
    switch (size) {
    case 0: return 3;
    case 1: return 4;
    case 2: return 5;
    default: return prev;
    }
}

/* C real: GXTexRegion (0x10 B): +0 = TMEM par >> 5 (bits 0-14), tamaño (15-17 y 18-20) y bit 21 = 0; +4 = TMEM impar
 * >> 5 y su tamaño (GX_TEXCACHE_NONE = 3 → 0; uno no válido conserva el del par); +0xC = is_32b_mipmap, +0xD = 1.
 * Con un tamaño par no válido el asm usa r9 sin inicializar (basura del llamador): aquí 0. */
void GXInitTexCacheRegion(void* region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd, s32 size_odd) {
    gu32* r = (gu32*)region;
    u32 c = gx_cache_size(size_even, 0);

    r[0].v = 0;
    r[0].v = gx_field(r[0].v, 0, 15, tmem_even >> 5);
    r[0].v = gx_field(r[0].v, 15, 3, c);
    r[0].v = gx_field(r[0].v, 18, 3, c);
    r[0].v = gx_field(r[0].v, 21, 1, 0);
    c = size_odd == 3 ? 0 : gx_cache_size(size_odd, c);
    r[1].v = 0;
    r[1].v = gx_field(r[1].v, 0, 15, tmem_odd >> 5);
    r[1].v = gx_field(r[1].v, 15, 3, c);
    r[1].v = gx_field(r[1].v, 18, 3, c);
    ((u8*)region)[0xC] = is_32b_mipmap;
    ((u8*)region)[0xD] = 1;
}

/* C real: GXTlutRegion (0x10 B): +0 = (TMEM - 0x80000) >> 9 (bits 0-9), tamaño (10-20) e id BP 0x65 en el byte alto */
void GXInitTlutRegion(void* region, u32 tmem_addr, u32 tlut_size) {
    gu32* r = (gu32*)region;

    r[0].v = 0;
    r[0].v = gx_field(r[0].v, 0, 10, (tmem_addr - 0x80000) >> 9);
    r[0].v = gx_field(r[0].v, 10, 11, tlut_size);
    r[0].v = gx_field(r[0].v, 24, 8, 0x65);
}

/* __GXSetTmemConfig (80184DE8): solo registros BP de TMEM a la FIFO: shim nulo */
/* RKO (23/10/26 22:20) — T7.8 (R): ya los escribe, como el SDK: 16 BP (0x8C-0x8F/0x90-0x93 y 0xAC-0xAF/0xB0-0xB3, la
 * configuración de TMEM de los 8 mapas de textura) según config: 2 (la que pide GXInit), 1 o, con 0 u otro valor, la
 * de por defecto. Antes, 0 escrituras frente a 32 del asm (ppcdiff --fifo guest___GXSetTmemConfig, caso 0). */
static const u32 gxtx_tmem[3][16] = {
    {0x8C0D8000u, 0x900DC000u, 0x8D0D8400u, 0x910DC400u, 0x8E0D8800u, 0x920DC800u, 0x8F0D8C00u, 0x930DCC00u,
     0xAC0D9000u, 0xB00DD000u, 0xAD0D9400u, 0xB10DD400u, 0xAE0D9800u, 0xB20DD800u, 0xAF0D9C00u, 0xB30DDC00u},
    {0x8C0D8000u, 0x900DC000u, 0x8D0D8800u, 0x910DC800u, 0x8E0D9000u, 0x920DD000u, 0x8F0D9800u, 0x930DD800u,
     0xAC0DA000u, 0xB00DE000u, 0xAD0DA800u, 0xB10DE800u, 0xAE0DB000u, 0xB20DF000u, 0xAF0DB800u, 0xB30DF800u},
    {0x8C0D8000u, 0x900DC000u, 0x8D0D8800u, 0x910DC800u, 0x8E0D9000u, 0x920DD000u, 0x8F0D9800u, 0x930DD800u,
     0xAC0DA000u, 0xB00DC400u, 0xAD0DA800u, 0xB10DCC00u, 0xAE0DB000u, 0xB20DD400u, 0xAF0DB800u, 0xB30DDC00u},
};
void guest___GXSetTmemConfig(u32 config) {
    const u32* t = gxtx_tmem[config == 1 || config == 2 ? config : 0];
    u32 i;

    for (i = 0; i < 16; i++) gxi_write_ras_reg(t[i]);
}
