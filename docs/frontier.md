<!-- RKO (24/10/26 18:52) — T7.9: instantánea de tools/frontier.sh G4NJDA tras gx.c con FIFO (2/2): 18 funciones sin portar sin mando (SDK y vídeo); sale __GXInitGX. -->
<!-- RKO: generado por tools/frontier.sh -->
# Frontera de UNIMPL — G4NJDA

Fin: **tope de frames**; 18 funciones sin portar alcanzadas.

| # | dirección | función | llamadas | TU |
|---|---|---|---|---|
| 1 | 8016599C | OSRegisterVersion | 1 | dolphin/os/OS.c |
| 2 | 80181A24 | __GXFifoInit | 1 | dolphin/gx/GXFifo.c |
| 3 | 80181630 | GXInitFifoBase | 1 | dolphin/gx/GXFifo.c |
| 4 | 80181718 | GXSetCPUFifo | 1 | dolphin/gx/GXFifo.c |
| 5 | 80181840 | GXSetGPFifo | 1 | dolphin/gx/GXFifo.c |
| 6 | 8016A7B4 | OSRegisterResetFunction | 1 | dolphin/os/OSReset.c |
| 7 | 80182E70 | __GXPEInit | 1 | dolphin/gx/GXMisc.c |
| 8 | 80164EB4 | PPCMfhid2 | 1 | dolphin/base/PPCArch.c |
| 9 | 80164EC4 | PPCMtwpar | 1 | dolphin/base/PPCArch.c |
| 10 | 80164EBC | PPCMthid2 | 1 | dolphin/base/PPCArch.c |
| 11 | 801770BC | ARInit | 1 | dolphin/ar/ar.c |
| 12 | 80178BCC | ARQInit | 1 | dolphin/ar/arq.c |
| 13 | 80176A50 | AIInit | 1 | dolphin/ai/ai.c |
| 14 | 80177054 | ARAlloc | 3 | dolphin/ar/ar.c |
| 15 | 80176820 | AISetDSPSampleRate | 1 | dolphin/ai/ai.c |
| 16 | 8016B888 | OSSetSoundMode | 1 | dolphin/os/OSRtc.c |
| 17 | 80089244 | fn_80089244 | 2 | game/code_80088390.c |
| 18 | 800CC054 | h4m_play | 42 | game/HVQM4PlayerEx.c |
