# ProDG (GCC 2.95) C++ codegen and linker notes

Durable compiler, ABI, and linker rules for SN Systems ProDG (`ngccc` / `ngcld`,
GCC 2.95) collected while decompiling Nicktoons Unite! (`GNOE78`).

These notes are split by topic under [`docs/prodg/`](prodg/INDEX.md) to keep
lookups fast and low-token. The **complete, unedited original** (235 KB, 2,779
lines) is preserved verbatim in
[`docs/archive/prodg_notes.md`](archive/prodg_notes.md).

## Fast lookup workflow

1. Search the 1-line-per-rule index first:
   `grep -i "<keyword>" docs/prodg/INDEX.md`
2. Read only the matching 10–30 line slice in the target `docs/prodg/<topic>.md` file.
3. Add new general ProDG rules to the matching topic file under `docs/prodg/`
   (or `docs/prodg/recent_findings.md` for uncategorized worker notes). Do **not**
   edit `docs/archive/prodg_notes.md`.

## Topic files

| File | Rules | Size | Covers |
|---|---:|---:|---|
| [`prodg/INDEX.md`](prodg/INDEX.md) | 601 | 61 KB | 1-line index of every rule with exact `file:line` pointers |
| [`prodg/class_vtables_templates.md`](prodg/class_vtables_templates.md) | 28 | 13 KB | Class layout, vtables, vptr placement, mangling, `#pragma interface`, templates (`-frepo`) |
| [`prodg/ctors_dtors_abi.md`](prodg/ctors_dtors_abi.md) | 90 | 35 KB | Constructors, destructors, in-charge flags, by-value ABI, `TRef`, static init, `new`/`delete` |
| [`prodg/rodata_linker.md`](prodg/rodata_linker.md) | 83 | 37 KB | `.rodata`, `.sdata`, constant pools, strings, `TSTRIPPED`, include order, `ngcld` linker |
| [`prodg/stack_frames_temps.md`](prodg/stack_frames_temps.md) | 46 | 20 KB | Stack frames, `FRAMEGAP` / frame gaps, temporaries, struct copies, local slot layout |
| [`prodg/loops_branches_sched.md`](prodg/loops_branches_sched.md) | 82 | 34 KB | Loops (rotation, hoisting, loop-invariant motion), switches/case ranges, branches, scheduling |
| [`prodg/floats_math.md`](prodg/floats_math.md) | 47 | 17 KB | Float codegen, float constants, int↔float conversions, `-ffast-math`, shifts/bitfields |
| [`prodg/inlines_calls_args.md`](prodg/inlines_calls_args.md) | 105 | 43 KB | Inline helpers/getters/setters, call arguments, parameter order, references, return values |
| [`prodg/regs_loads_stores.md`](prodg/regs_loads_stores.md) | 106 | 44 KB | Register allocation, saved regs, CSE barriers, load/store order, indexing, aliasing |
| [`prodg/newlib_gui_misc.md`](prodg/newlib_gui_misc.md) | 14 | 7 KB | Naming discipline, `newlib` C library, GUI classes, toolchain misc |

## Commonly referenced sections

- **Frame gaps (`FRAMEGAP`)** & **Unexplained zeroed stack words** → [`prodg/stack_frames_temps.md`](prodg/stack_frames_temps.md#L284-L308)
- **Loop-invariant motion** (`tools/loopdump.sh`) → [`prodg/loops_branches_sched.md`](prodg/loops_branches_sched.md#L136-L153)
- **Interblock scheduling** (`tools/scheddump.sh`) → [`prodg/loops_branches_sched.md`](prodg/loops_branches_sched.md#L154-L169)
- **Fixing `.rodata` when a fully matched unit won't link** → [`prodg/rodata_linker.md`](prodg/rodata_linker.md#L480-L565)
- **A second copy of a template vtable** → [`prodg/class_vtables_templates.md`](prodg/class_vtables_templates.md#L115-L127)
- **Inlines, `.rodata`, and `TSTRIPPED`** → [`prodg/rodata_linker.md`](prodg/rodata_linker.md#L5-L90)
- **An unused return value changes the order of constant arguments** → [`prodg/inlines_calls_args.md`](prodg/inlines_calls_args.md#L23-L30)

See also [`compiler.md`](compiler.md), [`toshi_engine.md`](toshi_engine.md), and [`unit_notes.md`](unit_notes.md).
