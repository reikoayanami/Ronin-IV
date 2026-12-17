/* RKO (19/11/26 13:06) — T8.14 (orq): esqueleto; C del port de musyx/snd3d.c (0x801F62BC-0x801F7BDC, el sonido 3D: emisores y oyentes). Casa con libs/musyx (guía, comprobado contra el asm). Dueño: C. */
/* RKO (19/11/26 13:26) — T8.14 (C): las 6 funciones de la TU en el DOL, desde libs/musyx/src/musyx/runtime/snd3d.c (AxioDL, MIT; la rama 2.0.2+:
 * lpfFactor, GetFXParameterKey, la lógica nueva y la vieja según s3dUseLegacyLogic, sin salas ni puertas) comprobado contra el asm
 * (build/G4NJDA/asm/musyx/snd3d.s). En el DOL van incrustadas EmitterShutdown, sndRemoveEmitter (en s3dKillEmitterByFXID),
 * SetFXParameters, GetFXParameterKey, AddRunningEmitter y ClearStartList; aquí son estáticas. Lo que el asm hace distinto de libs/musyx:
 * - las comparaciones con NaN siguen al asm (fcmpo/fcmpu y la rama que toma; ble/bge saltan si no es «mayor»/«menor», también con NaN;
 *   blt/bgt/beq y cror+bne, solo si se cumple);
 * - clip127 pasa la palabra entera de fctiwz si su byte bajo es <= 0x7F (el llamado solo mira el byte: synthFXSetCtrl con u8);
 * - sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble (fmul/fsub), x·g con frsp; si x no es > 0 (0, negativo o NaN), x;
 * - las locales de s3dHandle (volumen, tono, panoramas, lpf) viven entre vueltas: si un emisor no llama a CalcEmitter, usa lo del anterior
 *   (el primero, lo que hubiera en la pila; aquí 0, lo que ve ppcdiff); el &volOcclusion/&frqOcclusion que se pasa al callback de
 *   oclusión es de la pila (de consola, coro.h).
 * GNT4 no usa el 3D (ningún emisor ni oyente: s3dHandle solo cuenta s3dCallCnt), pero el tic lo recorre (decisión del orquestador: C fiel).
 * Nada mira el interruptor (mx_port.h): con gos_musyx() == 0 nadie llama a esto. */
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "musyx/mx_math.h"
#include "musyx/mx_synth.h"
#include "musyx/mx_voice.h"
#include "musyx/mx_dolphin.h"
#include "guest/ppcfp.h"

u32 sndFXCheck(u32 vid); /* snd_synthapi.c */

/* las listas de arranque (internas de snd3d.c en libs/musyx: no están en mx_tipos.h) */
typedef struct DISC_STRUCT S3D_START_LIST {
    u32 next;                       /* S3D_START_LIST* */
    f32 vol, xPan, yPan, zPan, pitch, lpfFactor;
    u32 em;                         /* SND_EMITTER* */
} S3D_START_LIST;                   /* 0x20 */
typedef struct DISC_STRUCT S3D_RUN_LIST {
    u32 next;                       /* S3D_RUN_LIST* */
    f32 vol;
    u32 em;                         /* SND_EMITTER* */
} S3D_RUN_LIST;                     /* 0xC */
typedef struct DISC_STRUCT S3D_START_GROUP {
    u32 id;
    u32 list;                       /* S3D_START_LIST* */
    u32 running;                    /* S3D_RUN_LIST* */
    u16 numRunning;
    u16 pad;
} S3D_START_GROUP;                  /* 0x10 */
_Static_assert(sizeof(S3D_START_LIST) == 0x20 && sizeof(S3D_RUN_LIST) == 0xC && sizeof(S3D_START_GROUP) == 0x10, "listas de snd3d");

