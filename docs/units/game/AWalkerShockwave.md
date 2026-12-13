# Unit notes: `game/AWalkerShockwave.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7114-L7114 -->
- `game/AWalkerShockwave.cpp` (was `game/Unk7F1EB0BC.cpp`) has its real source but stays NonMatching: the class registration, the three slot overrides (12, 14, 18) and the static initialiser match. The five large functions still differ because ProDG puts the live pointers/zero constants in other callee-saved registers and schedules the inlined `TRef` sequences differently. The unit is linked from the original bytes.

<!-- archive: L7115-L7115 -->
- The class is a 0x170-byte ANTWorldEntityAnimated with a second (TObject) vtable at 0x18 (`GetClass`, `Delete__7TObject`, destructor). Its model (`TRef<AModelInstance>` at 0x15C) is "fx_walkershockwaveadd", found through the model manager at lbl_801958A0; slot 11 advances a timer at 0x158, scales the model and searches the four players for an AShield whose slot 85 type equals 0x160, calling its slot 33 with a point one unit in front of the shield. The pooled entity name is lbl_80197038. The `.rodata` block (0x8009C840-0x8009CBF8) is byte-identical: TRenderName.h's message and TTextureFactory.h's two HAL strings come before the string, then one literal per float in function order; `lbl_80198388` is an sdata2 extern, not a literal.

<!-- archive: L7116-L7116 -->
- Main's declarations are used throughout: `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`, `TMatrix44::IDENTITY`, main's `TBOOL PlayAnimation` (its result is unused here), `AAnimatableObject::GetModelRef()` for counted models, and main's `AShield` slots 85/86 (`TBOOL` for both). Only two members main lacks were added to its headers: `AAnimatableObject::Unk7F0210AC` and `TUnk7F022F6C::Unk7F0246C8` (ATimmyWeapon.h); `APlayerEntity::Unk7F0A5660` is another local addition. The newest main turned `TUnk80195B1C::m_fUnk10` into a pointer to a second parameter object, which matches the asm (`lwz r9,0x10(r11); lfs f0,0(r9)`); the source now uses `g_pUnk80195B1C->m_pUnk10->m_fUnk00`, and `m_fUnk00` was split out of main's `m_aUnk0` at offset 0 without changing any other field offsets. A `TSTRIPPED UnkStripped()` documents the four zero bytes after "bad_alloc"; its "" is merged with TRenderName.h's. The m2c draft's `fn_7F05CBEC` call in fn_7F1EB470 was wrong: the original only calls that function twice in the constructor, both on the model at 0x3C; the +0x28 object is only counted and released there.

<!-- archive: L7117-L7117 -->
- Tool note: `fncmp --all` pairs the five large functions with the wrong compiled symbols when several constructor/destructor-like functions exist; use explicit `SYMBOL=TARGET` pairs. Variant searches over declaration/statement order improved fn_7F1EB470 to 64 differing instructions (two member stores instead of `Set(0,0,0,0)`), fn_7F1EB610 to 75 (a temporary `TVector4` for the model vector) and the constructor to 55 (`GetModelRef()` for the counted model); the destructor is down to 4 differing instructions (scheduling of `li r0,0` against the load of `m_pAnimD0->m_oUnk18.m_pNamedAnimationSet`). None reached a full match.

## AWalkerShockwave constructor (matched)

<!-- archive: L15461-L15463 -->
- The model lookup builds its `TString8` argument inside the call:
  `m_pModel = lbl_801958A0->Unk7F05F25C(TString8("fx_walkershockwaveadd", TNULL));`

