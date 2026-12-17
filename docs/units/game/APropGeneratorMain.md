# Unit notes: `game/APropGeneratorMain.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9321-L9326 -->
- `game/APropGeneratorMain.cpp` (was `game/Unk7F12C2EC.cpp`) has its real source but stays NonMatching: 19/32 functions verify byte for byte; the constructor, destructor, slot 11/22/34/58 updates, slot 35/32/33 helpers, the charge-state updater, the effect builder and the save/restore helper still differ. The unit is linked NonMatching (`.rodata` `0x80075A60-0x80076010`, `.bss` `0x8012A300-0x8012A330`).
  - It is the D-Day trooper generator: four target/barrier name pairs from the property list, ten counted models, two bone-following particle effects and a three-state charge cycle. Slot 11 charges while a player is within `TUnk8019599C`'s XZ radius, slot 43 clears the ice cube and spawns the explosion, slot 58 starts/stops the wave, slot 35 relooks-up the targets and barriers by name.
  - The first `0x74` bytes of this unit's `.rodata` are the `bad_alloc` string, TRenderName's `[ERROR]` message and TTextureFactory's two HAL names, as in `APropFleabossGenerator.cpp`; including `toshi/TTextureFactory.h` produces them. `AWeaponGhostFist.h` cannot be included in this unit: through `AProjectileGhostFist.h` it emits TUnk800A6170's stripped `ribbon_particles` strings here, so `Unk7F312390` is declared locally with its original name.
  - ProDG writes `stwx r4,r3,r5` (base in RA) only when the array pointer is first advanced (`pp += i; *pp = x`); `pp[i] = x` writes `stwx r4,r5,r3`. Similarly a local pointer to a model must be read before constructing a `TVector4` for the model's `Unk7F05D2F0`, or GCC loads the constants in the other order.
  - The original calls ANTCharEntity slots 91 and 92 with an r4 argument which those functions ignore. Giving them a `TINT` parameter in `ANTCharEntity.h` made this unit's slot 11/58/32 helper code match, but broke already-matching units that call the same slots with no argument; the shared declarations were therefore left unchanged and those four functions stay unmatched.
  - A `TRef<AModelInstance>[10]` member's default constructor and destructor are emitted as loops by GCC, whereas the original has ten explicit pointer stores/releases. The destructor here writes all ten explicitly, but its instruction count is still 401 against 597.

## APropGeneratorMain targets are APropInteractable (Unk7F12D944, Unk7F12F3F4 matched)

<!-- archive: L15866-L15869 -->
- The four entities at 0x170 were typed `ANTCharEntity *`, but the code calls their
  vtable slots 91 and 92 with an argument (0, 1 or the caller's int): those are
  APropInteractable's `Unk91(TUnk7F16810C)` / `Unk92(TUnk7F16810C)`. With the type
  changed, Unk7F12D944 (`Unk92` on each target) and Unk7F12F3F4 match.

<!-- archive: L15870-L15872 -->
- The four arrays at 0x170-0x1AF (targets, their names, barriers, their
  names) are `T2Array<T, 4>` members: `Unk7F084714` verifies only when the
  slots are read through `T2Array::operator[]` (the inline's `this` is a
  temporary without the pointer flag, so the index takes `r9`, not `r0`;
  see `docs/prodg/regs_loads_stores.md`), and the setters and name getters
  (`Unk7F12E568`/`E5C0`/`E618`/`E628`) then match written plainly
  (`m_apTargets170[i] = ...`) instead of through pointer locals.

## APropGeneratorMain: target setup and save/restore match (25/32)

<!-- archive: L16197-L16197 -->
- `Unk7F12DA50` verifies: both names are assigned from the getters' temporaries, the loop `break`s at the first empty target name, each lookup takes a temporary `TPString8::Create(...)`, and a found target gets `APropInteractable` slot 92 `Unk92(1)` (vtable 0x2E0). The old code called slot 35 on the target and skipped empty names instead of stopping.

<!-- archive: L16198-L16198 -->
- `Unk7F12D9A8` verifies when written field by field: saving copies flag, index, then 0x23C/0x240/0x244 and sets 0/0.1/0/0; restoring clears the flag first, then the index, then copies the three floats back.


## game/APlayerEntity.cpp: slot 11 (the update)

<!-- archive: L20068-L20087 -->
- `game/APropGeneratorMain.cpp`: constructor and destructor now 100% in the
  report (were 30.7% and 55.9%), `Unk7F12E6C4` 96.3% (was 47.1%).
  - The ten model references at 0x1B0 are separate `TRef<AModelInstance>`
    members (`m_pModel1B0`..`m_pModel1D4`), not an array: the destructor
    releases each by hand (`if (ref) { p = ref.Get(); ref = TNULL;
    Unk7F05F410(p); }`) and then the member destructors run one by one in
    reverse, with no array loop.
  - The constructor sets the state, timers, index and the floats after the
    value objects in the initialiser list (`m_fUnk23C` and `m_fUnk244` are
    both 3.0f; the old source had `m_fUnk23C = 0.0f`); the body only clears
    the four arrays, the two effects and calls slot 18.
  - `Unk7F12E6C4` (aim the beam) builds its frame with
    `Unk7F2933F8(VEC_POSY, vDir)` (the old source had the arguments
    swapped), swaps the up and forward rows (up negated), places the models
    at the bones locator_02 (own model), locator_01 (target) and dummy01
    (beam ends), and starts the two effects at the dummy01 bones. Left: the
    original addresses the scratch row vector at 0x18 from r1 each time
    while ours keeps its address in a register (one more saved register);
    block-scoped copies free the slot too early.

## game/APropGeneratorMain (.rodata counted)

<!-- archive: L21178-L21182 -->
- `Unk7F12F144` draws its flicker value with `GetFloatRange(0.0f, 1.0f)`:
  the inline still pools 0.0f and 1.0f right after 0.05f, as the original
  does, and the code is the same as with `GetFloat()`. `GetFloatMinMax(0.0f,
  1.0f)` also fixes the pool but changes the code.

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