/* variables del DOL de snd3d.c (locales: con su dirección) */
extern S3D_START_GROUP startGroup_8026BF98[64];
extern S3D_RUN_LIST runList_8026C398[128];
extern S3D_START_LIST startListNum_8026C998[64];
extern gu32 s3dOcclusionCallback_80277C18;   /* SND_S3D_OCCLUSION_CALLBACK */
extern gu8 runListNum_80277C1C;
extern gu8 startListNumnum_80277C1D;
extern gu8 startGroupNum_80277C1E;
extern gu8 s3dUseLegacyLogic_80277C1F;
extern gu8 s3dUseMaxVoices_80277C20;
extern gu8 snd_max_studios_80277C21;
extern gu8 snd_base_studio_80277C22;
extern gu32 snd_used_studios_80277C24;
extern gu32 s3dListenerRoot_80277C28;        /* SND_LISTENER* */
extern gu32 s3dEmitterRoot_80277C2C;         /* SND_EMITTER* */
extern gu8 s3dCallCnt_80277C30;

/* constantes de la TU (.sdata2) */
extern gf32 gsym_8027C480;   /* @160: 0 */
extern gf32 gsym_8027C484;   /* @161: 1 */
extern gf64 gsym_8027C488;   /* @162: 0.5 (doble) */
extern gf64 gsym_8027C490;   /* @163: 3 (doble) */
extern gf32 gsym_8027C498;   /* @164: 1/60 */
extern gf32 gsym_8027C49C;   /* @165: 1e-5 */
extern gf32 gsym_8027C4A0;   /* @166: 100000 */
extern gf32 gsym_8027C4A4;   /* @167: -1 */
extern gf32 gsym_8027C4B0;   /* @184: 16383 */
extern gf32 gsym_8027C4B4;   /* @253: 127 */
extern gf32 gsym_8027C4B8;   /* @254: 64 */
extern gf32 gsym_8027C4BC;   /* @255: 8192 */
extern gf32 gsym_8027C4C0;   /* @840: 0.08 */
extern gf32 gsym_8027C4C4;   /* @841: 0.15 */
extern gf32 gsym_8027C4C8;   /* @1011: 0.3 */
#define K0 gsym_8027C480.v
#define K1 gsym_8027C484.v

typedef void (*S3dOcclusionCb)(SND_EMITTER* em, SND_FVECTOR* liPos, SND_FVECTOR* liHeading, SND_FVECTOR* liUp, SND_FVECTOR* emPos,
                               SND_FVECTOR* emDir, gf32* volOcclusionFactor, gf32* frqOcclusionFactor);

#define S3D_EM(a) DP(SND_EMITTER, a)
static S3D_START_GROUP* s3d_grupo(s32 i) { return DP(S3D_START_GROUP, GADDR(startGroup_8026BF98) + (u32)i * 0x10); }
static u32 s3d_slista(u32 n) { return GADDR(startListNum_8026C998) + n * 0x20; }
static u32 s3d_rlista(u32 n) { return GADDR(runList_8026C398) + n * 0xC; }

/* sqrtf en línea de MSL */
static inline f64 s3d_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static inline f64 s3d_dsub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }
static f32 s3d_sqrtf(f32 x) {
    f64 g, t;
    int k;

    if (!(x > K0)) return x;
    g = PPC_FRSQRTE(x);
    for (k = 0; k < 3; k++) {
        t = s3d_dmul(g, g);
        g = s3d_dmul(gsym_8027C488.v, g);
        t = s3d_dmul(x, t);
        t = s3d_dsub(gsym_8027C490.v, t);
        g = s3d_dmul(g, t);
    }
    return PPC_FRSP(s3d_dmul(x, g));
}

/* EmitterShutdown */
static void s3d_shutdown(SND_EMITTER* em) {
    if (em->next != 0) S3D_EM(em->next)->prev = em->prev;
    if (em->prev != 0) S3D_EM(em->prev)->next = em->next;
    else s3dEmitterRoot_80277C2C.v = em->next;
    em->flags &= 0xFFFF;
    if (em->vid != 0xFFFFFFFFu) synthSendKeyOff(em->vid);
}

