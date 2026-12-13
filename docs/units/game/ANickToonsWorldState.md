# Unit notes: `game/ANickToonsWorldState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10327-L10337 -->
- `game/ANickToonsWorldState.cpp` (was `game/Unk7F06D6E0.cpp`) has its real source but stays
  NonMatching: 28 of 42 functions verify, 2 local static-init globals are
  UNVERIFIED, and 12 still differ (the constructor/destructor, OnDeactivate,
  OnInsertion, OnRemoval, OnResume, OnUpdate, Unk7F06E690, Unk7F06E820,
  Unk7F06EA30, Unk7F06EB10 and Unk7F06EE14). The preceding file
  `game/Unk7F06D3C0.cpp` (NonMatching) holds the five
  level-table functions, declared in `include/game/TLevelEntry.h`; all five
  VERIFY and keep their address names (`Unk7F06D3C0__Fi` ...). The callers
  (ANickToonsWorldState, SaveLoad, AGameLoader, the front-end screens, the
  loading screen, `TUnk7F20EFA4.h`) include that header instead of their own
  `fn_` declarations.

<!-- archive: L10338-L10342 -->
- The level table itself (18 entries of 0x50 bytes at 0x80051A48,
  `TLevelEntry`) and the empty level name (`lbl_8005089C`) are still
  referenced by label: the unit doesn't own its `.rodata` (0x800505F0, the
  level paths) yet. `Unk7F06D3C0` returns `const TLevelEntry *`;
  `Unk7F06D544` returns `TWCHAR *`.

<!-- archive: L10343-L10347 -->
- `TUnk80195958` is the same object as the `ANickToonsWorldState` singleton:
  its `m_iUnk88/90/98`, `m_fUnk9C`, `m_pUnkAC/B0` and the command handlers
  `Unk7F06E42C/E690/E780/EFE8` are really the world state's. Until the two
  classes are merged, both declare the handlers with their original labels
  (`fn_7F06E42C`...), and this unit defines them through `TUnk80195958`.

<!-- archive: L10348-L10352 -->
- The effect hooks fn_7F01D090/D0EC/D18C/D1C4/D1FC/D4C0/D4EC/D518/D544/D934/
  D960/D98C are declared as members of `ACamera` (include/game/ACamera.h),
  with their original labels; their r3 is the camera/effect object. The
  in-game menu is created with `new AWeaponUpgradeState()` (main's
  constructor declaration), not with the former free `Unk7F1D5E3C`.

<!-- archive: L10353-L10356 -->
- `TUnk801956D8.h` and `ALetterBoxHudElement.h` each declare the GUI manager
  with the 0xD0 word's real type for their callers (`TUINT32 m_uiUnkD0` /
  `TINT m_iUnkD0`), guarded so only one definition is active; there is no
  union. Main's duplicate `TUnk80195C40::m_iUnk518` was removed.

<!-- archive: L10357-L10361 -->
- `TUnk801959D0` is now `ANTEntityManager`; the trigger-name cleanup calls
  `Unk7F081A3C` on its singleton. The GUI element at +0xB4 is main's
  `TUnk7F2AE5C0` member; no placement new is used. The 0x14-byte prefix of
  `TUnk7F071634` carries the real first eleven slots of lbl_80052D98, slot 11
  being fn_7F0705A8.

<!-- archive: L10362-L10364 -->
- The original passes unused flag/float arguments to several of these effect
  hooks; their declarations include them because the call sites load those
  registers.

## ANickToonsWorldState: a TSingleton as second base; fn_7F06F144 is ProcessCommand

<!-- archive: L15702-L15708 -->
- The constructor stores `this` in `.sdata` 0x80195958 right after the
  ANTWorldGameState constructor and before its own vtable store; the
  destructor clears it after the member destructor (`m_oUnkB4`) and before
  `~ANTWorldGameState`. So the class is
  `ANTWorldGameState, TSingleton<ANickToonsWorldState>`, whose 4 bytes are the
  old `m_aUnk5C`. Label renamed; TUnk80195958 (the stand-in other units use)
  now aliases the new name.

