<!-- RKO (12/12/26 08:35) — versión pública de docs/orig.md -->
# Game files (`orig/`)

`orig/` is ignored by git (only the `.gitkeep` files are tracked). Each version has its own folder with **one** ISO:

| Folder | File | What it is | ISO sha1 | `main.dol` sha1 |
|---|---|---|---|---|
| `orig/G4NJDA/` | `G4NJDA.iso` | Naruto: Gekitō Ninja Taisen! 4 (Japan), Redump dump | `14ddb65699d885e3e7ebd0f728c3d44f0ec0332d` | `0eb4cc3bd4c7363f8cb7baff79de7a964cbdeadb` |
| `orig/SG4JDA/` | `SG4JDA.iso` | SCON4 2.1.0 | `e4b92897a37ef96002e44854d55f0ac081ee65d7` | `40bb952936c31191162d5a9d1c761d68f2f9ba05` |

Check them with `python3 tools/check_orig.py` (DOL only) or `python3 tools/check_orig.py --full` (whole ISO).
To only **play**, the SCON4 ISO is enough. Put it anywhere and pass its path to `scon4-core`.

## Getting the ISOs

- **G4NJDA**: dump your own Japanese retail disc. It must match Redump [16283](http://redump.org/disc/16283/)
  (CRC32 `60aefa3e`). The *Taikai Sen'you Disc* (Redump 81868) does **not** work.
- **SG4JDA (SCON4 2.1.0)**: apply the official 2.1.0 patch (`vanilla.xdelta` in its `patches.zip`) to that ISO. The xdelta was made against a dump with zeroed padding
  (CRC `55ee8b1a`). `tools/scon4_patch.sh` does that conversion first and then runs `xdelta3`:

  ```sh
  tools/scon4_patch.sh orig/G4NJDA/G4NJDA.iso /path/to/vanilla.xdelta orig/SG4JDA/SG4JDA.iso
  ```

  You can also use the official *Six Patches of Pain* patcher.