/* clip127 de fctiwz(x): la palabra entera si su byte bajo es <= 0x7F */
static u32 s3d_clip127(f32 x) {
    s32 w = PPC_FCTIWZ(x);

    return (u8)w > 0x7F ? 0x7F : (u32)w;
}
/* clip3FFF: 0x3FFF si x > 16383; si no (también NaN: ble salta si no es «mayor»), fctiwz(x) */
static u32 s3d_clip3fff(f32 x) { return x > gsym_8027C4B0.v ? 0x3FFF : (u32)PPC_FCTIWZ(x); }

/* GetFXParameterKey: el value7 del primer parámetro 0x8000 (numPara leído una vez), si no 0xFF */
static u8 s3d_key(SND_EMITTER* em) {
    SND_PARAMETER_INFO* pi;
    u32 pp;
    u8 i, n;

    if (em->paraInfo == 0) return 0xFF;
    pi = DP(SND_PARAMETER_INFO, em->paraInfo);
    pp = pi->paraArray;
    n = pi->numPara;
    for (i = 0; i < n; i++, pp += 4)
        if (DP(SND_PARAMETER, pp)->ctrl == 0x8000) return DP(SND_PARAMETER, pp)->paraData.value7;
    return 0xFF;
}

/* SetFXParameters (yPan no se usa) */
static void s3d_setfx(SND_EMITTER* em, f32 vol, f32 xPan, f32 zPan, f32 pitch, f32 lpf) {
    u32 flags = em->flags, vid = em->vid;
    u8 i;
    u32 pp;

    if (flags & 0x100000) synthFXSetCtrl(vid, 7, s3d_clip127(PPC_FMULS(gsym_8027C4B4.v, PPC_FMULS(em->fade, vol))));
    else synthFXSetCtrl(vid, 7, s3d_clip127(PPC_FMULS(gsym_8027C4B4.v, vol)));
    synthFXSetCtrl(vid, 10, s3d_clip127(PPC_FMULS(gsym_8027C4B8.v, PPC_FADDS(K1, xPan))));
    synthFXSetCtrl(vid, 0x83, s3d_clip127(PPC_FMULS(gsym_8027C4B8.v, PPC_FSUBS(K1, zPan))));
    synthFXSetCtrl14(vid, 0x84, s3d_clip3fff(PPC_FMULS(gsym_8027C4BC.v, pitch)));
    if (em->flags & 0x180) {
        if (K0 != lpf) {
            synthFXSetCtrl14(vid, 0x1F, s3d_clip3fff(PPC_FMULS(gsym_8027C4B0.v, lpf)));
            synthFXSetCtrl(vid, 0x4F, 0x7F);
        } else {
            synthFXSetCtrl(vid, 0x4F, 0);
        }
    }
    if (em->paraInfo != 0) {
        pp = DP(SND_PARAMETER_INFO, em->paraInfo)->paraArray;
        for (i = 0; i < DP(SND_PARAMETER_INFO, em->paraInfo)->numPara; i++, pp += 4) {
            SND_PARAMETER* p = DP(SND_PARAMETER, pp);
            u16 ctrl = p->ctrl;

            if (ctrl & 0xFF00) continue;
            if (ctrl < 0x40 || ctrl == 0x80 || ctrl == 0x84) synthFXSetCtrl14(vid, (u8)ctrl, p->paraData.value14);
            else synthFXSetCtrl(vid, (u8)ctrl, p->paraData.value7);
        }
    }
}

/* tras arrancar la voz del emisor: fundido de entrada (sin HARDSTART, 0x20) o volumen entero */
static void s3d_fade_inicial(SND_EMITTER* em) {
    u32 f = em->flags;

    if (!(f & 0x20)) {
        em->flags = f | 0x100000;
        em->fade = K0;
    } else {
        em->fade = K1;
    }
}

/* synthFXStart sin voz: si no es RESTARTABLE (2), a apagar (0x40000) y sin «por arrancar» (0x20000); devuelve 1 si RESTARTABLE */
static int s3d_sin_voz(SND_EMITTER* em) {
    u32 f = em->flags;

    if (f & 2) return 1;
    em->flags = f | 0x40000;
    em->flags &= ~0x20000u;
    return 0;
}