<!-- archive: L15709-L15710 -->
- Constructor: an initializer list in declaration order; destructor: empty
  (the old body called the member and base destructors by hand).

<!-- archive: L15711-L15714 -->
- `fn_7F06F144` (in game/ANTWorldGameState.cpp) is slot 7 of the vtable:
  ANickToonsWorldState's `ProcessCommand` override. Renamed with its unit's
  `_GLOBAL_.I/.D` functions.

## ANickToonsWorldState: OnRemoval matches, OnUpdate 1 off

<!-- archive: L16244-L16244 -->
- `OnRemoval` verifies: `TUnk80195710::Unk7F03A2AC(0.0f)` is a member call, and the message box, the world object at 0x64 and the two boxes at 0xAC/0xB0 are `delete`d (the old code ran destructors without freeing, and called slot 11 on the world object). The world object stand-in's slot 1 is now its virtual destructor (`fn_7F070468`).

<!-- archive: L16245-L16245 -->
- `OnUpdate` follows the original. A pending state 1 pushes `new AInGameMainMenuState(6)` with the input event, and the weapon-upgrade state is pushed (the old code only allocated it). The quit path loads `m_pUnk58->m_uiUnk08` (not the world object's byte), and the world update is `m_pUnk58` slot 2 with the frame time. `Unk7F06E2DC(TFLOAT)` passes the frame time on to the world object's slot 11 (renamed `Unk7F06E2DC__20ANickToonsWorldStatef`; the caller sets f1). The cases of the final switch are written 2 then 1 (the order of their bodies).

<!-- archive: L16246-L16247 -->
- The one difference left is an `extsh` before `Unk7F24091C(TINT16)`: the original passes `Unk7F06D3D4`'s int result unextended (the callee also assumes it is already a short); a `TINT16` local only moves the `extsh` to the assignment.

## ANickToonsWorldState and SaveLoad (Unk7F24091C)

<!-- archive: L16349-L16349 -->
- `ANickToonsWorldState`'s constructor verifies: 0x6C, 0x70, 0x7C and 0x9C start at 0.0 and 0x84 at 5.0 (the old code had 5.0 and -1.0).

<!-- archive: L16350-L16350 -->
- `OnDeactivate` verifies. The first loop calls `Unk7F01D4C0` on each player's 0x310 object without a null check on the player. When the current state is not a fly-through (and not the in-game menu with kind 7 or 8), it clears the music manager's 0x44 and calls `ASoundManager::Unk7F03E060("Music", 1)`. Otherwise, while `TUnk80195D14` exists, it hides (slot 9) the HUD element at 0x458 of each player with a 0x310 object. Then it calls `TUnk80195D14::Unk7F1C7568` if that singleton exists. The message flag `| 2` is skipped only for menu kind 6. The old code called `Delete` (slot 2) where the original calls `GetClass`, and missed the music and HUD parts.

## game/ANickToonsWorldState `.rodata`

<!-- archive: L21465-L21466 -->
- Header strings: `toshi/TRenderName.h` (`""`, `[ERROR]`), `game/TUnk7F20EFA4.h`
  (its `L""`), then `toshi/TTextureFactory.h`.

<!-- archive: L21467-L21468 -->
- `Unk25` is out of line after `Unk7` (it was inline in the header, written
  after the static initialiser); `ProcessInput` after `Unk7F06E314`.

<!-- archive: L21469-L21471 -->
- Stand-ins: unread 1.0f, -1.0f before `Unk7F06E900`, and a trailing
  int-to-float double.

## Inline getter sweep (+1108)

<!-- archive: L21725-L21729 -->
- tools/sweep.py tried every one-line inline getter in include/
  (`T GetX() const { return m_x; }`, 139 field/getter pairs) in place of
  direct reads of its field. Matched: AWalkerShield::Unk7F082B5C (+688) and
  one ASSeqState function (+420); closer in 13 more units (Unk7F27ADA4
  104 -> 39, APropWater 207 -> 129, ANickToonsWorldState 98 -> 75, ...).

