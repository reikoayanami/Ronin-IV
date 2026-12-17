# RKO (25/09/26 22:10) — Mod de prueba para ModernGekko (fuera del build del decomp).
# cmake -S tools/recomp/mods/hsd_rand_spike -B build/mods/hsd_rand_spike -G Ninja \
#       -DMODERNGEKKO_SOURCE_DIR=$HOME/Projects/scon4-recomp/lib/ModernGekko
# Salida: build/mods/hsd_rand_spike/hsd_rand_spike.mgm.so  → copiar a ~/.local/share/moderngekko/Mods/
cmake_minimum_required(VERSION 3.20)
project(hsd_rand_spike LANGUAGES C)

set(MODERNGEKKO_SOURCE_DIR "" CACHE PATH "Checkout de ModernGekko (lib/ModernGekko del andamio)")
if(NOT IS_DIRECTORY "${MODERNGEKKO_SOURCE_DIR}/include/moderngekko")
    message(FATAL_ERROR "Define MODERNGEKKO_SOURCE_DIR")
endif()

add_library(mod SHARED mod.c)
target_include_directories(mod PRIVATE "${MODERNGEKKO_SOURCE_DIR}/include")
target_compile_options(mod PRIVATE -O2 -Wall -Wextra)
set_target_properties(mod PROPERTIES PREFIX "" OUTPUT_NAME "hsd_rand_spike.mgm" SUFFIX ".so"
    C_VISIBILITY_PRESET hidden)