static u32 s3d_fxstart(SND_EMITTER* em, u32 flags) {
    u8 key = s3d_key(em);

    return synthFXStart(em->fxid, key, 0x7F, 0x40, em->studio, (flags >> 4) & 1);
}

void CalcEmitter_801F62BC(SND_EMITTER* em, gf32* vol, gf32* doppler, gf32* xPan, gf32* yPan, gf32* zPan, gf32* lpfFactor) {
    f32 panx = K0, pany = K0, panz = K0, lpfDist = K1, lpfOcc = K1;
    gf32 volOcc, frqOcc; /* en la pila (el callback de oclusión los escribe) */
    u32 la, n = 0, flags;
    SND_LISTENER* li;

    vol->v = K0;
    doppler->v = K1;
    volOcc.v = K0;
    frqOcc.v = K0;
    for (la = s3dListenerRoot_80277C28.v; la != 0; la = li->next, n++) {
        f32 dx, dy, dz, distance, vd, nv, t, u;

        li = DP(SND_LISTENER, la);
        dx = PPC_FSUBS(em->pos.x, PPC_FADDS(li->pos.x, PPC_FMULS(li->heading.x, li->volPosOff)));
        dy = PPC_FSUBS(em->pos.y, PPC_FADDS(li->pos.y, PPC_FMULS(li->heading.y, li->volPosOff)));
        dz = PPC_FSUBS(em->pos.z, PPC_FADDS(li->pos.z, PPC_FMULS(li->heading.z, li->volPosOff)));
        distance = s3d_sqrtf(PPC_FADDS(PPC_FMULS(dz, dz), PPC_FADDS(PPC_FMULS(dx, dx), PPC_FMULS(dy, dy))));
        if (!(em->maxDis >= distance)) continue;
        vd = PPC_FDIVS(distance, em->maxDis);
        if (em->volPush >= K0) { /* 1 − ((1 − vp)·vd + vd·(vp·vd)) */
            f32 vp = em->volPush;

            t = PPC_FMULS(vd, PPC_FMULS(vp, vd));
            u = PPC_FMULS(PPC_FSUBS(K1, vp), vd);
            t = PPC_FSUBS(K1, PPC_FADDS(u, t));
        } else { /* 1 − ((1 + vp)·vd − vp·(1 − (1 − vd)²)) */
            f32 vp = em->volPush, w = PPC_FSUBS(K1, vd);

            u = PPC_FMULS(PPC_FADDS(K1, vp), vd);
            t = PPC_FMULS(vp, PPC_FSUBS(K1, PPC_FMULS(w, w)));
            t = PPC_FSUBS(K1, PPC_FSUBS(u, t));
        }
        t = PPC_FADDS(em->minVol, PPC_FMULS(PPC_FSUBS(em->maxVol, em->minVol), t));
        nv = PPC_FMULS(li->vol, t);
        if ((em->flags & 0x180) && s3dOcclusionCallback_80277C18.v != 0) {
            GFNCALL(S3dOcclusionCb, s3dOcclusionCallback_80277C18.v)(em, &li->pos, &li->heading, &li->up, &em->pos, &em->dir, &volOcc,
                                                                      &frqOcc);
            nv = PPC_FMULS(nv, PPC_FSUBS(K1, volOcc.v));
        } else {
            frqOcc.v = K0;
        }
        if (s3dUseLegacyLogic_80277C1F.v != 0) vol->v = PPC_FADDS(vol->v, nv);
        else if (vol->v < nv) vol->v = nv;
        flags = em->flags;
        if (flags & 0x80000) continue;
        if ((flags & 8) || (li->flags & 1)) { /* doppler */
            f32 rx = PPC_FSUBS(li->dir.x, em->dir.x), ry = PPC_FSUBS(li->dir.y, em->dir.y), rz = PPC_FSUBS(li->dir.z, em->dir.z);
            f32 relspeed = s3d_sqrtf(PPC_FADDS(PPC_FMULS(rz, rz), PPC_FADDS(PPC_FMULS(rx, rx), PPC_FMULS(ry, ry))));

            if (relspeed > K0) {
                f32 ft = gsym_8027C498.v, ex, lx, ey, ly, ez, lz, nd;

                ex = PPC_FADDS(em->pos.x, PPC_FMULS(em->dir.x, ft));
                lx = PPC_FADDS(li->pos.x, PPC_FMULS(li->dir.x, ft));
                ey = PPC_FADDS(em->pos.y, PPC_FMULS(em->dir.y, ft));
                ly = PPC_FADDS(li->pos.y, PPC_FMULS(li->dir.y, ft));
                ez = PPC_FADDS(em->pos.z, PPC_FMULS(em->dir.z, ft));
                lz = PPC_FADDS(li->pos.z, PPC_FMULS(li->dir.z, ft));
                ex = PPC_FSUBS(ex, lx);
                ey = PPC_FSUBS(ey, ly);
                ez = PPC_FSUBS(ez, lz);
                nd = s3d_sqrtf(PPC_FADDS(PPC_FMULS(ez, ez), PPC_FADDS(PPC_FMULS(ex, ex), PPC_FMULS(ey, ey))));
                if (nd < distance) { /* se acerca (bge salta con NaN: a la otra rama) */
                    f32 ss = li->soundSpeed, d = PPC_FSUBS(ss, relspeed);

                    if (d >= gsym_8027C49C.v) doppler->v = PPC_FDIVS(ss, d);
                    else doppler->v = PPC_FMULS(gsym_8027C4A0.v, ss);
                } else {
                    f32 ss = li->soundSpeed;

                    doppler->v = PPC_FDIVS(ss, PPC_FADDS(ss, relspeed));
                }
            }
        }
        if (K0 != distance) { /* panorama: el emisor en el espacio del oyente */
            SND_FVECTOR p;
            f32 pz, v;

            salApplyMatrix(&li->mat, &em->pos, &p);
            pz = p.z;
            if (pz <= K0) {
                f32 front = li->surroundDisFront;

                v = -front < pz ? PPC_FDIVS(-pz, front) : K1; /* bge: con NaN, 1 */
            } else {
                f32 back = li->surroundDisBack;

                v = back > pz ? PPC_FDIVS(-pz, back) : gsym_8027C4A4.v; /* ble: con NaN, -1 */
            }
            panz = PPC_FADDS(panz, v);
            if (K0 != p.x || K0 != p.y || K0 != pz) salNormalizeVector(&p);
            flags = em->flags;
            panx = PPC_FADDS(panx, p.x);
            pany = PPC_FSUBS(pany, p.y);
            if ((flags & 0x80) && lpfDist > K0) lpfDist = K0;
            if (lpfOcc > frqOcc.v) lpfOcc = frqOcc.v;
        } else {
            lpfFactor->v = K0;
        }
    }
    if (n != 0) {
        f32 nf = PPC_FRSP((f64)n);

        xPan->v = PPC_FDIVS(panx, nf);
        yPan->v = PPC_FDIVS(pany, nf);
        zPan->v = PPC_FDIVS(panz, nf);
    }
    flags = em->flags;
    if (flags & 0x80) lpfFactor->v = (flags & 0x100) ? (lpfDist < lpfOcc ? lpfOcc : lpfDist) : lpfDist;
    else lpfFactor->v = (flags & 0x100) ? lpfOcc : K0;
}

