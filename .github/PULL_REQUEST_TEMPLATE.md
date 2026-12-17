<!-- RKO (12/12/26 08:35) -->
## What and why

<!-- One or two sentences. Link the issue if there is one (Fixes #123). -->

## Checks

- [ ] Builds on Linux (GCC) — preset: 
- [ ] Builds on Windows (MinGW-w64), or I could not test it (say so)
- [ ] `tools/check.sh` passes
- [ ] `ctest` passes
- [ ] If it touches the simulation: lockstep scenarios still **identical** (`tools/verify/lockstep.sh`)
- [ ] No game data (ISO, DOL, dumps, extracted assets) in the diff
- [ ] New third-party code is listed in `docs/PROVENANCE.md`
