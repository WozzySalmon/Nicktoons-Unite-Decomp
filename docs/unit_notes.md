# Per-unit decompilation notes

Active `NonMatching` unit notes are split into one small file per unit under
[`docs/units/`](units/README.md), mirroring `src/`:

- `src/game/AModelInstance.cpp` → `docs/units/game/AModelInstance.md`
- `src/toshi/TMatrix44.cpp` → `docs/units/toshi/TMatrix44.md`

Run `python3 tools/unit_dossier.py <UNIT>` to view a unit's metadata and notes
in one shot.

## Unedited full archive

The **complete, unedited original** `unit_notes.md` (2.07 MB, 21,778 lines,
including all 636 already-`Matching` units) is preserved verbatim at
[`docs/archive/unit_notes.md`](archive/unit_notes.md) for historical reference.
Do **not** load the archive file whole into context, and do **not** edit it.

## Updating notes

- Prefer `config/GNOE78/attempts.tsv` (`tools/attempts.py add ...`), inline
  source comments (e.g. `// FRAMEGAP:`), and commit messages for attempt
  history.
- Only edit `docs/units/<UNIT>.md` when recording durable open blockers,
  layout discoveries, or non-obvious split notes for a `NonMatching` unit.
- Once a unit links `Matching`, its `docs/units/<UNIT>.md` file can be removed
  (full history remains in `docs/archive/unit_notes.md` and `git log`).