/* sndRemoveEmitter de cada emisor cuyo efecto esté en la tabla (con sndActive; si no, nada) */
void s3dKillEmitterByFXID(FX_TAB* fxTab, u32 num) {
    u32 ea = s3dEmitterRoot_80277C2C.v, nea, j;

    while (ea != 0) {
        SND_EMITTER* em = S3D_EM(ea);

        nea = em->next;
        for (j = 0; j < num; j++) {
            if (em->fxid == DP(FX_TAB, GADDR(fxTab) + j * 0xA)->id) {
                if (sndActive.v) {
                    hwDisableIrq();
                    if (em->flags & 0x10000) s3d_shutdown(em);
                    hwEnableIrq();
                }
                break;
            }
        }
        ea = nea;
    }
}

/* el grupo del emisor en startGroup (i == startGroupNum: no está) */
static s32 s3d_busca_grupo(SND_EMITTER* em, u32 num) {
    s32 i = 0;

    if ((s32)num > 0) {
        for (; i < (s32)num; i++)
            if (em->group == s3d_grupo(i)->id) break;
    }
    return i;
}

/* un grupo nuevo en i (sin lista, sin voces) y startGroupNum + 1 */
static void s3d_grupo_nuevo(SND_EMITTER* em, s32 i) {
    S3D_START_GROUP* g = s3d_grupo(i);
    u8 n = startGroupNum_80277C1E.v;

    g->list = 0;
    g->running = 0;
    g->numRunning = 0;
    g->id = em->group;
    startGroupNum_80277C1E.v = n + 1;
}

