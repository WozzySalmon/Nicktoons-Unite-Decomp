# Unit notes: `game/ABINKMoviePlayer.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## AMoviePlayer (split from Unk7F051598, linked)

<!-- archive: L13184-L13185 -->
- The rest of the old dtk unit was split again: `game/ABINKMoviePlayer.cpp` (below) and `game/Main.cpp` (was `game/Unk7F052674.cpp`, 0x7F052674-0x7F052BAC, linked): TGUI component copying (fn_7F052674), a RecurseTree callback (fn_7F052A34) and `main` (fn_7F052A74, with `"start"` and the copyright string). Its `.rodata` starts at the `"bad_alloc"` at 0x8004E8A0.

## ABINKMoviePlayer (split from Unk7F051598, NonMatching)

<!-- archive: L13188-L13188 -->
- `game/ABINKMoviePlayer.cpp` (0x7F0516D4-0x7F052674, NonMatching, no `.rodata` range yet): OpenBarnyard's Bink player on the GameCube. 0x180 bytes: playing/paused/loop at 0x24-0x2C, the movie name (0x100) at 0x30, the `HBINK` at 0x130, the frame number, the play flags, the volume, a 1024x512 texture (made by `TUnk7F2B5658::Unk7F2B57C0`) and a sprite material at 0x140/0x144, a `Rect` (texture, material, four `TVector2`) at 0x148, the Bink volume at 0x170, its own viewport at 0x174 and the two AX sound memory functions at 0x178. `fn_7F0516D4` (AApplication's `Create`) news it; vtable `_vt.16ABINKMoviePlayer` (0x8004E7F8, 0xA0 bytes). Play flag bit 0 is loop and bit 1 is mute (PlayMovie calls `Mute`, slot 4).

<!-- archive: L13189-L13189 -->
- The Bink library calls are declared `extern "C"` with `__asm__` labels (Bink stays as original bytes): BinkOpen fn_7F2BEE78, BinkClose fn_7F2C0FF0, BinkDoFrame fn_7F2C04A0, BinkCopyToBufferRect fn_7F2BFD5C (11 arguments: the frame is copied as 640x448 from 0,0), BinkNextFrame, BinkWait, BinkService, BinkPause, BinkGoto, BinkSetVolume, BinkSetSoundOnOff, BinkSetSoundTrack, BinkGetError, BinkSetMemory, BinkSoundUseAX, BinkSetSoundSystem.

<!-- archive: L13190-L13190 -->
- 23 of 30 functions match. Left: `BeginRender` (the `PROJECTIONPARAMS` address register: see the `TVector2` note in `docs/prodg_notes.md`), `DrawMovie` (the original copies the four vectors word by word into stack slots inside the loop, with no address registers for the locals; locals with assignment, per-iteration locals and a struct copy were tried), `CreateSurfaces` (the original's frame is 0x20 bytes bigger: a dead 0x20-byte local, maybe four `TVector2`), `SetVolume` (the original has a dead `mr r9, r11` in the loop preheader), `PauseMovie` (`li r4, 0; beq; li r4, 1` for the pause flag; `!= 0`, `? 1 : 0`, `(bool)`, `!!` and a local all give `li 1; bne; li 0`), `DecodeFrame` (two instructions swapped before `BinkCopyToBufferRect`), and `OnCreate`, which only differs in the four Bink memory callbacks it passes (they are global functions here; in the original they are probably static).

<!-- archive: L13191-L13191 -->
- `DecodeFrame` locks the texture with `TUnk7F2B45F4::Unk7F2B5504`, which fills 8 words (data, mip level count, six level pointers): the local must be that size (the frame size shows it).

<!-- archive: L13192-L13193 -->
- `TUnk7F2B5658::Unk7F2B57C0` takes 9 arguments (it passes all of them on to the `TUnk7F2B45F4` constructor); it was declared with 8. With the ninth and a plain `new` (no null check: the game's `operator new` isn't `throw()`) it matches (`toshi/TVertexFactoryResource.cpp`). `TMaterial::SetTexture` is inline here (the original indexes `m_pTextures` with a register holding 0).

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16016-L16019 -->
- **ABINKMoviePlayer:** fn_7F051A5C, fn_7F051BC4, fn_7F051D04 and
  fn_7F052524 are BeginRender, DrawMovie, CreateSurfaces and SetVolume
  (call sites in the verified Render and PlayMovie, and their own calls).
  The source defines them in a different order from the original.

<!-- archive: L16020-L16029 -->
- **Stale `__asm__` labels (2026-12-06).** TString's Format calls
  `TStringManager::String8FormatV/String16FormatV` (the old `fn_7F29612C` /
  `fn_7F2963F4` externs pointed at renamed symbols). AApplication's
  placeholders now use `__13ASoundManager`, `Create__14ALocaleManager`,
  `Unk7F23F04C__12TUnk80195F10`, `Unk7F02FE88__Fv` and `Unk7F02FEF4__Fv`.
  Named from their verified callers and their own near-identical code:
  Unk7F1D9898 (TUnk7F1D9754), Unk7F1E2B98 (TUnk7F1E28BC), Unk7F16F350
  (AProjectileCrockerPowerDrain), Unk7F1DEEFC (TUnk7F1DE9D0), Unk7F1DA1A4
  (TUnk7F1D9EBC), Unk7F1DA820 (TUnk7F1DA5E4), and fn_7F064A8C as the
  TUnk80195910 constructor.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21762-L21769 -->
- Matches lost: ABINKMoviePlayer `CreateSurfaces` (16 off, 32 bytes; maybe
  four `TVector2` temporaries for `m_oRect`), AGndMotorComponent
  `fn_7F0B6918` (87), APlayerBehaviour `Unk7F0B1CB0` (6; unit unlinked),
  AGiantClam `Unk7F082B5C` (32; unit unlinked), ACalamitous `Unk7F11757C`
  (15), AFleabotBoss `Unk7F0FF8CC` (23), TUnk7F06A114 `Unk7F06B528` (32;
  the camera reader keeps a target and eye at those offsets), AAIMoveProbe
  `ProbeGround` (46; OpenToshi's has a `vNormal` there), plus this
  session's AAIPathFinder, AActor, TUnk7F053798 and ADoomsdayTrooper ones.

