# RKO (26/09/26 15:10) — Mod de traza OSAlloc para ModernGekko (fuera del build del decomp).
# cmake -S tools/recomp/mods/alloc_trace -B build/mods/alloc_trace -G Ninja \
#       -DMODERNGEKKO_SOURCE_DIR=$HOME/Projects/scon4-recomp/lib/ModernGekko
# Salida: build/mods/alloc_trace/alloc_trace.mgm.so  → copiar a ~/.local/share/moderngekko/Mods/
cmake_minimum_required(VERSION 3.20)
project(alloc_trace LANGUAGES C)

set(MODERNGEKKO_SOURCE_DIR "" CACHE PATH "Checkout de ModernGekko (lib/ModernGekko del andamio)")
if(NOT IS_DIRECTORY "${MODERNGEKKO_SOURCE_DIR}/include/moderngekko")
    message(FATAL_ERROR "Define MODERNGEKKO_SOURCE_DIR")
endif()

add_library(mod SHARED mod.c)
target_include_directories(mod PRIVATE "${MODERNGEKKO_SOURCE_DIR}/include")
target_compile_options(mod PRIVATE -O2 -Wall -Wextra)
set_target_properties(mod PROPERTIES PREFIX "" OUTPUT_NAME "alloc_trace.mgm" SUFFIX ".so"
    C_VISIBILITY_PRESET hidden)