u32 AddStartingEmitter(SND_EMITTER* em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch, f32 lpfFactor) {
    u32 num = startGroupNum_80277C1E.v, n, sa, nx, na;
    s32 i = s3d_busca_grupo(em, num);
    S3D_START_GROUP* g;
    S3D_START_LIST* e;

    if (i == (s32)num) {
        if (num == 0x40) return FALSE;
        s3d_grupo_nuevo(em, i);
    }
    n = startListNumnum_80277C1D.v;
    if (n == 0x40) return FALSE;
    g = s3d_grupo(i);
    sa = g->list;
    na = s3d_slista(n);
    if (sa != 0) { /* tras el último con volumen >= vol (la lista va de más a menos) */
        S3D_START_LIST* sl = DP(S3D_START_LIST, sa);

        while ((nx = sl->next) != 0) {
            if (sl->vol < vol) break;
            sl = DP(S3D_START_LIST, nx);
        }
        DP(S3D_START_LIST, na)->next = nx;
        sl->next = na;
    } else {
        DP(S3D_START_LIST, na)->next = sa;
        g->list = na;
    }
    n = startListNumnum_80277C1D.v;
    e = DP(S3D_START_LIST, s3d_slista(n));
    e->em = GADDR(em);
    e->pitch = pitch;
    e->lpfFactor = lpfFactor;
    e->xPan = xPan;
    e->yPan = yPan;
    e->zPan = zPan;
    startListNumnum_80277C1D.v = (u8)(n + 1);
    e->vol = vol;
    return TRUE;
}

/* ¿se queda sin arrancar? (dv = vol − el del primero que suena: <= 0,08 no; <= 0,15 cuenta 20 vueltas; si no, a 0 la cuenta) */
static int s3d_espera(S3D_START_LIST* sl, S3D_START_GROUP* g) {
    f32 dv = PPC_FSUBS(sl->vol, DP(S3D_RUN_LIST, g->running)->vol);

    if (dv <= gsym_8027C4C0.v) return 1;
    if (dv <= gsym_8027C4C4.v) {
        SND_EMITTER* e = S3D_EM(sl->em);
        u16 c = (u16)(e->VolLevelCnt + 1);

        e->VolLevelCnt = c;
        return c < 20;
    }
    S3D_EM(sl->em)->VolLevelCnt = 0;
    return 0;
}

