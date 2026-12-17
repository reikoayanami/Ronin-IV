<!-- RKO (25/09/26 20:36) -->
# Procedencia del código

Registro de **todo el código o dato de terceros** que entra en el repo. `tools/check_provenance.py` lo valida
en cada commit (vía `.githooks/pre-commit`):

- cada ruta listada existe;
- la licencia está en la lista permitida;
- todo subdirectorio de `libs/` y `extern/` tiene fila propia.

Licencias permitidas: `CC0-1.0`, `MIT`, `Apache-2.0`, `BSD-2-Clause`, `BSD-3-Clause`, `Zlib`,
`GPL-2.0-or-later`, `GPL-3.0-or-later`, `LGPL-2.0-or-later` (solo enlace dinámico).
Código de repos **sin licencia** (p.ej. `doldecomp/gnt4`, `doldecomp/melee`, `doldecomp/kar`, y el `src/sysdolphin` de `wowjinxy/KAR`, que se deriva de doldecomp/kar aunque KAR sea CC0) **no se copia**: solo se usa como
referencia/conocimiento, salvo permiso escrito del autor (anotar aquí el permiso).

El código propio del proyecto es `GPL-3.0-or-later` (ver `LICENSE`).

| Ruta | Origen | Commit | Licencia | Notas |
|---|---|---|---|---|
| configure.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | Adaptado desde T2.1 (VERSIONS, tags, libs) |
| tools/project.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/download_tool.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/decompctx.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/changes_fmt.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/transform_dep.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/__init__.py | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | |
| tools/ninja_syntax.py | https://github.com/ninja-build/ninja (vía dtk-template) | 95a941f755919ebe50c1725a4ce73524470e7a02 | Apache-2.0 | Cabecera original conservada |
| docs/dtk-template-README.md | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | README original de la plantilla |
| docs/getting_started.md | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | Docs de la plantilla (y resto de docs/*.md sin cabecera RKO) |
| docs/licenses/dtk-template-CC0-1.0.txt | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | Texto de la licencia original |
| tools/recomp/patches/ModernGekko-0001-headless-no-wait-shaders.patch | https://github.com/ExpansionPak/ModernGekko (contexto del diff) | edd460adad0e82b56909af1d793642c83b6d31c8 | GPL-3.0-or-later | Parche propio sobre dolphin_runtime.cpp |
| config/G4NJDA/config.example.yml | https://github.com/encounter/dtk-template | 95a941f755919ebe50c1725a4ce73524470e7a02 | CC0-1.0 | Referencia de opciones de config.yml (movido desde config/GAMEID) |
| libs/dolphin | https://github.com/zeldaret/tp (libs/dolphin) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Dolphin SDK 2004 rev2 (T3.3) |
| libs/PowerPC_EABI_Support | https://github.com/zeldaret/tp (solo cabeceras MSL/Runtime) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Include/ e Inc/ para compilar el SDK (T3.3) |
| include/global.h | https://github.com/zeldaret/tp | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Macros comunes que usa gx/__gx.h |
| libs/tww | https://github.com/zeldaret/tww | 96bbf3e97e11f8b3cd1ad758652834f7bb7a67cc | CC0-1.0 | MSL_C, Runtime, MetroTRK v0.10 + cabeceras aisladas (T3.4); ver libs/tww/UPSTREAM.md |
| libs/musyx | https://github.com/AxioDL/musyx | dc56c921528821209a8b53029114e5443435f40d | MIT | MusyX 2.0.x runtime para Dolphin (T3.5), sin backend PC; ver libs/musyx/UPSTREAM.md |
| port/src/os/gos.c | https://github.com/zeldaret/tp (libs/dolphin/src/os/OSThread.c, OSAlarm.c, OSTime.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Algoritmo del planificador y las alarmas adaptado a DISC_STRUCT + corrutinas + tiempo virtual (T4.4); OSTicksToCalendarTime y GetDates de OSTime.c, release (T5.80) |
| port/src/os/alloc.c | https://github.com/zeldaret/tp (libs/dolphin/src/os/OSAlloc.c, OSArena.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | OSAlloc release adaptado a DISC_STRUCT con estado en sus direcciones del DOL (T4.4) |
| port/src/os/aram.c | https://github.com/zeldaret/tp (libs/dolphin/src/ar/ar.c, ar/arq.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Firmas y semántica del SDK de AR/ARQ (escritas desde el asm del DOL, que casa con tp) adaptadas a DISC_STRUCT, GOS_STATE y tiempo virtual (T8.1); el tamaño de la ARAM y el resultado de __ARChecksize siguen a Dolphin (GPL-2.0+: Core/HW/DSP.cpp) sin copiar código |
| port/src/os/card | https://github.com/zeldaret/tp (libs/dolphin/src/card/CARD{Bios,Block,Check,Create,Delete,Dir,Format,Mount,Net,Open,Rdwr,Read,Stat,Unlock,Write}.c, __card.h, include/dolphin/card.h, exi.h, os/OSRtc.h) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | T8.4: el CARD del SDK (81 de las 88 funciones del DOL, un fichero por TU) adaptado a DISC_STRUCT, punteros de consola y tiempo virtual; comprobado con ppcdiff contra el asm del DOL |
| port/src/os/card_dispositivo.c | https://github.com/zeldaret/tp (libs/dolphin/src/card/CARDBios.c: las 7 funciones bajas; libs/dolphin/src/exi/EXIBios.c: la lógica del EXI) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | T8.4: la tarjeta virtual a nivel de órdenes EXI en tiempo virtual; los ritmos de las órdenes siguen a Dolphin (GPL-2.0+: Core/HW/EXI/EXI_DeviceMemoryCard.cpp, solo leído) sin copiar código |
| port/src/os/sram.c | https://github.com/zeldaret/tp (libs/dolphin/src/os/OSRtc.c, OSFont.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | T8.4: la SRAM (Scb, flashID) y OSGetFontEncode, escritas desde el asm del DOL (que difiere de tp en __OSUnlockSram) |
| port/src/os/dsp.c | https://github.com/zeldaret/tp (libs/dolphin/src/dsp/dsp.c, dsp_task.c, dsp_debug.c, include/dolphin/dsp.h) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | T8.9: el SDK de la DSP (12 funciones del DOL) adaptado a DISC_STRUCT y a la DSP virtual; comprobado con ppcdiff contra el asm y con test_dsp |
| port/src/os/dsp_virtual.c | (propio; protocolo de zeldaret/tp libs/dolphin/src/dsp) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | T8.9: la DSP virtual a nivel de buzón en tiempo virtual; el comportamiento del buzón y del ucode AX sigue a Dolphin (GPL-2.0+: Core/HW/DSPHLE, solo leído) sin copiar código |
| port/src/musyx | https://github.com/AxioDL/musyx (src/musyx/runtime/{synthdata,s_data,snd_init,HARDWARE,hw_aramdma,hw_dolphin,synth,synthvoice,snd_synthapi,snd_midictrl,hw_dspctrl,snd_math,snd_service,seq_api,stream,synth_vsamples,synth_ac,snd3d}.c, StdReverb/reverb_fx.c, Delay/delay_fx.c, include/musyx; synthmacros.c, synth_adsr.c, hw_volconv.c, seq.c y StdReverb/reverb.c solo como guía: su C sale del asm del DOL) | dc56c921528821209a8b53029114e5443435f40d | MIT | T8.9-T8.14: el C de MusyX 2.0.3 adaptado a DISC_STRUCT, punteros de consola y tiempo virtual; comprobado con ppcdiff contra el asm del DOL |
| tools/musyx/dsp_dis.py | https://github.com/dolphin-emu/dolphin (Source/Core/Core/DSP/DSPTables.h, DSPTables.cpp, DSPCore.h, DSPDisassembler.cpp) | master del 20/11/26 (la descarga de T8.16 no guardó el commit) | GPL-2.0-or-later | T8.16: el enum de tipos de parámetro, los registros y la decodificación de parámetros, reescritos en Python; la tabla de opcodes NO está en el repo: se lee en ejecución de un DSPTables.cpp externo (build/) |
| port/src/audio/mx_lista.c | (propio; semántica de AxioDL/musyx, solo leído) | dc56c921528821209a8b53029114e5443435f40d | GPL-3.0-or-later | T8.16: el mezclador de MusyX en el host; semántica del microcódigo de MusyX (libs/musyx dsp_import.c, MIT) y del constructor hw_dspctrl.c; el backend de PC de AxioDL (MIT), solo leído; sin código copiado |
| port/src/audio/mx_voz.c | (propio; semántica de AxioDL/musyx, solo leído) | dc56c921528821209a8b53029114e5443435f40d | GPL-3.0-or-later | T8.16: el mezclador de MusyX en el host; semántica del microcódigo de MusyX (libs/musyx dsp_import.c, MIT) y del constructor hw_dspctrl.c; el backend de PC de AxioDL (MIT), solo leído; sin código copiado |
| port/src/audio/efectos.c | (propio; semántica de AxioDL/musyx, solo leído) | dc56c921528821209a8b53029114e5443435f40d | GPL-3.0-or-later | T8.16: el mezclador de MusyX en el host; semántica del microcódigo de MusyX (libs/musyx dsp_import.c, MIT) y del constructor hw_dspctrl.c; el backend de PC de AxioDL (MIT), solo leído; sin código copiado |
| port/src/audio/mx_aux.c | https://github.com/AxioDL/musyx (src/musyx/runtime/Delay/delay_fx.c; StdReverb/reverb.c solo como guía, por port/src/musyx/reverb.c, que sale del asm) | dc56c921528821209a8b53029114e5443435f40d | MIT | T8.17: el eco y la reverb HI de port/src/musyx reescritos sobre la memoria del host; Dolphin solo leído (la semántica de SET40 en DSPInterpreter), sin copiar código |
| tools/oracle/sonido_dolphin.sh | https://github.com/dolphin-emu/dolphin (tag 2606: AudioCommon/AudioCommon.cpp, Mixer.cpp, WaveFile.cpp, Core/Config/MainSettings.cpp) | 2606 | GPL-2.0-or-later | T8.18: solo leído (nombres de opciones y formato de los volcados); sin código copiado |
| tools/oracle/sonido_wav.py | https://github.com/dolphin-emu/dolphin (tag 2606: WaveFile.cpp, HW/DSP.cpp, HW/DVD/DVDInterface.cpp) | 2606 | GPL-2.0-or-later | T8.18: solo leído (un fichero por cambio de frecuencia, ceros continuos); sin código copiado |
| tools/hvqm4/oraculo.c | https://github.com/Tilka/hvqm4 (h4m_audio_decode.c, incluido al compilar desde build/; basado en el decodificador de audio de hcs, MIT) | 09700757304af4f439f0e50e7a0160cadc4d7a48 | LGPL-2.0-or-later | T8.19: herramienta de verificación fuera del port; licencia declarada solo en su README; nada de Tilka en el repo |
| port/include/hvqm4/hvqm4_port.h | https://github.com/wowjinxy/KAR (src/kar/hvqm/HVQM4PlayerDx.c) | cb94b157612a1d8d187f0bd6ecb5c02aa4c77b57 | CC0-1.0 | T8.20: solo los nombres de tipo HVQM4SeqObj/HVQM4VideoInfo; el resto, propio desde el asm del DOL |
| tools/oracle/video_dolphin.sh | https://github.com/dolphin-emu/dolphin (tag 2606) | 2606 | GPL-2.0-or-later | T8.19: Dolphin solo ejecutado como oráculo (nogui, perfil aislado); sin código copiado |
| tools/oracle/video_columna.sh | https://github.com/dolphin-emu/dolphin (tag 2606) | 2606 | GPL-2.0-or-later | T8.24 (RKO 23/11/26 23:01): Dolphin solo ejecutado como oráculo (nogui, perfil aislado); sin código copiado |
| tools/oracle/final_dolphin.sh | https://github.com/dolphin-emu/dolphin (tag 2606) | 2606 | GPL-2.0-or-later | T8.24 (RKO 23/11/26 23:01): Dolphin solo ejecutado como oráculo (nogui, perfil aislado); sin código copiado |
| port/include/musyx/mx_tipos.h | https://github.com/AxioDL/musyx (include/musyx/*.h) | dc56c921528821209a8b53029114e5443435f40d | MIT | T8.9: GENERADO por tools/musyx/cabeceras.py desde las cabeceras de libs/musyx (tipos y constantes, DISC_STRUCT) |
| port/src/os/ai.c | https://github.com/zeldaret/tp (libs/dolphin/src/ai/ai.c, libs/dolphin/src/dvd/dvd.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Firmas, números de orden de DVD y layout de DVDCommandBlock como referencia para un backend mudo de AI/DVD-stream (T5.40); sin código copiado; T8.1: firmas y semántica del SDK de AI (escritas desde el asm del DOL, que casa con tp) adaptadas a DISC_STRUCT, GOS_STATE y tiempo virtual (T8.1); las frecuencias de la AI (54 MHz/1124 y /1686) y las latencias siguen a Dolphin (GPL-2.0+: Core/HW/AudioInterface.cpp, AudioCommon/Mixer.h, Core/HW/DSP.cpp) sin copiar código; T8.2: el DVD-stream encendido (posición, E2 00/E2 01, fin de pista, «parar al final», E1 pendiente) sigue la semántica de tp dvd.c y de Dolphin (GPL-2.0+: Core/HW/DVD/DVDInterface.cpp, solo leído) sin copiar código |
| port/src/os/osreport.c | https://github.com/zeldaret/tp (libs/dolphin/src/os/OSError.c) | c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0 | CC0-1.0 | Semántica de OSPanic (mensaje con fichero y línea, y parada) como referencia (T5.80); sin código copiado |
| include/guest/ppcfp.h | https://github.com/dolphin-emu/dolphin (vía ModernGekko vendor/dolphin: Common/FloatUtils.cpp, Interpreter_FPUtils.h) | 10f7ac4fe4 (ModernGekko) | GPL-2.0-or-later | Tablas de fres/frsqrte, Force25Bit y FMA simple con corrección de empate, traducidos a C (T4.5) |
| tests/guest/ppcfp_vectors.h | https://github.com/dolphin-emu/dolphin (UnitTests: TestValues.h, FloatUtilsTest.cpp) | 10f7ac4fe4 (ModernGekko) | GPL-2.0-or-later | 57 vectores de hardware de frsqrte (T4.5) |
| patches/aurora/0001-separar-api-c-de-gx-y-vi.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.2) sobre aurora: el contexto y el código que mueve a gx_shared.cpp y vi_state.cpp (copy_tex, GXGetTexBufferSize, estado de VI) son de aurora; aviso MIT en patches/aurora/LICENSE-aurora.txt |
| patches/aurora/0002-copias-efb-redondeo-del-rasterizador.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.14): map_logical_copy_rect para las copias del EFB en lib/gx/gx_shared.cpp (fichero creado por el 0001; contexto de aurora); aviso MIT en patches/aurora/LICENSE-aurora.txt |
| patches/aurora/0003-filtro-mag-min-con-lod-sin-recortar.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.16): lib/gfx/texture.cpp `get_descriptor` (lodMax 32 en texturas de un nivel) y lib/gx/shader_info.cpp `texture_size_bias` (sesgo log2(K/escala)); contexto de aurora. Sigue la semántica de Dolphin (GPL-2.0+, espejo ModernGekko a2e4e2b en vendor/dolphin_legacy: VideoCommon/PixelShaderGen.cpp, «decidir mag/min y después recortar»; VideoCommon/RenderState.cpp `SamplerState::Generate`) sin copiar código; aviso MIT en patches/aurora/LICENSE-aurora.txt |
| patches/aurora/0004-centro-de-pixel-7-12.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.16): lib/gx/gx.hpp (`kPixelCenterOffset`), lib/gx/gx.cpp `map_logical_viewport` y lib/gx/gx_shared.cpp `map_logical_copy_rect` (el del 0002); contexto de aurora. Sigue la semántica de Dolphin (GPL-2.0+, ModernGekko a2e4e2b: VideoCommon/VertexShaderManager.cpp y VertexShaderGen.cpp, `pixel_center_correction = 7/12 − 1/2`) sin copiar código |
| patches/aurora/0005-copias-efb-truncar-a-8-bits.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.17): `sample_efb` de lib/gfx/tex_copy_conv.cpp trunca la muestra a 8 bits; contexto de aurora. Sigue la semántica de Dolphin (GPL-2.0+, ModernGekko a2e4e2b: VideoCommon/TextureConverterShaderGen.cpp y TextureConversionShader.cpp, `uint4(tex_sample * 255.0)`) sin copiar código |
| patches/aurora/0006-copias-a-la-mitad-al-tamano-logico.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.17): lib/gx/command_processor.cpp (el byte de mipmap de LOAD_COPY_DST), gx.hpp (`texCopyMipmap`), gx_shared.cpp `copy_tex` (la copia con mipmap a su tamaño lógico) y tex_copy_conv.cpp `sample_efb` (media de la huella del texel); contexto de aurora. Semántica de la caja 2×2 del hardware (UPE_Copy.half_scale, BPMemory.h de Dolphin, ModernGekko) sin copiar código |
| patches/aurora/0007-copias-a-la-mitad-opcion-interna.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.17): lib/gx/gx_shared.cpp `copy_tex`, opción `SCON4_VENTANA_COPIAS=consola|interna`; contexto de aurora |
| patches/aurora/0008-filtro-antiparpadeo-de-las-copias.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.17): filtro vertical de las copias (BP 0x53/0x54) en lib/gfx/tex_copy_conv.cpp, recording.cpp, encoding.cpp y frame_packet.hpp; órdenes GX_AURORA_SET_COPY_FILTER/PRESENT_COPY (include/dolphin/gx/GXAurora.h, lib/gx/command_processor.cpp, lib/aurora.cpp, lib/webgpu/gpu.*); contexto de aurora. Sigue la semántica de Dolphin (GPL-2.0+, ModernGekko 10f7ac4f: TextureCacheBase.cpp `GetRAMCopyFilterCoefficients`, clamp_top/bottom; TextureConverterShaderGen.cpp) sin copiar código |
| patches/aurora/0009-liberar-globales-de-gx-al-cerrar.patch | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Parche propio (T7.20): lib/gx/gx.cpp `shutdown` suelta g_emptyTextureBindGroup, la textura, vista y sampler vacíos y sPipelineLayout (la salida con MangoHUD); contexto de aurora; aviso MIT en patches/aurora/LICENSE-aurora.txt |
| tools/pipelines_semilla.sh | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Herramienta propia (T7.20): repite el esquema SQL de la caché de pipelines de aurora (lib/gfx/pipeline_cache.cpp, © 2022 Luke Street) para fundir bases en initial_pipeline_cache.db; nada más copiado |
| port/src/gfx/gxtrad.c | https://github.com/dolphin-emu/dolphin (VideoCommon/RenderState.cpp, vía vendor/dolphin_legacy de ExpansionPak/ModernGekko) | edd460adad0e82b56909af1d793642c83b6d31c8 (ModernGekko) | GPL-2.0-or-later | Solo `cmode0_aurora` (T7.14): la tabla de BlendingState::ApproximateLogicOpWithBlending, las operaciones lógicas aproximadas con mezcla; el resto de gxtrad.c es propio |
| port/src/audio/adp.c | https://github.com/dolphin-emu/dolphin (Core/HW/StreamADPCM.cpp, Core/HW/DVD/DVDInterface.cpp) | master (solo leído, 15/11/26) | GPL-2.0-or-later | T8.3: el formato ADP de la unidad (filtros de CD-XA, saturación a 22 bits, nibble alto 4-15 sin predicción) y cuándo se reinicia la historia, como referencia; sin código copiado (escrito desde la descripción pública y comprobado contra un oráculo propio y ffmpeg usado como herramienta) |
| port/src/os/dvd.c | https://github.com/dolphin-emu/dolphin (tag 2606: Core/HW/DVD/DVDInterface.cpp ScheduleReads, Core/HW/DVD/DVDMath.cpp) | 2606 | GPL-2.0-or-later | T8.23 (RKO 23/11/26 19:43): solo leído para explicar las medidas del modelo de la unidad (bloque ECC de 32 KiB, lectura adelantada de 1 MiB); sin código ni constantes suyos: las constantes se ajustan a build/dolphin_video/dvd.tsv |
| patches/aurora/LICENSE-aurora.txt | https://github.com/encounter/aurora | 8e356df6ea1882bbcd551d0b913ff4993cfab309 | MIT | Texto de la licencia original (LICENSE de aurora) |
| port/src/vita/banco_zonas.c | https://github.com/shoui520/libperf ; https://github.com/yifanlu/taiHEN | libperf 3905aa16, taiHEN 309b380 (solo leídos; libperf compilado fuera del repo, 25/11/26) | MIT | T9.1 (RKO 25/11/26 23:00): 5 declaraciones de la API de libperf («Copyright (c) 2023 bythos14»); el banco de la Vita enlaza su stub débil y empaqueta libperf.suprx solo con `-DSCON4_LIBPERF=<build>`; libperf.skprx se carga en caliente desde ux0:data/scon4/ con taiLoadStartKernelModule (stub de VitaSDK); ningún fichero de libperf ni de taiHEN en el repo |

<!-- RKO (22/10/26 19:48) — T7.2 (rev-ventana): el parche de aurora y las dependencias que baja la build con ventana -->
**Dependencias que se bajan al compilar** (no entran en el repo; solo con `-DSCON4_VENTANA=ON`, fijadas por SHA o sha256 en
`port/src/gfx/CMakeLists.txt`, ver `docs/f7/ventana.md`): aurora (MIT), el Dawn precompilado de encounter/dawn
(BSD-3-Clause), Dear ImGui (MIT), Tracy (BSD-3-Clause) y xxHash (BSD-2-Clause); SDL3 (Zlib) es la del sistema. <!-- RKO (13/11/26 22:05) -->libpng
(libpng-2.0), también la del sistema, enlazada en dinámico: escribe las composiciones `_sobre.png` (T7.21a) y lee los marcos (T7.24a). El binario
con ventana lleva todas menos SDL3 enlazadas en estático: si algún día se distribuye, va con sus avisos de licencia.

<!-- RKO (24/11/26 22:27) — T8.27: la build portable para SteamOS / Steam Deck (tools/deck/construir.sh; nada de esto entra en el repo) -->
**La dist portable de SteamOS** (`tools/deck/construir.sh` → `dist/scon4/`; compilada en el contenedor del Steam Runtime 3 «sniper» de Valve,
`registry.gitlab.steamos.cloud/steamrt/sniper/sdk`, sha256:bb30053d…). Todas las descargas con su sha256 comprobado en el guion. Lleva al lado
`licencias/` con el aviso de cada una y el `LICENSE` del port (GPL-3.0): **si se publica, va con la oferta del código fuente** (este repo).
- `lib/libSDL3.so.0`: libsdl-org/SDL release-3.4.20 (Zlib), compilada en sniper.
- `lib/` libfreetype 2.10.4 (FTL), libpng16 1.6.37 (libpng), libbrotli 1.0.9 (MIT): los paquetes Debian de sniper 3.0.20261021.266025.
- En estático dentro de `scon4-core`: abseil-cpp 20240722.0 (Apache-2.0), fmt 12.1.0 (MIT), zstd 1.5.7 (BSD-3-Clause), la amalgama de sqlite 3.51.3
  (dominio público; **solo en la dist**, no en el repo), y las de la ventana de arriba (aurora, Dawn, ImGui, Tracy, xxHash).
- libstdc++ y libgcc de **GCC 16.2.0** (GPL-3.0 con la excepción de la biblioteca en tiempo de ejecución), compilado dentro de sniper por
  `tools/deck/gcc_sniper.sh` desde el tarball de ftp.gnu.org (firma GPG comprobada; sha256 e6738e29…): el gcc 14 y el gcc 10 del SDK compilan mal
  `scalar_storage_order` (`docs/f8/deck.md`).
- `tools/deck/glibc_compat.c`: propio (GPL-3.0-or-later): los símbolos de glibc ≥ 2.34 que pide el Dawn precompilado, ocultos en el binario.

<!-- RKO (17/12/26 10:08) — T10.13a (F10): el paquete de Windows (tools/windows/construir.sh; nada de esto entra en el repo) -->
**La dist de Windows**: `tools/windows/construir.sh` hace `build/dist-windows/scon4/` y su zip. Se compila con MSYS2 UCRT64 y GCC 16.2.0
(Rev7). Las DLL son las de los paquetes de MSYS2 instalados, sin bajar nada; el guion apunta la versión de cada una en `VERSIONES.txt`.
Lleva `licencias\` con la carpeta de licencia de cada paquete (`/ucrt64/share/licenses/<paquete>`) y el `LICENSE` del port (GPL-3.0):
**si se publica, va con la oferta del código fuente** (este repo).
- Al lado del `.exe`, las DLL de MSYS2 UCRT64 (versiones del 17/12/26):
  - SDL3 3.4.22 (Zlib);
  - libstdc++ y libgcc 16.2.0 (GPL-3.0 con la excepción de la biblioteca de GCC);
  - libwinpthread 14.0.0 (MIT y BSD-3-Clause);
  - abseil-cpp 20260817.0 (Apache-2.0);
  - libpng 1.6.59 (libpng) y zlib 1.4 (Zlib);
  - zstd 1.6.0 (BSD-3-Clause), xxhash 0.8.4 (BSD-2-Clause), sqlite 3.55.0 (dominio público), brotli 1.2.1 (MIT) y bzip2 1.0.8 (la suya);
  - freetype 2.15.0 (FTL, que es la que se usa, o GPL-2.0), harfbuzz 15.2.0 (MIT), graphite2 1.3.15 (LGPL-2.1+) y glib2 2.90.2 (LGPL-2.1+);
  - pcre2 10.49 (BSD-3-Clause), gettext-runtime 1.0 (`libintl`, LGPL-2.1+) y libiconv 1.19.1 (LGPL-2.1+).
  - Las LGPL van como DLL aparte, sin tocar, así que se pueden cambiar por otras.
- `webgpu_dawn.dll`: el Dawn precompilado de encounter/dawn v20260807.225922 (`dawn-windows-amd64.tar.gz`, sha256 en
  `port/src/gfx/CMakeLists.txt`; BSD-3-Clause). Su `LICENSE`, con los avisos de lo que lleva dentro, es el mismo fichero y sha256 que
  baja `tools/deck/construir.sh`.
  - Pide el runtime de Visual C++ de Microsoft, que **no va en el paquete** (decisión del usuario, 17/12/26). El lanzador lo comprueba.
  - `dxil.dll` y `dxcompiler.dll` (D3D12) tampoco van: se dibuja con Vulkan.
- En estático dentro de `scon4-core.exe`: aurora (MIT), Dear ImGui (MIT), Tracy (BSD-3-Clause) y fmt 12.2.1 (MIT).
- `scon4.exe` (`port/src/win32/lanzador_win32.c`), su icono (`tools/windows/png_a_ico.py`, con el dibujo de `tools/deck/icono.py`),
  `scon4-consola.bat`, `cortafuegos.bat` y `LEEME.txt`: propios (GPL-3.0-or-later).
