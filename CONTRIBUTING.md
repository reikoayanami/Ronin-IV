<!-- RKO (12/12/26 08:35) -->
# Contributing to Rōnin IV

Thanks for helping! English or Spanish are both fine in issues and PRs.

## Golden rule: no game data

Never attach or commit the ISO, `main.dol`, RAM dumps, extracted models/textures/sounds, FIFO logs (`.dff`)
or screenshots of copyrighted assets beyond what is needed to show a bug. Logs from `registros/` are fine.

## Reporting

Use the issue templates:

- **Bug**: crash, wrong behaviour, missing feature.
- **Desync**: two machines (or the port vs Dolphin) diverge with the same inputs. Include both logs and the
  build fingerprint (`huella`) shown when connecting.
- **Performance**: frame-time drops. Include your hardware, driver and the build preset.

Always say which disc you used (`SG4JDA` = SCON4 2.1.0, `G4NJDA` = original) and check it with `python3 tools/check_orig.py`.

## Pull requests

1. The code is C (gnu11) and must build with GCC on Linux **and** MinGW-w64 on Windows.
2. Game code in `src/` keeps console semantics: big-endian data through the `include/guest` macros,
   `s32/u32` instead of `long`, and no host pointers stored in console RAM.
3. Run `tools/check.sh` and `ctest` before opening the PR. If you touch anything that affects the simulation,
   the lockstep scenarios (`tools/verify/lockstep.sh`) must still give **identical** results.
4. Third-party code needs a compatible license, recorded in `docs/PROVENANCE.md` (`python3 tools/check_provenance.py`).
5. Small, focused PRs with a clear description. Comments in the code base are in Spanish. New ones may be in either language.

## Network fingerprint

LAN/rollback peers must run the same code: the build embeds a hash of `port/`, `patches/` and `tools/gen_guest.py`
(`port/cmake/huella_codigo.cmake`). Builds from a modified tree show as `sucio` (dirty) and will not match official ones.

## How this repository is maintained

Development happens in a private working repository. This public tree is exported from it, one commit per export.
Accepted PRs are merged upstream and come back in the next export. Your authorship is kept in the commit
(`Co-authored-by`) and in the release notes.