void StartContinousEmitters(void) {
    s32 i;

    if (s3dUseLegacyLogic_80277C1F.v != 0) {
        for (i = 0; i < (s32)startGroupNum_80277C1E.v; i++) {
            S3D_START_GROUP* g = s3d_grupo(i);
            u32 sla = g->list;

            for (; sla != 0; sla = DP(S3D_START_LIST, sla)->next) {
                S3D_START_LIST* sl = DP(S3D_START_LIST, sla);
                SND_EMITTER* em;
                u32 vid;

                if (g->running != 0) {
                    if (!(s3dUseMaxVoices_80277C20.v != 0 && (g->id & 0x80000000u) &&
                          (s32)g->numRunning < (s32)S3D_EM(DP(S3D_START_LIST, g->list)->em)->maxVoices)) {
                        if (s3d_espera(sl, g)) continue;
                    }
                }
                em = S3D_EM(sl->em);
                vid = s3d_fxstart(em, em->flags);
                em->vid = vid;
                if (vid == 0xFFFFFFFFu) {
                    s3d_sin_voz(em);
                    continue;
                }
                s3d_fade_inicial(em);
                s3d_setfx(em, sl->vol, sl->xPan, sl->zPan, sl->pitch, sl->lpfFactor);
                em->flags &= ~0x20000u;
                g->numRunning = (u16)(g->numRunning + 1);
                if (g->running != 0) g->running = DP(S3D_RUN_LIST, g->running)->next;
            }
        }
    } else {
        for (i = 0; i < (s32)startGroupNum_80277C1E.v; i++) {
            S3D_START_GROUP* g = s3d_grupo(i);
            u32 sla = g->list;

            for (; sla != 0; sla = DP(S3D_START_LIST, sla)->next) {
                S3D_START_LIST* sl = DP(S3D_START_LIST, sla);
                SND_EMITTER* em;
                u32 vid, rl;

                if (g->running != 0) {
                    if (s3dUseMaxVoices_80277C20.v == 0 || synthCheckFXRealloc(S3D_EM(DP(S3D_START_LIST, g->list)->em)->fxid) != 0) {
                        if (s3d_espera(sl, g)) continue;
                        voiceKillSound(S3D_EM(DP(S3D_RUN_LIST, g->running)->em)->vid); /* el más flojo que suena deja sitio */
                        g->running = DP(S3D_RUN_LIST, g->running)->next;
                        g->numRunning = (u16)(g->numRunning - 1);
                    }
                }
                em = S3D_EM(sl->em);
                vid = s3d_fxstart(em, em->flags);
                em->vid = vid;
                if (vid == 0xFFFFFFFFu) {
                    s3d_sin_voz(em);
                    continue;
                }
                s3d_fade_inicial(em);
                s3d_setfx(em, sl->vol, sl->xPan, sl->zPan, sl->pitch, sl->lpfFactor);
                em->flags &= ~0x20000u;
                for (rl = g->running; rl != 0; rl = DP(S3D_RUN_LIST, rl)->next) {
                    if (DP(S3D_RUN_LIST, rl)->vol >= sl->vol) { /* delante del primero con volumen >= (libs: lrl nunca cambia) */
                        u8 n = runListNum_80277C1C.v;
                        S3D_RUN_LIST* e = DP(S3D_RUN_LIST, s3d_rlista(n));
                        f32 v;
                        u16 c;

                        e->em = GADDR(em);
                        v = sl->vol;
                        g->running = GADDR(e);
                        c = g->numRunning;
                        e->vol = v;
                        e->next = rl;
                        g->numRunning = (u16)(c + 1);
                        runListNum_80277C1C.v = (u8)(n + 1);
                        break;
                    }
                }
            }
        }
    }
}

/* AddRunningEmitter */
static void s3d_add_running(SND_EMITTER* em, f32 vol) {
    u32 num = startGroupNum_80277C1E.v, rl, lrl = 0, na;
    s32 i = s3d_busca_grupo(em, num);
    S3D_START_GROUP* g;
    S3D_RUN_LIST* e;
    u8 n;

    if (i == (s32)num) s3d_grupo_nuevo(em, i);
    g = s3d_grupo(i);
    g->numRunning = (u16)(g->numRunning + 1);
    for (rl = g->running; rl != 0; rl = DP(S3D_RUN_LIST, rl)->next) {
        if (DP(S3D_RUN_LIST, rl)->vol > vol) break;
        lrl = rl;
    }
    na = s3d_rlista(runListNum_80277C1C.v);
    if (lrl == 0) g->running = na;
    else DP(S3D_RUN_LIST, lrl)->next = na;
    n = runListNum_80277C1C.v;
    runListNum_80277C1C.v = (u8)(n + 1);
    e = DP(S3D_RUN_LIST, s3d_rlista(n));
    e->next = rl;
    e->em = GADDR(em);
    e->vol = vol;
}

