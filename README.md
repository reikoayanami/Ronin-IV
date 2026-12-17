<!-- RKO (12/12/26 08:35) — README público de SCON4-PC (lo pone scripts/scon4-publico/exportar.py; no editar en el repo público) -->
<!-- RKO (17/12/26 18:49) — el proyecto pasa a llamarse Rōnin IV (repo Ronin-IV); logo de Codex en assets/marca -->
<!-- RKO (17/12/26 18:30) — sin el logo ni los enlaces del equipo de SCON4 y con el aviso «no oficial» (lo pidió su equipo); logo propio (tools/marca.py) -->
<p align="center">
  <img src="assets/marca/logo.png" alt="Rōnin IV" width="640">
</p>

# Rōnin IV

> [!WARNING]
> **Unofficial fan project.** Rōnin IV is not affiliated with, endorsed by or supported by the Super Clash of Ninja 4 team.
> Please don't ask them for help with this port: report problems here instead.

A **native PC port** of *Naruto: Gekitō Ninja Taisen! 4* (GameCube) running the community mod
**Super Clash of Ninja 4 (SCON4) 2.1.0**. It is built from a decompilation, not an emulator.

> [!IMPORTANT]
> This repository **contains no game data**. You need your own copy of the Japanese retail disc
> (`G4NJDA`, Redump) and the official SCON4 2.1.0 patch.
> See [`docs/orig.md`](docs/orig.md). Issues or PRs that contain ISOs, DOLs, dumps or extracted assets will be removed.

## Status

| Platform | State |
|---|---|
| **Linux x86-64** | Playable: graphics (Vulkan via aurora/Dawn), sound, controllers, memory card, 4:3/16:9 |
| **Steam Deck** | Playable with the portable Linux build (`tools/deck/`) |
| **Windows 10/11 x64** | Playable (MinGW-w64 / MSYS2 UCRT64): same lockstep hashes as Linux, portable package with a `ronin-iv.exe` launcher |
| **LAN play (delay-based)** | Working between Linux, Windows and the Steam Deck, with LAN game discovery |
| **Rollback netcode** | Next phase (F11). Builds without rollback are public from v0.1.0 (see [Releases](../../releases)) |
| **PS Vita** | A build exists, but it still needs a lot of optimization to reach 60 fps. Parked for now |

The port is checked frame by frame against the original game ("lockstep" scenarios: the same inputs must give the same
RAM state). Any desync between platforms is a bug. Please report it with the template.

## Building

The port only needs `config/<version>/symbols.txt` to compile. The game files are read at run time from your ISO.

### Linux

Requirements: GCC 13 or newer (the port relies on `scalar_storage_order`, which only GCC has), CMake ≥ 3.25, Ninja,
Python 3, SDL3, abseil-cpp, fmt, FreeType, libpng, zstd, xxHash and a Vulkan driver.

```sh
cd port
cmake --preset linux-gcc-ventana            # with window, sound and controllers
cmake --build ../build/port-linux-gcc-ventana -j$(nproc)
```

Other presets: `linux-gcc` (headless core, used by the tests), `linux-gcc-ubsan` (debug). Run the tests with
`ctest` in the build folder. About 45 of them read the ISO or its `main.dol` from `orig/` and fail without it.
The CI runs the rest (see `CTEST_SIN_ISO` in `.github/workflows/build.yml`).

### Windows

Install [MSYS2](https://www.msys2.org/) and, in the **UCRT64** shell:

```sh
pacman -S --needed git mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,python,sdl3,libpng,abseil-cpp,fmt,freetype,zstd,xxhash}
cd port
cmake --preset win-mingw-ventana
cmake --build ../build/port-win-mingw-ventana -j
```

To make the portable package (`ronin-iv.exe` launcher, `ronin-iv-core.exe` and the DLLs it needs, no game data), run
`tools/windows/construir.sh` from the same shell after configuring. It leaves the folder and a zip in `build/dist-windows`.

MSVC and Clang are not supported. Endianness relies on GCC's `scalar_storage_order`.

### Decompilation (matching DOLs, optional)

Contributors working on the decomp itself can rebuild both `main.dol` files byte for byte:

```sh
python3 configure.py && ninja      # build/G4NJDA/main.dol: OK · build/SG4JDA/main.dol: OK
```

decomp-toolkit, objdiff, wibo and the MWCC compiler are downloaded on the first run.

## Playing

```sh
build/port-linux-gcc-ventana/scon4-core boot orig/SG4JDA/SG4JDA.iso --ventana --mando
```

- **F10**, **Start** or a tap on **Back** opens the port menu: sound, interface, controllers, 4:3/16:9 and *Quit*.
- Controls and options go to `~/.config/scon4/` and the memory card to `~/.local/share/scon4/tarjeta/`.
  On Windows they go under `%APPDATA%`.
- `--visor` opens a training viewer with hitboxes, input history and frame data.

## Documentation

The in-depth docs are in **Spanish** (machine translation works well on them):

- [`docs/manual.html`](docs/manual.html) is the maintainer's manual: architecture, build, validation, mods and rollback.
  Sub-pages cover the SEQ scripting VM, effects and per-character frame data.
- [`docs/adr/`](docs/adr) holds the architecture decisions. [`009`](docs/adr/009-f10-windows.md) is the Windows one.
- `docs/f7` … `docs/f10` have the design notes for graphics, controllers, sound, the memory card, the Vita and Windows.

## Contributing

Bug reports, desync reports, performance data and PRs are welcome. Read [`CONTRIBUTING.md`](CONTRIBUTING.md) first.

## Credits

- **SCON4** is the work of the Super Clash of Ninja 4 team. This port only runs their mod; it is not theirs and they have no part in it.
- Engine knowledge and symbol map: [NicholasMoser/Naruto-GNT-Modding](https://github.com/NicholasMoser/Naruto-GNT-Modding) (GPL-3.0), a general GNT modding project; its GPL-3.0 code and data are credited, as the license requires.
- Earlier work: [doldecomp/gnt4](https://github.com/doldecomp/gnt4), used as reference only.
- Tooling: [dtk-template](https://github.com/encounter/dtk-template) (CC0),
  [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff),
  [aurora](https://github.com/encounter/aurora), [Dawn](https://github.com/encounter/dawn), [SDL3](https://libsdl.org).
- Third-party code and its licenses: [`docs/PROVENANCE.md`](docs/PROVENANCE.md), [`docs/licenses/`](docs/licenses).

## License

The project code is **GPL-3.0-or-later** ([`LICENSE`](LICENSE)).

*Naruto* © Masashi Kishimoto / Shueisha. *Naruto: Gekitō Ninja Taisen! 4* © Tomy / Eighting.
*Super Clash of Ninja 4* belongs to its team.
This is a non-commercial fan project. It is not affiliated with or endorsed by any of them, and it does not distribute any of their assets.
