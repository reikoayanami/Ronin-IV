#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
# RKO (25/09/26 22:35) — G4NJDA = Naruto: Gekitou Ninja Taisen! 4 (JP, retail); SG4JDA = SCON4 2.1.0 (T2.3)
VERSIONS = [
    "G4NJDA",  # 0
    "SG4JDA",  # 1
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
# RKO (26/09/26 08:50) — T2.6: prueba de desplazamiento (requiere --non-matching)
parser.add_argument(
    "--shift-test",
    dest="shift_test",
    action="store_true",
    help="inserta 0x100 B de nops antes de game/m_game.c para comprobar que el DOL es reubicable",
)
parser.add_argument(
    "--shift-at",
    dest="shift_at",
    choices=["m_game", "text_end"],
    default="m_game",
    help="dónde meter el relleno: antes de game/m_game.c o tras el último objeto de .text (solo mueve datos/bss)",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.4"
config.objdiff_tag = "v3.8.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"  # RKO (26/09/26 09:05) — 1.2.0 rompe sjiswrap (GetProcAddressFail); 1.0.3 = pin de la plantilla

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/1.3.2"  # RKO (26/09/26 11:40) — docs/compiler.md: linkers ≤2.6 reproducen el DOL (2.7 no); compilador del juego GC/1.3.2 -O4,p


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
# RKO (25/09/26 22:35) — Vacío hasta T2.2 (splits desde G4NJDA.map) y T3 (librerías matching).
config.libs: List[Dict[str, Any]] = []

# RKO (26/09/26 12:00) — T3.3: SDK de Nintendo desde zeldaret/tp libs/dolphin (CC0, ver docs/PROVENANCE.md).
# La lista de TU sale de splits.txt; SDK_MATCHING = TU verificadas al 100 % (se enlazan en el build matching).
cflags_dolphin = [
    *cflags_base,
    "-i libs/dolphin/include",
    "-i libs/dolphin/include/dolphin",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-i libs/PowerPC_EABI_Support/Runtime/Inc",
    "-ir libs/dolphin/src",
    "-fp_contract off",
    "-char unsigned",
    "-DSDK_REVISION=2",
    "-D__GEKKO__",
]
# Unidades con el 100 % del CÓDIGO según objdiff (T3.3, sesión 1). Aún NO se enlazan: falta asignarles sus
# datos en splits.txt teniendo en cuenta el dead stripping del linker (ver docs/progress.md).
SDK_CODE_100: set = {
    "dolphin/base/PPCArch.c",
    "dolphin/os/OS.c",
    "dolphin/os/OSAlarm.c",
    "dolphin/os/OSAlloc.c",
    "dolphin/os/OSArena.c",
    "dolphin/os/OSAudioSystem.c",
    "dolphin/os/OSCache.c",
    "dolphin/os/OSError.c",
    "dolphin/os/OSFont.c",
    "dolphin/os/OSInterrupt.c",
    "dolphin/os/OSLink.c",
    "dolphin/os/OSMutex.c",
    "dolphin/os/OSReboot.c",
    "dolphin/os/OSReset.c",
    "dolphin/os/OSResetSW.c",
    "dolphin/os/OSRtc.c",
    "dolphin/os/OSSync.c",
    "dolphin/os/OSThread.c",
    "dolphin/os/OSTime.c",
    "dolphin/db/db.c",
    "dolphin/mtx/mtx.c",
    "dolphin/mtx/mtx44.c",
    "dolphin/dvd/dvdlow.c",
    "dolphin/dvd/dvdqueue.c",
    "dolphin/dvd/dvderror.c",
    "dolphin/dvd/dvdFatal.c",
    "dolphin/vi/vi.c",
    "dolphin/ai/ai.c",
    "dolphin/ar/ar.c",
    "dolphin/ar/arq.c",
    "dolphin/dsp/dsp.c",
    "dolphin/dsp/dsp_debug.c",
    "dolphin/dsp/dsp_task.c",
    "dolphin/card/CARDUnlock.c",
    "dolphin/card/CARDRdwr.c",
    "dolphin/card/CARDBlock.c",
    "dolphin/card/CARDDir.c",
    "dolphin/card/CARDCheck.c",
    "dolphin/card/CARDMount.c",
    "dolphin/card/CARDFormat.c",
    "dolphin/card/CARDCreate.c",
    "dolphin/card/CARDRead.c",
    "dolphin/card/CARDWrite.c",
    "dolphin/card/CARDDelete.c",
    "dolphin/card/CARDStat.c",
    "dolphin/card/CARDNet.c",
    "dolphin/gx/GXInit.c",
    "dolphin/gx/GXFifo.c",
    "dolphin/gx/GXAttr.c",
    "dolphin/gx/GXGeometry.c",
    "dolphin/gx/GXFrameBuf.c",
    "dolphin/gx/GXLight.c",
    "dolphin/gx/GXTexture.c",
    "dolphin/gx/GXBump.c",
    "dolphin/gx/GXTev.c",
    "dolphin/gx/GXPixel.c",
    "dolphin/gx/GXDisplayList.c",
    "dolphin/gx/GXTransform.c",
    "dolphin/gx/GXPerf.c",
    "dolphin/amcstubs/AmcExi2Stubs.c",
    "dolphin/odenotstub/odenotstub.c",
    "dolphin/exi/EXIUart.c",
    "dolphin/si/SIBios.c",
    "dolphin/si/SISamplingRate.c",
}
# TU que además cuadran en datos/relocs (verificadas con tools/sync_from_objs.py, T3.3 s3). Fuera por no casar de
# verdad: mtx.c (C_MTXRotTrig vs PSMTXRotTrig), GXFifo.c (orden .sbss), OS.c/OSCache.c/GXInit.c (PPCMthid2).
SDK_MATCHING: set = {
    "dolphin/ai/ai.c",
    "dolphin/amcstubs/AmcExi2Stubs.c",
    "dolphin/ar/ar.c",
    "dolphin/ar/arq.c",
    "dolphin/base/PPCArch.c",
    "dolphin/card/CARDBlock.c",
    "dolphin/card/CARDCheck.c",
    "dolphin/card/CARDCreate.c",
    "dolphin/card/CARDDelete.c",
    "dolphin/card/CARDDir.c",
    "dolphin/card/CARDFormat.c",
    "dolphin/card/CARDMount.c",
    "dolphin/card/CARDNet.c",
    "dolphin/card/CARDRdwr.c",
    "dolphin/card/CARDRead.c",
    "dolphin/card/CARDStat.c",
    "dolphin/card/CARDUnlock.c",
    "dolphin/card/CARDWrite.c",
    "dolphin/db/db.c",
    "dolphin/dsp/dsp.c",
    "dolphin/dsp/dsp_debug.c",
    "dolphin/dsp/dsp_task.c",
    "dolphin/dvd/dvdFatal.c",
    "dolphin/dvd/dvderror.c",
    "dolphin/dvd/dvdlow.c",
    "dolphin/dvd/dvdqueue.c",
    "dolphin/exi/EXIUart.c",
    "dolphin/gx/GXAttr.c",
    "dolphin/gx/GXBump.c",
    "dolphin/gx/GXDisplayList.c",
    "dolphin/gx/GXFrameBuf.c",
    "dolphin/gx/GXGeometry.c",
    "dolphin/gx/GXLight.c",
    "dolphin/gx/GXPerf.c",
    "dolphin/gx/GXPixel.c",
    "dolphin/gx/GXTev.c",
    "dolphin/gx/GXTexture.c",
    "dolphin/gx/GXTransform.c",
    "dolphin/mtx/mtx44.c",
    "dolphin/odenotstub/odenotstub.c",
    "dolphin/os/OSAlarm.c",
    "dolphin/os/OSAlloc.c",
    "dolphin/os/OSArena.c",
    "dolphin/os/OSAudioSystem.c",
    "dolphin/os/OSError.c",
    "dolphin/os/OSFont.c",
    "dolphin/os/OSInterrupt.c",
    "dolphin/os/OSLink.c",
    "dolphin/os/OSMutex.c",
    "dolphin/os/OSReboot.c",
    "dolphin/os/OSReset.c",
    "dolphin/os/OSResetSW.c",
    "dolphin/os/OSRtc.c",
    "dolphin/os/OSSync.c",
    "dolphin/os/OSThread.c",
    "dolphin/os/OSTime.c",
    "dolphin/si/SIBios.c",
    "dolphin/si/SISamplingRate.c",
    "dolphin/vi/vi.c",
}


def sdk_libs() -> List[Dict[str, Any]]:
    import re as _re
    by_lib: Dict[str, List[Object]] = {}
    for line in (Path("config") / config.version / "splits.txt").read_text().splitlines():
        m = _re.match(r"^(dolphin/([^/]+)/[^:]+):", line)
        if not m:
            continue
        unit, lib = m.group(1), m.group(2)
        src = unit[len("dolphin/"):]
        if not (Path("libs/dolphin/src") / src).exists():
            continue
        by_lib.setdefault(lib, []).append(Object(unit in SDK_MATCHING, unit, source=src))
    return [{"lib": lib, "src_dir": "libs/dolphin/src", "mw_version": "GC/1.2.5n", "cflags": cflags_dolphin,
             "progress_category": "sdk", "objects": objs} for lib, objs in by_lib.items()]


config.libs.extend(sdk_libs())

# RKO (26/09/26 08:45) — T3.4: MSL_C, Runtime y MetroTRK desde zeldaret/tww (CC0, libs/tww). Cabeceras propias de
# tww (aisladas de las de tp que usa el SDK). Compilador/flags como en tww: MSL/Runtime GC/1.3, TRK GC/1.3.2.
_cflags_tww_base = [f for f in cflags_base if f != "-i include"] + [
    "-i libs/tww/include",
    "-i libs/tww/src",
    "-i libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include",
    "-i libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-i libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include",
    "-i libs/tww/src/PowerPC_EABI_Support/Runtime/Inc",
    "-i libs/tww/src/PowerPC_EABI_Support/MetroTRK",
    "-DVERSION=1",
]
cflags_runtime_tww = [*_cflags_tww_base, "-use_lmw_stmw on", "-str reuse,pool,readonly", "-common off",
                      "-inline deferred,auto", "-char signed"]
cflags_trk = [*_cflags_tww_base, "-use_lmw_stmw on", "-rostr", "-str reuse", "-common off",
              "-inline deferred,auto", "-char signed", "-sdata 0", "-sdata2 0"]
# Flags extra por TU (copiados de configure.py de tww).
TWW_EXTRA_CFLAGS = {
    "TRK_MINNOW_DOLPHIN/mainloop.c": ["-enum min"],
    "TRK_MINNOW_DOLPHIN/nubevent.c": ["-enum min"],
    "MSL_C/alloc.c": ["-inline noauto"],
    "MSL_C/ansi_fp.c": ["-inline noauto"],
    "MSL_C/file_io.c": ["-inline noauto"],
    "MSL_C/mbstring.c": ["-inline noauto"],
    "Runtime.PPCEABI.H/GCN_mem_alloc.o": ["-str reuse,nopool,readonly"],
}
# TU que casan en código, datos y relocs (verificadas con tools/sync_from_objs.py).
TWW_MATCHING: set = {
    "MSL_C/FILE_POS.C",
    "MSL_C/abort_exit.c",
    "MSL_C/ansi_fp.c",
    "MSL_C/buffer_io.c",
    "MSL_C/ctype.c",
    "MSL_C/direct_io.c",
    "MSL_C/e_acos.c",
    "MSL_C/e_asin.c",
    "MSL_C/e_atan2.c",
    "MSL_C/e_fmod.c",
    "MSL_C/e_pow.c",
    "MSL_C/e_rem_pio2.c",
    "MSL_C/file_io.c",
    "MSL_C/k_cos.c",
    "MSL_C/k_rem_pio2.c",
    "MSL_C/k_sin.c",
    "MSL_C/k_tan.c",
    "MSL_C/mbstring.c",
    "MSL_C/mem.c",
    "MSL_C/mem_funcs.c",
    "MSL_C/misc_io.c",
    "MSL_C/s_atan.c",
    "MSL_C/s_copysign.c",
    "MSL_C/s_cos.c",
    "MSL_C/s_floor.c",
    "MSL_C/s_frexp.c",
    "MSL_C/s_ldexp.c",
    "MSL_C/s_modf.c",
    "MSL_C/s_sin.c",
    "MSL_C/s_tan.c",
    "MSL_C/uart_console_io.c",
    "MSL_C/w_acos.c",
    "MSL_C/w_asin.c",
    "MSL_C/w_atan2.c",
    "MSL_C/w_fmod.c",
    "MSL_C/wchar_io.c",
    "Runtime.PPCEABI.H/GCN_mem_alloc.o",
    "Runtime.PPCEABI.H/__mem.c",
    "Runtime.PPCEABI.H/__va_arg.c",
    "Runtime.PPCEABI.H/global_destructor_chain.c",
    "TRK_MINNOW_DOLPHIN/flush_cache.c",
    "TRK_MINNOW_DOLPHIN/main_TRK.c",
    "TRK_MINNOW_DOLPHIN/mainloop.c",
    "TRK_MINNOW_DOLPHIN/mpc_7xx_603e.c",
    "TRK_MINNOW_DOLPHIN/mutex_TRK.c",
    "TRK_MINNOW_DOLPHIN/targcont.c",
    "TRK_MINNOW_DOLPHIN/target_options.c",
    "TRK_MINNOW_DOLPHIN/usr_put.c",
}
TWW_LIBS = {  # lib → (mw_version, cflags)
    "TRK_MINNOW_DOLPHIN": ("GC/1.3.2", cflags_trk),
    "Runtime.PPCEABI.H": ("GC/1.3", cflags_runtime_tww),
    "MSL_C": ("GC/1.3", cflags_runtime_tww),
}


def tww_libs() -> List[Dict[str, Any]]:
    import re as _re
    src_dir = Path("libs/tww/src")
    by_name = {f.name.lower(): f.relative_to(src_dir).as_posix() for f in src_dir.rglob("*") if f.suffix in (".c", ".cp")}
    by_lib: Dict[str, List[Object]] = {}
    for line in (Path("config") / config.version / "splits.txt").read_text().splitlines():
        m = _re.match(r"^((TRK_MINNOW_DOLPHIN|Runtime\.PPCEABI\.H|MSL_C)/([^:]+)):", line)
        if not m or m.group(3).endswith(".s"):
            continue
        src = by_name.get(_re.sub(r"\.o$", ".c", m.group(3).lower()))
        if not src:
            continue
        unit = m.group(1)
        by_lib.setdefault(m.group(2), []).append(
            Object(unit in TWW_MATCHING, unit, source=src, extra_cflags=TWW_EXTRA_CFLAGS.get(unit, [])))
    return [{"lib": lib, "src_dir": str(src_dir), "mw_version": TWW_LIBS[lib][0], "cflags": TWW_LIBS[lib][1],
             "progress_category": "sdk", "objects": objs} for lib, objs in by_lib.items()]


config.libs.extend(tww_libs())

# RKO (26/09/26 09:05) — T3.5: MusyX desde AxioDL/musyx (MIT, libs/musyx), objetivo Dolphin. Cabeceras del SDK de tp.
MUSYX_VERSION = (2, 0, 3)
cflags_musyx = [
    *[f for f in cflags_base if f != "-str reuse"],
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-i libs/musyx/include",
    "-i libs/musyx/compat",
    "-i libs/musyx/src/musyx/runtime",
    "-i libs/dolphin/include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-i libs/PowerPC_EABI_Support/Runtime/Inc",
    "-i libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",  # solo math.h (tp no la trae)
    "-i libs/tww/src/PowerPC_EABI_Support/Runtime/Inc",  # __va_arg.h
    "-DMUSY_TARGET=1",  # MUSY_TARGET_DOLPHIN (numérico: algunas cabeceras lo evalúan antes de platform.h)
    "-DMUSY_VERSION_MAJOR=%d" % MUSYX_VERSION[0],
    "-DMUSY_VERSION_MINOR=%d" % MUSYX_VERSION[1],
    "-DMUSY_VERSION_PATCH=%d" % MUSYX_VERSION[2],
]
MUSYX_EXTRA_CFLAGS: Dict[str, List[str]] = {}
# TU que casan en código, datos y relocs (verificadas con tools/sync_from_objs.py).
MUSYX_MATCHING: set = {
    "musyx/HARDWARE.C",
    "musyx/delay_fx.c",
    "musyx/hw_aramdma.c",
    "musyx/hw_dolphin.c",
    "musyx/hw_dspctrl.c",
    "musyx/hw_memory.c",
    "musyx/reverb_fx.c",
    "musyx/s_data.c",
    "musyx/seq_api.c",
    "musyx/snd3d.c",
    "musyx/snd_init.c",
    "musyx/snd_math.c",
    "musyx/snd_midictrl.c",
    "musyx/snd_service.c",
    "musyx/snd_synthapi.c",
    "musyx/stream.c",
    "musyx/synth.c",
    "musyx/synth_ac.c",
    "musyx/synth_vsamples.c",
    "musyx/synthdata.c",
    "musyx/synthvoice.c",
}


def musyx_libs() -> List[Dict[str, Any]]:
    import re as _re
    src_dir = Path("libs/musyx/src")
    by_name = {f.name.lower(): f.relative_to(src_dir).as_posix() for f in src_dir.rglob("*") if f.suffix.lower() == ".c"}
    objs = []
    for line in (Path("config") / config.version / "splits.txt").read_text().splitlines():
        m = _re.match(r"^(musyx/([^:/]+)):", line)
        if m and m.group(2).lower() in by_name:
            unit = m.group(1)
            objs.append(Object(unit in MUSYX_MATCHING, unit, source=by_name[m.group(2).lower()],
                               extra_cflags=MUSYX_EXTRA_CFLAGS.get(unit, [])))
    return [{"lib": "musyx", "src_dir": str(src_dir), "mw_version": "GC/1.3.2", "cflags": cflags_musyx,
             "progress_category": "sdk", "objects": objs}]


config.libs.extend(musyx_libs())

# RKO (27/09/26 00:40) — T5.1: código de juego (F5). Compilador GC/1.3.2 (docs/compiler.md). Las TU que en el DOL son
# C++ (nombres mangled) llevan -lang c++; el fuente es el subconjunto común C/C++ (el port lo compila como C).
cflags_game = [
    *cflags_base,
    "-i libs/dolphin/include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/Runtime/Inc",
]
CXX = ["-lang c++"]
config.libs.append({
    "lib": "game",
    "mw_version": "GC/1.3.2",
    "cflags": cflags_game,
    "progress_category": "game",
    "objects": [
        Object(Matching, "game/m_game.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (GAME_Battle, GAME_Main en asm)
        Object(Matching, "game/m_game2.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de m_game.c: tarea de partida (asm + C del port)
        # SG4JDA: 4 parches de SCON4 en main (hook C2 + 3 nop) → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/m_main.c", extra_cflags=[*CXX, "-inline noauto"]),
        Object(Matching, "game/m_boot.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial, 4 en asm
        Object(Matching, "game/dbgline.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # líneas de depuración (asm + C del port)
        # RKO (08/10/26 13:51) — T5.54: trozo sin nombre en el hueco entre dbgline.c y slib_res.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_8000e000.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: impresión de depuración (GLIB_DPrintf, fn_8000E654, fn_8000E6A0 y vecinas) (asm + C del port)
        Object(Matching, "game/slib_res.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial, 3 en asm
        Object(Matching, "game/slib_msg.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # mensajes de sistema y modo de SLIB (asm + C del port)
        Object(Matching, "game/slib_file.c", extra_cflags=[*CXX, "-inline noauto"]),
        # SG4JDA: SCON4 parchea SLIB_MainPause+0x40 (sth → nop); el C lo expresa con SCON4() pero el DOL del mod
        # sigue enlazando el asm (el nop in situ no se genera desde C).
        Object(Matching, "game/pad.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (Pad_Init)
        # RKO (08/10/26 13:51) — T5.54: trozo sin nombre en el hueco entre pad.c y slib_pause.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80014480.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: HSD_Do_Nothing, fn_80014484, fn_800146CC, fn_80014740 (modo de juego) (asm + C del port)
        # HSD (sysdolphin) en C; decomp propio
        Object(Matching, "game/initialize.c", extra_cflags=["-inline noauto"]),  # 4 funciones en asm
        Object(Matching, "game/video.c", extra_cflags=["-inline noauto"]),  # 6 funciones en asm
        Object(Matching, "sysdolphin/baselib/object.c", extra_cflags=["-inline noauto"]),  # hsdObj
        Object(Matching, "sysdolphin/baselib/class.c", extra_cflags=["-inline noauto"]),  # asm original + C del port
        Object(Matching, "sysdolphin/baselib/memory.c", extra_cflags=["-inline noauto"]),  # callbacks de memoria de HSD
        Object(Matching, "sysdolphin/baselib/archive.c", extra_cflags=["-inline noauto"]),  # asm original + C del port
        Object(Matching, "sysdolphin/baselib/objalloc.c", extra_cflags=["-inline noauto"]),  # reservas de objetos de HSD
        Object(Matching, "sysdolphin/baselib/id.c", extra_cflags=["-inline noauto"]),  # tabla de IDs de HSD
        Object(Matching, "sysdolphin/baselib/wobj.c", extra_cflags=["-inline noauto"]),  # objetos de mundo de HSD (asm + C del port)
        Object(Matching, "sysdolphin/baselib/random.c", extra_cflags=["-inline noauto"]),  # generador aleatorio de HSD (asm + C del port)
        # RKO (03/10/26 17:20) — T5.51: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "sysdolphin/baselib/bytecode.c", extra_cflags=["-inline noauto"]),  # evaluador de bytecode de HSD (asm + C del port)
        # RKO (02/10/26 17:48) — T5.48: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "sysdolphin/baselib/mtx.c", extra_cflags=["-inline noauto"]),  # primer trozo de mtx.c: inversa concatenada, rotación, traslación y escala de una matriz (asm + C del port)
        Object(Matching, "sysdolphin/baselib/mtx2.c", extra_cflags=["-inline noauto"]),  # trozo de mtx.c: HSD_MtxSRT
        Object(Matching, "sysdolphin/baselib/mtx3.c", extra_cflags=["-inline noauto"]),  # trozo de mtx.c: HSD_MtxSRTQuat (asm + C del port)
        Object(Matching, "sysdolphin/baselib/mtx4.c", extra_cflags=["-inline noauto"]),  # trozo final de mtx.c: reservas de vectores y matrices
        # RKO (01/10/26 07:50) — T5.46: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "sysdolphin/baselib/jobj.c", extra_cflags=["-inline noauto"]),  # primer trozo de jobj.c: dependencias de matrices (asm + C del port)
        Object(Matching, "sysdolphin/baselib/jobj2.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: recorrido del árbol
        Object(Matching, "sysdolphin/baselib/jobj3.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: matrices, animaciones, dibujo (asm + C del port)
        Object(Matching, "sysdolphin/baselib/jobj4.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: carga, referencias, hijos
        Object(Matching, "sysdolphin/baselib/jobj5.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: hermano anterior, flags
        Object(Matching, "sysdolphin/baselib/jobj6.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: reserva y JObj actual
        Object(Matching, "sysdolphin/baselib/jobj7.c", extra_cflags=["-inline noauto"]),  # trozo de jobj.c: IK, preparar matriz (asm + C del port)
        Object(Matching, "sysdolphin/baselib/jobj8.c", extra_cflags=["-inline noauto"]),  # trozo final de jobj.c: la clase hsdJObj
        Object(Matching, "sysdolphin/baselib/dobj.c", extra_cflags=["-inline noauto"]),  # DObj (MObj + PObj)
        # RKO (02/10/26 14:13) — T5.47: hueco sin TU 0x801D5ED8-0x801D7510 entre debug.c y gobjproc.c (sin parches de SCON4)
        Object(Matching, "game/code_801d5ed8.c", extra_cflags=["-inline noauto"]),  # trozo sin nombre: primitivas de depuración (puntos, líneas, texto) (asm + C del port)
        Object(Matching, "game/gobjproc.c", extra_cflags=["-inline noauto"]),  # GObj: procesos
        Object(Matching, "game/gobjplink.c", extra_cflags=["-inline noauto"]),  # GObj: crear/destruir/mover (p_link)
        Object(Matching, "game/gobjgxlink.c", extra_cflags=["-inline noauto"]),  # GObj: listas de dibujo
        Object(Matching, "game/gobjobject.c", extra_cflags=["-inline noauto"]),  # GObj: búsqueda y objeto HSD
        Object(Matching, "game/gobjuserdata.c", extra_cflags=["-inline noauto"]),  # GObj: datos de usuario
        Object(Matching, "game/gobj.c", extra_cflags=["-inline noauto"]),  # GObj: bucle de procesos, dibujo, inicialización
        Object(Matching, "sysdolphin/baselib/util.c", extra_cflags=["-inline noauto"]),  # utilidades de HSD
        Object(Matching, "sysdolphin/baselib/aobj.c", extra_cflags=["-inline noauto"]),  # trozo de aobj.c: reserva
        Object(Matching, "sysdolphin/baselib/fobj.c", extra_cflags=["-inline noauto"]),  # trozo de fobj.c: reserva
        Object(Matching, "sysdolphin/baselib/list.c", extra_cflags=["-inline noauto"]),  # trozo de list.c: reservas + SListAlloc
        Object(Matching, "sysdolphin/baselib/list2.c", extra_cflags=["-inline noauto"]),  # trozo de list.c: SListAppend/Prepend/Remove (asm + C del port)
        Object(Matching, "sysdolphin/baselib/robj.c", extra_cflags=["-inline noauto"]),  # trozo de robj.c: reservas
        Object(Matching, "sysdolphin/baselib/tev.c", extra_cflags=["-inline noauto"]),  # trozo de tev.c: reservas
        Object(Matching, "sysdolphin/baselib/tev2.c", extra_cflags=["-inline noauto"]),  # RKO (02/10/26 14:12) — T5.47: trozo de tev.c: canales, coordenadas, etapas y registros TEV del estado (asm + C del port)
        Object(Matching, "sysdolphin/baselib/shadow.c", extra_cflags=["-inline noauto"]),  # trozo de shadow.c: reserva
        # RKO (01/10/26 07:49) — T5.46: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "sysdolphin/baselib/shadow2.c", extra_cflags=["-inline noauto"]),  # trozo de shadow.c: sombras de HSD (asm + C del port)
        Object(Matching, "sysdolphin/baselib/fog.c", extra_cflags=["-inline noauto"]),  # niebla de HSD (asm + C del port)
        # RKO (02/10/26 19:59) — T5.49: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "sysdolphin/baselib/perf.c", extra_cflags=["-inline noauto"]),  # contador de mezclas de envelope de HSD (asm + C del port)
        # RKO (04/11/26 20:17) — T5.80: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "sysdolphin/baselib/hash.c", extra_cflags=["-inline noauto"]),  # tabla hash de HSD: HSD_HashSearch (asm + C del port)
        # RKO (02/10/26 14:12) — T5.47: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "sysdolphin/baselib/texp.c", extra_cflags=["-inline noauto"]),  # expresiones TEV de HSD (TExp): construcción, registros, compilación (asm + C del port)
        # RKO (02/10/26 17:48) — T5.48: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "sysdolphin/baselib/texpdag.c", extra_cflags=["-inline noauto"]),  # DAG de las TExp: registros, orden y planificación de etapas (asm + C del port)
        Object(Matching, "sysdolphin/baselib/texpopt.c", extra_cflags=["-inline noauto"]),  # optimización de las TExp: simplificar fuentes, fusionar etapas, rango TEV (asm + C del port)
        # RKO (04/11/26 20:17) — T5.80: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "sysdolphin/baselib/debug.c", extra_cflags=["-inline noauto"]),  # depuración de HSD: HSD_SaveContext, __assert, HSD_Panic (asm + C del port)
        Object(Matching, "game/displayfunc.c", extra_cflags=["-inline noauto"]),  # trozo de displayfunc.c: reserva de la lista Z
        Object(Matching, "game/displayfunc2.c", extra_cflags=["-inline noauto"]),  # displayfunc.c: lista Z y modos de dibujo (asm + C del port)
        # RKO (01/10/26 07:51) — T5.46: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído)
        Object(Matching, "game/mobj.c", extra_cflags=["-inline noauto"]),  # primer trozo de mobj.c: MObj actual, flags y animación (asm + C del port)
        Object(Matching, "game/mobj2.c", extra_cflags=["-inline noauto"]),  # trozo de mobj.c: carga de MObj
        Object(Matching, "game/mobj3.c", extra_cflags=["-inline noauto"]),  # trozo de mobj.c: TEV del material, preparar/deshacer (asm + C del port)
        Object(Matching, "game/mobj4.c", extra_cflags=["-inline noauto"]),  # trozo final de mobj.c: clase hsdMObj
        Object(Matching, "game/tobj.c", extra_cflags=["-inline noauto"]),  # RKO (02/10/26 14:11) — T5.47: primer trozo de tobj.c: animación de las TObj (asm + C del port)
        Object(Matching, "game/tobj2.c", extra_cflags=["-inline noauto"]),  # trozo de tobj.c: carga de TObj
        Object(Matching, "game/tobj3.c", extra_cflags=["-inline noauto"]),  # RKO (02/10/26 14:11) — T5.47: trozo de tobj.c: matrices de textura, coordenadas, TEV y HSD_TObjSetup (asm + C del port)
        Object(Matching, "game/tobj4.c", extra_cflags=["-inline noauto"]),  # trozo final de tobj.c: clase hsdTObj
        Object(Matching, "game/pobj.c", extra_cflags=["-inline noauto"]),  # RKO (01/10/26 07:51) — T5.46: primer trozo de pobj.c: animación de los PObj (asm + C del port)
        Object(Matching, "game/pobj2.c", extra_cflags=["-inline noauto"]),  # trozo de pobj.c: carga de PObj y referencias
        Object(Matching, "game/pobj3.c", extra_cflags=["-inline noauto"]),  # RKO (02/10/26 14:12) — T5.47: trozo de pobj.c: formas animadas, matrices de modelo y HSD_PObjDisp (asm + C del port)
        Object(Matching, "game/pobj4.c", extra_cflags=["-inline noauto"]),  # trozo final de pobj.c: clase hsdPObj
        Object(Matching, "sysdolphin/baselib/controller.c", extra_cflags=["-inline noauto"]),  # TU parcial (cola), 2 en asm
        Object(Matching, "sysdolphin/baselib/controller2.c", extra_cflags=["-inline noauto"]),  # 2.º trozo (HSD_PadInit, asm)
        Object(Matching, "sysdolphin/baselib/controller3.c", extra_cflags=["-inline noauto"]),  # mandos de HSD: recorte, conversión a direcciones, estados maestro/copia (asm + C del port)
        Object(Matching, "sysdolphin/baselib/rumble.c", extra_cflags=["-inline noauto"]),  # vibración de HSD (asm + C del port)
        Object(Matching, "game/state.c", extra_cflags=["-inline noauto"]),  # HSD state (caché del estado de GX: modo Z, actualización de color/alfa…; asm + C del port)
        Object(Matching, "sysdolphin/baselib/cobj.c", extra_cflags=["-inline noauto"]),  # HSD cobj (cámaras; asm + C del port)
        # RKO (30/09/26 22:34) — T5.45: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído); list2.c va junto a list.c
        Object(Matching, "game/lobj.c", extra_cflags=["-inline noauto"]),  # HSD lobj (luces; asm + C del port)
        Object(Matching, "sysdolphin/baselib/aobj2.c", extra_cflags=["-inline noauto"]),  # trozo de aobj.c: AObj y recorrido de animaciones (asm + C del port)
        Object(Matching, "sysdolphin/baselib/fobj2.c", extra_cflags=["-inline noauto"]),  # trozo de fobj.c: curvas de animación FObj (asm + C del port)
        Object(Matching, "sysdolphin/baselib/robj2.c", extra_cflags=["-inline noauto"]),  # trozo de robj.c: RObj y Rvalue (asm + C del port)
        Object(Matching, "sysdolphin/baselib/spline.c", extra_cflags=["-inline noauto"]),  # splines de HSD (asm + C del port)
        # RKO (30/09/26 22:42) — T5.45: primera TU de sysdolphin/particle (flags como las de baselib)
        # RKO (03/10/26 18:09) — T5.52: el resto de sysdolphin/particle con split y sin fuente hasta ahora (sin parches de SCON4)
        Object(Matching, "sysdolphin/particle/particle.c", extra_cflags=["-inline noauto"]),  # banco de datos y vida de las partículas (asm + C del port)
        Object(Matching, "sysdolphin/particle/psinterpret.c", extra_cflags=["-inline noauto"]),  # intérprete de partículas por frame (asm + C del port)
        Object(Matching, "sysdolphin/particle/generator.c", extra_cflags=["-inline noauto"]),  # generadores de partículas de HSD (asm + C del port)
        Object(Matching, "sysdolphin/particle/psappsrt.c", extra_cflags=["-inline noauto"]),  # AppSRT de generadores y partículas (asm + C del port)
        # RKO (09/10/26 19:35) — T5.56: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "sysdolphin/particle/psdisptev.c", extra_cflags=["-inline noauto"]),  # TEV del dibujo de partículas (asm + C del port)
        Object(Matching, "sysdolphin/particle/pslist.c", extra_cflags=["-inline noauto"]),  # listas de partículas (asm + C del port)
        Object(Matching, "game/seq_work.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (asm)
        Object(Matching, "game/obj.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # TU parcial, C; 4 en asm
        Object(Matching, "game/tcg_cell.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (s_lpCTD, TCG_FreeCellData)
        Object(Matching, "game/tcg_upd.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de tcg_cell.c: TCG_UpdateCellData (asm + C del port)
        Object(Matching, "game/tcgseq_req.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial
        Object(Matching, "game/seq_req.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial
        Object(Matching, "game/model0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo anterior de model.c: huecos de animación
        Object(Matching, "game/model2.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de model.c: animaciones (asm + C del port)
        Object(Matching, "game/modeldyn.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # animación procedural de articulaciones (asm + C del port); RKO (02/10/26 17:52) — T5.48: ampliada hasta 0x8007A60C (fn_80077014)
        Object(Matching, "game/jmtx.c", extra_cflags=["-inline noauto"]),  # matriz de un JObj
        # RKO (02/10/26 20:01) — T5.49: trozo sin nombre en el hueco entre jmtx.c y vec3.c (dtk enlazaba su asm extraído)
        Object(Matching, "game/code_80087b48.c", extra_cflags=["-inline noauto"]),  # trozo sin nombre: fn_80087D6C, fn_80087F84 y vecinas (asm + C del port)
        Object(Matching, "game/vec3.c", extra_cflags=["-inline noauto"]),  # traslación de una matriz
        # RKO (03/10/26 14:38) — T5.51: trozo sin nombre en el hueco entre vec3.c y vec4.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80088130.c", extra_cflags=["-inline noauto"]),  # trozo sin nombre: utilidades de vectores de los huesos dinámicos (asm + C del port)
        Object(Matching, "game/vec4.c", extra_cflags=["-inline noauto"]),  # utilidades de vectores
        # RKO (08/10/26 13:51) — T5.54: trozo sin nombre en el hueco entre vec4.c y memory_card.c (dtk enlazaba su asm extraído); SG4JDA: SCON4 escribe en fn_8008A09C y _queryContinueWithoutSaving → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/code_80088390.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: partida guardada y tarjeta (fn_80089244, fn_80089308, fn_8008C7F4, CARDProbeAndSet y vecinas) (asm + C del port)
        Object(Matching, "game/obj0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo anterior de obj.c: iniciar hueco
        Object(Matching, "game/model1.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de model.c: matrices de huecos, pool (asm + C del port)
        Object(Matching, "game/model.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # TU parcial: modelos (JObj) de objetos
        Object(Matching, "game/chr_obj.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # TU parcial: personajes/objetos del menú
        Object(Matching, "game/chr_obj2.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # 2.º trozo: huecos de personaje
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(MatchingFor("G4NJDA"), "game/code_8002e6dc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: 4 funciones; SCON4 parchea fn_8002E6DC (asm + C del port)
        Object(Matching, "game/chr_init.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # alta de personajes
        # RKO (16/10/26 18:07) — T5.68: último hueco de juego entre chr_init.c y code_80057144.c
        Object(Matching, "game/code_8005633c.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: 7 funciones (asm + C del port)
        # RKO (08/10/26 13:51) — T5.54: tramo 0x80057144-0x80057598 del hueco entre chr_init.c y chr_tbl.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80057144.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: récords (load_all_high_scores, load_high_scores) (asm + C del port)
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(Matching, "game/code_80057598.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: misiones y vecinos (asm + C del port)
        Object(Matching, "game/chr_tbl.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # tablas de personajes y escenarios elegibles (asm + C del port)
        # RKO (01/10/26 07:58) — T5.46: hueco sin TU 0x8005D4C8-0x80062050 entre chr_tbl.c y stage.c
        Object(Matching, "game/code_8005d4c8.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: proyectiles, fn_8005FE04, agarres (asm + C del port)
        Object(Matching, "game/chr_file.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # TU parcial: rutas de ficheros por tipo
        # RKO (16/11/26 14:38) — T8.5 (A): TU del mapa sin fuente (dtk enlazaba su asm extraído); sin parches de SCON4 en 0x8008D5AC-0x8008EBA0
        Object(Matching, "game/memory_card.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # capa del juego sobre el CARD del SDK (asm + C del port)
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre memory_card.c y seq_cmdtcg.c (dtk enlazaba su asm extraído); SG4JDA: SCON4 cambia un li en fn_80090320+0x14 → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/code_8008eba0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: tarjeta de memoria y sus mensajes (fn_80090A84, fn_800908C8 y vecinas) (asm + C del port)
        # SG4JDA: hook C2 de SCON4 en el grupo 0x3C → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/seq_cmdtcg.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # TCGSEQ_Task + grupos TCG (asm)
        Object(Matching, "game/seq_cmdtcg2.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # 2.º trozo (grupo 0x36)
        Object(Matching, "game/fade.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (setters de fundido)
        Object(Matching, "game/seq_cmdcmn.c", extra_cflags=[*CXX, "-inline noauto"]),  # TU parcial (SEQ_CmdI)
        Object(Matching, "game/seq_cmdcmn3.c", extra_cflags=[*CXX, "-inline noauto"]),  # 3.er trozo (SEQ_CmdP)
        Object(Matching, "game/seq_cmdcmn2.c", extra_cflags=[*CXX, "-inline noauto"]),  # 2.º trozo (SEQ_CmdSEQ2)
        Object(Matching, "game/seq_cmdcmn4.c", extra_cflags=[*CXX, "-inline noauto"]),  # 4.º trozo (SEQ_CmdF, SEQ_CmdIL: asm + C del port)
        Object(Matching, "game/seq_cmdcmn5.c", extra_cflags=[*CXX, "-inline noauto"]),  # RKO (01/10/26 07:56) — T5.46: 5.º trozo (SEQ_CmdRGB, SEQ_CmdFM, SEQ_CmdFV, SEQ_CmdIV: asm + C del port)
        Object(Matching, "game/seq.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # grupos 0x1C-0x16 (asm) + C del port (0x16)
        Object(Matching, "game/seq4.c", extra_cflags=[*CXX, "-inline noauto"]),  # trozo de seq.c (SEQ_CmdPAUSE)
        Object(Matching, "game/seq7.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupos 0x14/0x13/0x12, OBJ, 0x10: asm + C parcial)
        Object(Matching, "game/seq3.c", extra_cflags=[*CXX, "-inline noauto"]),  # trozo de seq.c (SEQ_CmdFILE)
        Object(Matching, "game/seq8.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupo 0x61: asm + C parcial)
        Object(Matching, "game/seq9.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupos 0x20-0x1D: asm + C del port)
        # SG4JDA: parches de SCON4 en el grupo 0x55 (ojos) → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/seq11.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (CmdMEM, grupos 0x56/0x55: asm + C del port)
        Object(Matching, "game/fade2.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # fundidos de fondo (asm + C del port)
        Object(Matching, "game/gfx2d2.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # velo de pantalla, mensajes de sistema, grabación de partidas (asm + C del port)
        Object(Matching, "game/gfx2d.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # sistema 2D: arranque y reinicio (asm + C del port)
        Object(Matching, "game/txtscr.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # pantallas de texto (setters) (asm + C del port)
        # RKO (01/10/26 08:06) — T5.46: hueco sin TU 0x8007F7E0-0x80083E70 entre txtscr.c y tex2d.c
        Object(Matching, "game/code_8007f7e0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: intérprete y búfer de texto (read_text_opcode, set_text_*) (asm + C del port)
        Object(Matching, "game/tex2d.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # primitivas 2D (asm + C del port)
        Object(Matching, "game/texture.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # registro de texturas por id
        # RKO (01/10/26 08:08) — T5.46: hueco sin TU 0x800854D0-0x80085D44 entre texture.c y d_put.c
        Object(Matching, "game/code_800854d0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80085B2C, set_DAT_80277148 y vecinas (asm + C del port)
        # RKO (04/10/26 11:04) — T5.53: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/d_put.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # carga de la textura del dibujo 2D (fn_80085D44: asm + C del port)
        # RKO (16/10/26 18:07) — T5.68: hueco entre d_put.c y gfx2d.c
        Object(Matching, "game/code_80086478.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80086478 (asm + C del port)
        # RKO (08/10/26 15:47) — T5.54: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/psdisp.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # dibujo de las partículas de HSD (asm + C del port de sus subrutinas)
        # RKO (08/10/26 15:47) — T5.54: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/audio.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # capa de audio del juego sobre MusyX (asm + C del port)
        Object(Matching, "game/scene_draw.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # dibujo de la escena por cámara (asm + C del port)
        Object(Matching, "game/model_pos.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # posición y orientación de los modelos (asm + C del port)
        Object(Matching, "game/stage.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # referencia del escenario
        # RKO (02/10/26 21:27) — T5.50: trozo sin nombre en el hueco entre stage.c y chr_misc.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_800620c8.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_800627C8 (borrado de los modelos del escenario) y vecinas del grupo 0x23 (asm + C del port)
        Object(Matching, "game/chr_phys.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # física del personaje (asm + C del port)
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre chr_phys.c y code_80042c40.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80042b30.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80042B30, fn_80042B58, fn_80042BAC (asm + C del port)
        # RKO (01/10/26 07:58) — T5.46: SG4JDA: SCON4 parchea 4 máscaras de fn_80042C40 → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/code_80042c40.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80042C40 (asm + C del port)
        # RKO (08/10/26 13:51) — T5.54: primer tramo (0x80042DE8-0x80044B80) del hueco entre code_80042c40.c y code_8004cfac.c, hasta la primera función con parches de SCON4 (dtk enlazaba su asm extraído; sin parches en el tramo)
        Object(Matching, "game/code_80042de8.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80042DE8, preparación de menús y opciones del modo entrenamiento (asm + C del port)
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(MatchingFor("G4NJDA"), "game/code_80044b80.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: modo entrenamiento, selección y menús de combate; 19 parches de SCON4 (asm + C del port)
        # RKO (02/10/26 17:54) — T5.48: hueco sin TU 0x80042DE8-0x80052A00; trozo desde start_menu_debug (último parche de SCON4 del hueco) hasta chr_util.c, sin parches
        Object(Matching, "game/code_8004cfac.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: menú de depuración, textos del combate, fn_8004F3F0, karasu_logic… (asm + C del port)
        Object(Matching, "game/chr_look.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # objetivo de la mirada de los huesos (asm + C del port)
        # RKO (30/09/26 22:40) — T5.45: hueco sin TU 0x8001B528-0x8002A7BC entre chr_look.c y chr_obj.c
        Object(Matching, "game/camera.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # sistema de cámara del combate (asm + C del port)
        Object(Matching, "game/chr_misc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # estado +0x7FC
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre chr_misc.c y scene_draw.c (dtk enlazaba su asm extraído); SG4JDA: dos C2 de SCON4 en throw_break_check → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/code_80063284.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: agarres (throw_break_check, throw_logic, is_throw_connected) (asm + C del port)
        # RKO (01/10/26 08:04) — T5.46: hueco sin TU 0x800E5BC0-0x800E6298 entre eft_main.c y eft_fam.c
        Object(Matching, "game/code_800e5bc0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: pools de efectos, DoNothingExit/EnterLoop (asm + C del port)
        Object(Matching, "game/eft_fam.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # familias de partículas del personaje (asm + C del port)
        # RKO (03/10/26 21:07) — T5.52: trozo sin nombre en el hueco entre eft_fam.c y eft_scmd.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_800e657c.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: sistema de efectos e inicialización de partículas (asm + C del port)
        Object(Matching, "game/pad0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # mandos del juego: lectura por frame, sticks, vibración (asm + C del port)
        # RKO (23/11/26 13:39) — T8.22 (C): el reproductor HVQM4 pasa de asm extraído a TU (asm para mwcc + C del port); SG4JDA: SCON4 pone un blr en la entrada de h4m_play → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/HVQM4PlayerEx.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # reproductor HVQM4: colas, hilo decodificador, ritmo y h4m_play (asm + C del port)
        Object(Matching, "game/movie_sub_HVQM.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # vídeo HVQM: estado y esperas (asm + C del port)
        Object(Matching, "game/dtk.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # audio en streaming del disco (DTK) (asm + C del port)
        Object(Matching, "game/sound_q.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # cola de sonido (asm + C del port)
        Object(Matching, "game/sound_play.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # lanzar sonidos según la máscara de canales (asm + C del port)
        Object(Matching, "game/sound_song.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # música: pista por id y arranque del streaming (asm + C del port)
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre sound_song.c y stg_obj.c (dtk enlazaba su asm extraído); SG4JDA: SCON4 anula sound_play_c con un blr → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/code_800cf300.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: sistema de sonido (SOUND_Init, set_sound_mode, get/set_disable_water y vecinas) (asm + C del port)
        Object(Matching, "game/stg_obj.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # cámaras de la escena, luces y colocación (asm + C del port)
        Object(Matching, "game/tcg_type.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # tipos especiales de celda TCG (asm + C del port)
        # RKO (01/10/26 08:03) — T5.46: hueco sin TU 0x800D9434-0x800E592C entre tcg_type.c y eft_main.c
        Object(Matching, "game/code_800d9434.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_800D9648, listas de desbloqueos, modificadores de personaje (asm + C del port)
        # RKO (09/10/26 21:29) — T5.57: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/eft_main.c", extra_cflags=["-inline noauto"]),  # texturas de efectos (fn_800E592C: asm + C del port)
        # RKO (10/10/26 18:12) — T5.60: TU del mapa sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/eft_scmd.c", extra_cflags=["-inline noauto"]),  # comandos de la VM de efectos (asm + C del port)
        # RKO (09/10/26 22:08) — T5.58: el resto (0x800F7A88-0x80103550) del hueco entre eft_scmd.c y code_80103550.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_800f7a88.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: secuencias de efectos (EFT_SEQ_Exec, EFT_SeqTskSetMem, EFT_SeqTskSet) y efectos por tipo (asm + C del port)
        # RKO (08/10/26 13:51) — T5.54: último tramo (0x80103550-0x801078D8) del hueco entre eft_scmd.c y eft_proj.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80103550.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos y proyectiles (fn_801043EC y sus procs, fn_801074C0, read_projectile y vecinas) (asm + C del port)
        Object(Matching, "game/eft_proj.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # proyectiles de efectos (asm + C del port); RKO (02/10/26 14:09) — T5.47: ampliada hasta 0x8010A6AC (creación, accesores 0x46-0x50 de la VM)
        # RKO (04/10/26 08:54) — T5.53: primer tramo (0x8010A6AC-0x80114B74) del hueco entre eft_proj.c y PPCArch.c (dtk enlazaba su asm extraído; sin parches de SCON4 en el tramo)
        Object(Matching, "game/code_8010a6ac.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: proyectiles y gráficos de golpes (update_projectiles y vecinas) (asm + C del port)
        # RKO (09/10/26 22:08) — T5.58: dos tramos del hueco entre code_8010a6ac.c y PPCArch.c (dtk enlazaba su asm extraído; sin parches de SCON4 en ellos)
        Object(Matching, "game/code_80114b74.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: manejadores de eventos de escena del 0x2A/00 (fn_80115BF0, fn_80115CD8 y vecinas) (asm + C del port)
        # RKO (12/10/26 14:29) — T5.61: el resto (0x80115DBC-0x80148418) del hueco entre code_80114b74.c y code_80148418.c, en seis tramos (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80115dbc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos por personaje (0x12, 2, 0xC, 9, 5, 0x1C, 0x17: fn_8011DE08/fn_8011DE2C) y eventos de escena (asm + C del port)
        Object(Matching, "game/code_8011de50.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos por personaje (3, 0xE, 0xF, 0x10, 4, 0x15, 8, 0xB, 0x14) y eventos de escena (fn_801236E0, fn_801238B8) (asm + C del port)
        Object(Matching, "game/code_80124ec4.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos por personaje (0x13 con el pool lbl_80277404, 1/0x25, 7, 0x1E) (asm + C del port)
        Object(Matching, "game/code_80129894.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos por personaje (0xA, 0x1B, 0x1A, 0x19, 0x1D, 6) y eventos de escena (fn_8013373C) (asm + C del port)
        Object(Matching, "game/code_80133afc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: manejadores por tipo de proyectil de lbl_80213490 (fn_8013ED4C, fn_8013F5C0, fn_801430E8 y vecinos) (asm + C del port)
        Object(Matching, "game/code_80145bb4.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: ayudantes de efectos compartidos (fn_80147F94 y vecinas) (asm + C del port)
        # RKO (09/10/26 22:42) — T5.58: los dos ayudantes 0x80148418-0x8014849C del mismo hueco (los usan las tareas de los efectos de code_8014cb78.c y vecinas)
        Object(Matching, "game/code_80148418.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_80148418 y fn_80148434, ayudantes de las tareas de efectos (asm + C del port)
        # RKO (14/10/26 19:02) — T5.64: el hueco entre code_80148418.c y code_8014cb78.c (0x8014849C-0x8014CB78) en una TU (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_8014849c.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: creadores de efectos de personaje (fn_80149B60, fn_8014AAB0) (asm + C del port)
        Object(Matching, "game/code_8014cb78.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: efectos de personaje fn_8014E818 y fn_8014FCA0 con sus tareas y liberadores (asm + C del port)
        # RKO (14/10/26 19:02) — T5.64: el hueco entre code_8014cb78.c y PPCArch.c (0x8014FDF0-0x80164DE8) en tres tramos; el 2.º lleva parches de SCON4 (css_update_values, show_health_bars) → MatchingFor(G4NJDA)
        Object(Matching, "game/code_8014fdf0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: creadores de efectos y proyectiles (fn_80150DEC, fn_80151A70, fn_80154B18) (asm + C del port)
        Object(MatchingFor("G4NJDA"), "game/code_80156bfc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: proyectiles (fn_80156BFC, fn_80157B84), selección de personaje y barras de vida (asm + C del port)
        Object(Matching, "game/code_8015f048.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: creadores y actualizadores de proyectiles (fn_80160740, fn_801612EC, fn_8016166C) (asm + C del port)
        Object(MatchingFor("G4NJDA"), "game/save_data.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # partida guardada y desbloqueos (asm + C del port); SCON4 parchea los get_*_unlocked y GAME_InitSave
        Object(Matching, "game/battle_init.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # preparación de la partida fn_80031120 (asm + C del port)
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre battle_init.c y seq_game.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80033cd0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: menu_values_init, seq_init_m_entry y vecinas (asm + C del port)
        Object(Matching, "game/seq_game.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # seq_init_game00 (asm + C del port)
        # RKO (03/10/26 14:38) — T5.51: trozo sin nombre en el hueco entre seq_game.c y battle.c (dtk enlazaba su asm extraído); SG4JDA cambia constantes en fn_8003779C
        Object(MatchingFor("G4NJDA"), "game/code_800376b0.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: lógica de combate por frame (asm + C del port)
        Object(MatchingFor("G4NJDA"), "game/battle.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # combate: daño, salud, chakra (asm + C del port); SCON4 engancha damage_multiplier
        Object(Matching, "game/chr_util.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # utilidades de personajes en combate (asm + C del port)
        Object(MatchingFor("G4NJDA"), "game/chr_upd.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # actualización de combate por frame (asm + C del port); SCON4 parchea chr_update+0x220
        Object(Matching, "game/vecutil.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # utilidades de vectores
        # RKO (01/10/26 08:05) — T5.46: hueco sin TU 0x8007A850-0x8007F5B0 entre vecutil.c y txtscr.c
        Object(Matching, "game/code_8007a850.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: fn_8007BAA4, fn_8007C440, fn_8007C558 y vecinas (asm + C del port)
        Object(Matching, "game/chr_act.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # acciones y golpes del combate (asm + C del port)
        # RKO (04/10/26 08:54) — T5.53: trozo sin nombre en el hueco entre chr_act.c y chr_form.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_800180e8.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: get_chr_action, get_special_chr_action, throw_check y vecinas (asm + C del port)
        Object(Matching, "game/chr_form.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # formas del personaje (transform_chr_model)
        # RKO (01/10/26 08:01) — T5.46: hueco sin TU 0x8009A044-0x800A1248 entre fade.c y chr_face.c
        Object(Matching, "game/code_8009a044.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: textos de pantalla, opciones y vecinas (asm + C del port)
        Object(Matching, "game/chr_face.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # caras de los personajes (poses de ojos por TObj)
        Object(MatchingFor("G4NJDA"), "game/seq12.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupos 0x2B-0x21; SCON4 engancha el 0x24: asm + C del port)
        Object(Matching, "game/seq10.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupos 0x28/0x27: asm + C del port)
        # RKO (02/10/26 20:56) — T5.50: trozo de seq.c sin fuente hasta ahora (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_800bba48.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c: modo entrenamiento y grupos 0x5C/0x5B/0x26/0x44/0x43 (asm + C del port)
        Object(Matching, "game/seq5.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupo 0x40: asm + C parcial en el port)
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(Matching, "game/code_800c5edc.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: el grupo 0x3F de la VM SEQ (asm + C del port)
        Object(Matching, "game/seq2.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupo 0x3D)
        Object(Matching, "game/seq6.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # trozo de seq.c (grupos 0x50, 0x4D-0x46: asm + C parcial)
        Object(Matching, "game/seq_main.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # núcleo de la VM SEQ
        # SG4JDA: C2 «Battle Mode is the Default Menu Option» en fn_800D686C+0x10 → enlaza el asm
        Object(MatchingFor("G4NJDA"), "game/seq_scene.c", extra_cflags=[*CXX, "-inline noauto"]),
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(Matching, "game/code_800d6a94.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: 3 funciones (asm + C del port)
        Object(Matching, "game/tsk.c", extra_cflags=[*CXX, "-inline noauto"]),  # 5 en asm
        # RKO (08/10/26 13:51) — T5.54: trozo sin nombre en el hueco entre tsk.c y chr_act.c (dtk enlazaba su asm extraído; sin parches de SCON4)
        Object(Matching, "game/code_80015200.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: SomethingDisplay, depuración y sonidos de personaje (sound_chr_hit_noise y vecinas) (asm + C del port)
        Object(MatchingFor("G4NJDA"), "game/slib_pause.c", extra_cflags=[*CXX, "-inline noauto"]),
        Object(Matching, "game/slib_ram.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),
        Object(Matching, "game/slib_ftask.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),
        Object(Matching, "game/slib_pack.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # LZS_Encode en asm (NONMATCHING en C)
        Object(Matching, "game/m_frame.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # fn_80011208 en asm
        Object(Matching, "game/m_sys.c", extra_cflags=[*CXX, "-inline noauto"]),  # fn_80011EEC y fn_80012140 en asm
        Object(Matching, "game/math.c", extra_cflags=["-inline noauto"]),  # matemáticas (asm + C del port)
        Object(Matching, "game/slib_memory.c", extra_cflags=[*CXX, "-inline noauto", "-use_lmw_stmw on"]),  # fn_80012C28 y fn_80012E20 en asm
        # RKO (16/10/26 14:34) — T5.67: hueco registrado al abrir la frontera con mando (dtk enlazaba su asm extraído)
        Object(Matching, "game/code_80013324.c", extra_cflags=["-inline noauto", "-use_lmw_stmw on"]),  # trozo sin nombre: pantalla de depuración (asm + C del port)
    ],
})

# RKO (26/09/26 08:50) — T2.6: unidad de relleno para la prueba de desplazamiento (solo --non-matching --shift-test)
SHIFT_TEST_UNIT = "tests/shift/pad.c"
if args.shift_test:
    config.libs.append({
        "lib": "shift_test",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [Object(Equivalent, SHIFT_TEST_UNIT)],
    })

# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # RKO (26/09/26 08:50) — T2.6: meter el relleno justo antes de game/m_game.c (0x8000B420)
    if not (config.non_matching and args.shift_test) or module_id != 0:
        return objects
    if args.shift_at == "text_end":
        # tras el último objeto con código: el código no se mueve; datos, bss y arena sí (+0x100)
        code = [k for k, o in enumerate(objects) if not o.startswith("auto_") or "_text" in o or "_init" in o]
        i = max(code) + 1
    else:
        i = objects.index("game/m_game.c")
    return objects[:i] + [SHIFT_TEST_UNIT] + objects[i:]


config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