void s3dHandle(void) {
    gf32 vol, pitch, xPan, yPan, zPan, lpf; /* viven entre vueltas (ver arriba) */
    u32 ea, nea;

    if (s3dCallCnt_80277C30.v != 0) {
        s3dCallCnt_80277C30.v = (u8)(s3dCallCnt_80277C30.v - 1);
        return;
    }
    vol.v = pitch.v = xPan.v = yPan.v = zPan.v = lpf.v = K0;
    s3dCallCnt_80277C30.v = 3;
    ea = s3dEmitterRoot_80277C2C.v;
    startGroupNum_80277C1E.v = 0; /* ClearStartList */
    startListNumnum_80277C1D.v = 0;
    runListNum_80277C1C.v = 0;
    for (; ea != 0; ea = nea) {
        SND_EMITTER* em = S3D_EM(ea);
        u32 f = em->flags, vid;

        nea = em->next;
        if (f & 0x40000) {
            s3d_shutdown(em);
            continue;
        }
        if (f & 0x20001) CalcEmitter_801F62BC(em, &vol, &pitch, &xPan, &yPan, &zPan, &lpf);
        f = em->flags;
        if (f & 0x80000) { /* en pausa: vuelve a «por arrancar» si suena algo */
            if (K0 != vol.v) {
                em->flags = f & ~0x80000u;
                em->flags |= 0x20000;
            }
            continue;
        }
        if (f & 0x20000) { /* por arrancar */
            f32 v = vol.v;

            if (K0 == v && (f & 4)) {
                em->flags = f | 0x80000;
                em->flags &= ~0x20000u;
            } else if (K0 == v && (f & 0x40)) {
                s3d_shutdown(em);
                continue;
            } else if (f & 1) {
                if (AddStartingEmitter(em, v, xPan.v, yPan.v, zPan.v, pitch.v, lpf.v)) continue;
            } else {
                vid = s3d_fxstart(em, f);
                em->vid = vid;
                if (vid == 0xFFFFFFFFu && s3d_sin_voz(em)) continue;
            }
        } else {
            vid = sndFXCheck(em->vid);
            em->vid = vid;
            if (vid == 0xFFFFFFFFu) {
                u32 g = em->flags;

                if (g & 2) em->flags = g | 0x20000;
                else em->flags = g | 0x40000;
            }
        }
        /* found_emitter */
        if (em->vid != 0xFFFFFFFFu) {
            f32 v;

            if (em->flags & 1) s3d_add_running(em, vol.v);
            v = vol.v;
            if (K0 == v && (em->flags & 4)) {
                u32 g;

                synthSendKeyOff(em->vid);
                em->vid = 0xFFFFFFFFu;
                g = em->flags;
                if (g & 2) em->flags = g | 0x80000;
                else em->flags = g | 0x40000;
            } else {
                s3d_setfx(em, v, xPan.v, zPan.v, pitch.v, lpf.v);
            }
        }
        if (em->flags & 0x100000) {
            em->fade = PPC_FADDS(em->fade, gsym_8027C4C8.v);
            if (em->fade >= K1) em->flags &= ~0x100000u;
        }
    }
    StartContinousEmitters();
}

void s3dInit(u32 flags) {
    s3dEmitterRoot_80277C2C.v = 0;
    s3dListenerRoot_80277C28.v = 0;
    snd_used_studios_80277C24.v = 0;
    snd_base_studio_80277C22.v = 1;
    snd_max_studios_80277C21.v = 3;
    s3dCallCnt_80277C30.v = 0;
    s3dUseMaxVoices_80277C20.v = (flags >> 1) & 1;
    s3dUseLegacyLogic_80277C1F.v = (flags >> 2) & 1;
}
