# Unit notes: `game/ASoundManager.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8617-L8617 -->
- `ASoundManager::Unk7F03E3D0` and `Unk7F03E370` take one argument, and `Unk7F03DA64` takes four (the earlier header guesses had extra arguments). The changeFOV multiplier at 0x800A79CC is 0.017453294f (pi/180), not an arbitrary smaller value.

<!-- archive: L8618-L8618 -->
- `StartCommand`'s command-name array lives in `.sdata` at 0x80195EF8; only its first entry ("StartMiniGame") is compared. The original's second "bad_alloc" block at 0x800A7940 belongs to the next file, so the unit's `.rodata` range ends there.

<!-- archive: L8619-L8619 -->
- `GetActor` returns main's `ANTWorldEntity *` and calls now use its real slots (`Unk4`, `Unk5`, `Unk6`, `Unk7F084674`). `Instruction` now has typed fields (unions for 0x10/0x14, `m_aUnk18`, `m_iUnk48`, `m_iUnk4C`) instead of a generic `TINT[16]`.

## game/Unk7F037D6C.cpp (0x7F037D6C-0x7F042AD0): ASoundManager and the GUI elements before it

<!-- archive: L12490-L12490 -->
- The unit is two things: the first ~12 KB (0x7F037D6C-0x7F03AE0C) are GUI element classes (`TUnkGUIElement` subclasses, not written), and from `GetClass__C13ASoundManager` (0x7F03AE0C) on it is `ASoundManager : TTask` (0xAAF60 bytes, 16-aligned because of its `TVector4` block at 0x8DC10; the stub's 0xAAF5C was wrong) plus the template copies it needs (name map, lists, pools, dynamic vectors).

<!-- archive: L12491-L12491 -->
- Vtable (lbl_8004A010): TTask's 11 virtuals, then `Reset` fn_7F03B554, `OnCreate` fn_7F03B698, `OnUpdate` fn_7F03B798, `OnDestroy` fn_7F03B720, `OnChildDied` fn_7F03BD24 (empty), `OnDeactivate` fn_7F03B76C (empty) and a new slot 15, fn_7F03B748 (`Unk15`, calls `Unk7F03E1AC(!b)`). The old placeholder virtuals `Unk0..Unk6, Update` were this vtable seen from outside: `Update` is `OnUpdate` (slot 8); `Update` is now an inline wrapper.

<!-- archive: L12492-L12492 -->
- Layout: pools of 0x18 bytes at 0x24/0x3C/0x54/0x6C (objects 0x30, 0x14, 0x1C, 0x10 bytes), two `T2Map<TPString8, TINT, TPString8::Comparator>` at 0x84 (sound name to sound index) and 0x9C (group name to group index), 0x2B3 `ASoundDef` (0x348 bytes) at 0xB4, 128 `ASoundVoice` (0x360) at 0x8DC50, 16 `ASoundGroup` (0x1C, volume at 0xC) at 0xA8C58, a list of sound indices at 0xA8E18 (nodes from the pool at 0xA8E30), then the `THPTimer` at 0xAAEBC, the music mode at 0xAAF24, the listener at 0xAAF38 and FMOD buffer sizes/pointers at 0xAAF4C-0xAAF58.

<!-- archive: L12493-L12493 -->
- Verified: `Unk7F03CA00`, `D688` (name map lookups: `NameMap::Find` then `End()`; `T2Map::End` for this map is fn_7F0413D4, renamed in `symbols.txt` to `End__t5T2Map3Z9TPString8ZiZQ29TPString810Comparator`), `CBE8`, `CC28`, `CC8C`, `D078`, `D2F4`, `D768`, `D8EC`, `DCB8`, `E370`, `E3B8`, `E3D0`, `FD24`, `FD90`, `OnDestroy`, `Unk15`, `OnDeactivate`, `OnChildDied`, the listener callback `fn_7F03B770` and the static initialisation.

<!-- archive: L12494-L12494 -->
- Idioms: indexing the voice or group array through a local base pointer (`ASoundVoice *pVoices = m_aVoices; pVoices[i].x`) gives the original's `addis`/`add`/displacement order; with `m_aVoices[i].x` directly GCC puts the index first. An early `if (id == -1) return 0;` gives the original's `beq` layout where `if (id != -1) { return ...; } return 0;` gives `bne`. `a <= b` written as such produces `cror un,eq,lt`/`bso` (the early-return form of `Unk7F03D8EC`).

<!-- archive: L12495-L12495 -->
- Not matching: `OnCreate` (fn_7F03B698, 2 differ: the loop test is `cmpwi 0x2B3; blt` in the original and `<= 690; ble` here, every loop form tried gives `ble`), `Unk7F03FC54` (fn_7F03FC54: the original sets `r3 = 0` before the branch and `r3 = 1` at the end, ours keeps the result in a callee-saved register or duplicates the epilogue).

<!-- archive: L12496-L12496 -->
- Not written: the constructor/destructor (pools, maps, lists and arrays have no named types yet), the event scheduler (`fn_7F03E650/E728/E810` create 0x30-byte events from the pool at 0x24 and insert them in a time-sorted list, `fn_7F03E904`), the per-voice lists and the template copies (lists, dynamic vector, TBitArray users) at 0x7F0412FC-0x7F042A44.

<!-- archive: L12497-L12497 -->
- Music manager (0x7F039DC4-0x7F03AD64, `TUnk80195710`, 0x48 bytes, no vtable, a `TUnkSingletonBaseD` base): it plays one music track through `ASoundManager` and runs a queue of command objects (nodes of two `T2SList`s at 0x24 and 0x28; the second holds commands queued while `Unk7F03A078(1)` holds the queue). A command (`TUnk80195710Command`: next at 0, manager at 4, vptr at 8; slots dtor, `Start`, `Update(dt)` (TTRUE when done), `GetType`, `GetTrack`) is `TUnk80195710Play` (type 0, vtable lbl_80049950: starts a track and fades it in), `FadeOut` (1, lbl_80049988), `Pause` (2, lbl_80049918), `Resume` (3, lbl_800498E0) or `Stream` (4, vtable at lbl_800498A4+, never created in this unit). They are `new (g_pUnk800E86D0[0])` with inline constructors; the constructors' field store order matters (`Pause`: time left first; `FadeOut`: duration first; `Resume`: elapsed first). Verified: `Unk7F03A078`, `A0F8`, `A134`, `A3F4`, `A444`, `A4D8`, `A568`, `A5C8`, `A5E8`, `A6AC`, `A780`, the destructor, every command's `Start`, `GetType`, `GetTrack`, destructor and `Play`/`Resume`/`Stream`/`FadeOut::Update` (`FadeOut::Update` verifies as written but renamed only in part), `ASoundManager::Unk7F040F0C`. Style that gave the original's branch layout: early returns with `if (m_fDuration <= 0.0f) return bDone;` first (not nested `if (m_fDuration > 0.0f)`), and `if (!(m_fDuration > 0.0f)) { f(1.0f); return; } f(0.0f);` for the start functions.

<!-- archive: L12498-L12498 -->
- Music manager not matching: the constructor (original stores in an order the member constructors can't give: `m_oUnk2C`'s six words and the list roots are written inline), `Unk7F03A490`/`A65C` (compare before the store of the sound), `Pause::Update` (the common `li r3,1` tail is laid out differently), `Update` (fn_7F039E8C; the original inlines `RandRaw` with a local copy of the count: `subi r11,r11,1; stw r11,4(r31); cmpwi r11,-1`).

<!-- archive: L12499-L12499 -->
- `ASoundManager` music calls: `Unk7F040F30/FB4/1038` fill a `TSoundExtra` (a struct whose constructor sets `{0, -1, -2, -1}`) and call `Unk7F03CC28`, which copies it and calls `Unk7F03CC8C` and then `Unk7F03CCBC`; they are written but not matching (instruction order of the struct stores).

<!-- archive: L12500-L12503 -->
- GUI elements and sound loader (second pass): `TUnk7F038B90` (the menu element base) now has a real out-of-line destructor (`_._12TUnk7F038B90`, fn_7F038BDC: GCC stores the vptr in an explicit destructor; the original's derived destructors call it) and `Unk11`, `Unk12`, `Unk13`, `SetEnabled`, `Unk19` verify; its constructor matches except for the vtable name. `TUnk7F03800C::Unk7F038488` (frees the six child pictures and the texture library) verifies; its constructor stores `m_uiUnk4C` before the vptr in the original, which no form tried reproduces. `TUnk8019570C` (the sound loader at lbl_8019570C, 0x38 bytes: two `T2DynamicVector<TUnk8019570CEntry>` of {bank, flag} at 0x4 and 0x1C, vptr at 0x34, `TUnkSingletonBaseD` base): constructor, `Unk7F039960` and `Unk7F0399F0` match (only their callee names were unresolved); the vector's `End`, `PushBack` and `Clear` instances verify and are renamed in `symbols.txt`; `Find` differs (the original's loop is shaped differently); the destructor matches in structure but the vtable and member order differ. Not written: the loader's name-array functions (fn_7F0397A4, fn_7F039884), the other GUI classes (fn_7F037D6C animation, fn_7F038698, fn_7F038C88 and later, whose classes are declared locally in AGameState.cpp and others), and the `ASoundManager` constructor/destructor (needs the four pool element types (0x30 events, 0x14, 0x1C, 0x10), the time-sorted event list, `ASoundDef`/`ASoundVoice` constructors and fn_7F04125C's statics).

Follow-up (same unit): `AFadeTransitionState::OnUpdate` (`fn_7F1C7A24`) verifies. The world in `lbl_80195918` is called through a local class with a 0x560-byte prefix, so its vptr lands at 0x560 (slot 2 is its per-frame call); the camera controller call is `TUnk80195960::Unk7F082B5C`. The end is `if (bDone) {...return 1;} return AGameState::OnUpdate(dt);` (the other order flips the branch). `TUnk80195D1C::Unk7F1C7808` (shares a counter out between the players that are there, `FloorToInt` of the quotient, `Clip` to 999) is written with 4 differing words (register choice of the counter pointer). `TUnk80195D14::Unk7F1C6060` is written and differs only in saved-register order and `stwx` operand order. `TUnk801956A0` got `Unk7F027DA0Dev`, the same function (`fn_7F027DA0`) called with the device argument as the original does. Still not written: the player manager's constructor/destructor, `fn_7F1C5B08`, `fn_7F1C5D64`, `fn_7F1C5EB0`, `fn_7F1C6110`, `fn_7F1C63F8`, `fn_7F1C653C` and the rest of the input functions (each uses the input singletons' types and a byte table at 0x2DC that no header describes), and the 0x2028-byte table fill.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L14569-L14576 -->
- `game/Unk7F037D6C` voice reset `ASoundVoice::Unk7F03FFC8` (fn_7F03FFC8) matches.
  The voice's 0x54 member is a node plus a `T2DList<ASoundCommand> *` (0xC);
  `T2DList<T>::DeleteAll(T2Allocator *)` (pop front, `Delete` to the pool) has
  three copies: commands fn_7F0415D0, callbacks fn_7F042018, parts fn_7F0420C4.
  Needed: the end-callback list in a pointer local, both callback lists through
  `pCallbacks[i]` (gives the down-counted loop), `IsLinked() == TTRUE` (gives
  `cmpwi 1; bne`), and the field stores in the order 8, 14, 18, 1C, C, 10
  (the scheduler reorders them to the original's 10, 1C, 8, 14, 18, C).

<!-- archive: L14577-L14588 -->
- `game/Unk7F037D6C`: the command-list loops `Unk7F0401BC` (remove commands
  of a type) and `Unk7F0402B8` (set their value) match. Both keep three
  iterators on the stack: `it` and `itEnd` default-constructed then assigned
  from `Begin()`/`End()`, and the loop iterator copied from `it`. The erase
  passes a named `Iterator itErase(pCommand)` to `Erase(Iterator &)`
  (fn_7F042128). `Unk7F03E3F4(ASoundBank *)` (bank frequency times the
  sample's scale at 0x14, over the 0x293 ordinary sounds) needs
  `a_pBank == rSample.m_pBank` in that order. `Unk7F040374` (weighted random
  sample of a track; weight at sample 0x2C) needs the per-track counts read
  through a pointer local (`pCounts[a_iTrack]` gives `lwzx r3,r5,r9`) and a
  separate index for the weights array. AApplication's stand-in class
  `TUnk7F043640` is `ASoundBank` (its `Find` is at 0x7F043640).

<!-- archive: L14589-L14597 -->
- `game/Unk7F037D6C`: `ASoundManager::Load` (fn_7F03C948: TTRB load, the
  parser fn_7F03BD28, then the "Voice" group added to the group map and
  FMOD's memory statistics fn_7F2D4DA8 read into unused locals) matches with
  an early `return TFALSE` on a failed load. The group pause `Unk7F03E060`
  matches with the voice array's pointer local declared inside the loop
  (outside it, the subtraction reassociates). The global pause `Unk7F03E1AC`
  needs both voice loops' pointer locals inside the loop; it and the
  destructor verify since the group array is a `T2Array<ASoundGroup, 16>`
  indexed through `operator[]` (the index then takes r9, as in the original;
  `docs/prodg/inlines_calls_args.md`, "`T2Array::operator[]`").

<!-- archive: L14598-L14626 -->
- `game/Unk7F037D6C`: the per-voice pause `Unk7F03DD14` matches. OpenBarnyard's
  `ASoundManager::PauseCue` is its later version (Barnyard's `Cue` = voice,
  `SoundEvent` = `ASoundCommand`, the cue's `oEventList` = the voice's 0x54
  `ASoundVoiceBuffer`, `m_QueuedSortedEventLists` = the manager's list at
  0xAAEB4, now `ASoundVoiceBufferList m_oCommandVoices`). Needed:
  - `ASoundVoiceBuffer` derives from `T2DList<ASoundVoiceBuffer>::Node`; its
    list copies are Begin fn_7F041584, End fn_7F041594, InsertBefore
    fn_7F041878; the command list's Size is fn_7F006178 (AApplication).
  - `ASoundVoiceBufferList::Push` (Barnyard's `T2SortedList::Push` with
    `FindInsertionPoint` written into it): `Iterator it;` then
    `for (it = Begin(); ...)`, break on `Compare(...) < 0`, then
    `return InsertBefore(it, a_pValue);`. A separate inline
    FindInsertionPoint adds a copy of the returned iterator.
  - `T2DList<T>::InsertBefore` takes `const Iterator &` (the caller passes
    `it`'s own address); the AI units' two copies were renamed to the `RC`
    mangling and AAINavigator's explicit instantiation updated (both units'
    counts unchanged).
  - The comparator: sizes compared signed (`(TINT)Size() > 0`), nested
    `if (A) { if (B) {...} return 1; }`, and
    `if (a > b) return 1; if (!(a >= b)) return -1; return 0;` (shares the
    `li -1` with the outer return).
  - The pause early-returns on `m_fUnk1C >= 0.0f`, unpause on `<= 0.0f`;
    `TFLOAT fPaused = time - m_fUnk1C;` is computed and `m_fUnk1C = -1`
    stored before `m_fUnk14 += fPaused`; each part loop takes
    `ASoundVoicePart *pPart = it;`; the stream position is
    `TINT iHandle = LoadHandle(...)` first, then
    `GetVoice(a_iVoice)->m_iUnk20 = fn_7F2E085C(iHandle)` (an inline
    `GetVoice` with the array pointer local; the original recomputes the
    voice's address after the call).

<!-- archive: L14639-L14651 -->
- `game/Unk7F037D6C`: `Unk7F03E904` (OpenBarnyard's `AddEventToCue`)
  matches. The voice's command list is now `ASoundCommandList`, a
  `T2SortedList<ASoundCommand, T2DList<ASoundCommand>,
  ASoundCommandSortResults>`; the manager's list at 0xAAEB4 is the same
  template over `ASoundVoiceBuffer` (`T2SortedList.h` gained a partial
  specialization for `T2DList` containers with Barnyard's inline `Push`;
  AAINetwork's `T2SList` form is unchanged). Needed: `pFirst = TNULL` then
  `if (!IsEmpty()) pFirst = Front();` (Front is fn_7F006170), and the
  re-sort written out as `if (IsLinked() == TTRUE) Remove(); Push(...)`
  rather than an inline `ReInsert` (that nests the second `Push` and moves
  its stack slots). The command sort functor ends
  `if (!(a >= b)) return -1; return 0;`. The command list's InsertBefore
  copy is fn_7F041ED4.

<!-- archive: L14652-L14659 -->
- `game/Unk7F037D6C`: command handler `Unk7F03F830` (type 1, OpenBarnyard's
  `EventHandler_PlayStream`) matches as Barnyard writes it. New types:
  `ASoundVoicePart()` has Barnyard's ChannelRef defaults (channel -1, volume
  1.0, frequency 44100) as member initialisers; `ASoundStream` (0x14,
  Barnyard's StreamRef: part, voice, -1) comes from the pool at 0x3C, now
  `T2DynamicObjectPool<ASoundStream> m_oStreamPool`, and waits in
  `T2DList<ASoundStream> m_oStreams` at 0xA8C50. PushBack copies:
  fn_7F041F78 (parts), fn_7F041FA4 (streams).

<!-- archive: L14660-L14672 -->
- `game/Unk7F037D6C`: `Unk7F03F0AC` (free a channel: stop the parts of the
  voice whose channel has the lowest FMOD priority, fn_7F2D9CFC) matches.
  It starts from `lbl_801984F8` read as one small-data `const TINT`
  (INT_MAX; an `[8]` array declaration gives `lis`/`lwz`), indexes
  `pVoices[i]` with no voice local, and tests `!(m_fUnk14 <= 0.0f)`.
  The sample-play handler `Unk7F03F370` (OpenBarnyard's
  `EventHandler_PlaySound` without the sample-mode/pan calls and STARTED
  flags) is written, 303 of 304: the clamped `m_ui8Priority` (ASoundDef
  0x14 is a byte; 0x18 is the minimum 3D distance) reaches FMOD's
  SetPriority through a `clrlwi` this source does not produce (tried
  TUINT/TUINT8 locals, `128u`, a cast, TMath::Min), and the part and sample
  handle sit in r31/r30 the other way round. Its part erase copy is
  fn_7F041F2C.

<!-- archive: L14673-L14678 -->
- `game/Unk7F037D6C`: `OnCreate` (fn_7F03B698) and the FMOD set-up
  `Unk7F03FC54` were already written under address labels; both now carry
  their names. OnCreate is 2 off (the original's loop ends `cmpwi 0x2B3;
  blt`, every loop form here gives `cmpwi 690; ble`); the FMOD set-up is one
  instruction long (the original loads `li r3,0` before the FSOUND_Init
  branch and falls through to `li r3,1`).

<!-- archive: L14679-L14688 -->
- `game/Unk7F037D6C`: `Reset` (fn_7F03B554, OpenBarnyard's Reset) is
  written, 2 off with the same music-loop test as OnCreate (`cmpwi 0x2B3;
  blt` in the original, `cmpwi 690; ble` here; the counter's address is
  taken for `Push(const TINT &)` in both). Needed otherwise: the voices
  through `GetVoice(i)` (a pointer local outside the loop gives an
  end-pointer loop instead of the count-down), the sounds array pointer
  declared inside the music loop, and the stream list's
  `DeleteAll(&m_oStreamPool)` (copies fn_7F041688/640/654).
  `ASoundSampleVector::Unk7F041788(n)` (fn_7F041788) drops the samples past
  n and reallocates.

<!-- archive: L14693-L14724 -->
- `game/Unk7F037D6C`: the constructor (`__13ASoundManager`, fn_7F03AE80)
  matches, and the create functions are now compiled (`TDEFINE_CLASS`).
  The destructor (fn_7F03B314) verifies with the group array as a
  `T2Array` (it was 5 off: the group map (0x9C) and the command pool (0x24)
  addresses swapped r22/r23).
  - Layout found: `ASoundManager` derives from `TTask` and
    `TSingleton<ASoundManager>` (the 4 bytes at 0x20; `lbl_80195730` is
    `_t10TSingleton1Z13ASoundManager.ms_pSingleton`). The sounds and the
    voices are each a struct holding the array (`ASoundDefArray`,
    `ASoundVoiceArray`): the sounds' constructor is out of line
    (`__14ASoundDefArray`, fn_7F042390, with `ASoundDef()` inline), and the
    destructor finds each array's end from its start. `ASoundDef`'s
    destructor is out of line (`_._9ASoundDef`, fn_7F0422EC). The camera
    data at 0x8DC10 is OpenBarnyard's `CameraData` (ZERO, ZERO, POSZ,
    NEGY). The index list at 0xA8E18 takes its nodes from a
    `T2ObjectPool<Node, 0x2B3>` at 0xA8E30 (objects 16-aligned at +0x10).
    0xAAED0 is OpenBarnyard's `SoundEventManager`: 8 member-function
    pointers (8 bytes each in GCC 2.95), cleared with `memset`, handlers set
    for types 0, 1, 2, 3, 4 and 6. 0xAAF10-0xAAF20 are OpenBarnyard's muted
    flag, min-hardware flag, 32, 32 and 22050; 0xAAF28 is a `TSoundExtra`.
  - The pools at 0x54 and 0x6C share one vtable, so they are one type:
    `T2DynamicObjectPool` takes the object size as an optional argument.
  - The FMOD calls are `FSOUND_SetReserved(ch, signed char)` and
    `FSOUND_SetPriority(ch, int)`, both returning `signed char`: with `void`
    the constant arguments load in the other order (rule in
    docs/prodg_notes.md).
  - Named from their vtable slots (not compiled yet: the unit owns no
    `.rodata`, so the template vtables are not emitted): the ten functions
    of each of the four pools; `_vt.13ASoundManager` and the pool vtables.
    `fn_7F04125C`/`fn_7F041288` load and free the TRB whose "Main" symbol
    is `TUnk80195718::ms_pSingleton` (VERIFIED, named
    `Unk7F04125C`/`Unk7F041288`); the red-black tree's constructor,
    destructor and `Insert` copies are named and VERIFY.

<!-- archive: L14725-L14749 -->
- `game/Unk7F037D6C`: `Unk7F03EB58` (OpenBarnyard's `UpdateStreamCue`:
  start a stream once FMOD has opened it, then queue the next sample of the
  looping tracks) matches. `OnUpdate` (fn_7F03B798, from the vtable slot) is
  written and 17 off, all in the camera branch (r28/r29 and r7/r8 swapped
  around the `1.0f` load); the event loop, the stream loop and the voice
  loop match.
  - The open-state checks are an if-chain in the order -1, -2, -3, 0 whose
    -1 and -3 bodies are the same code (cross-jumping merges them); a
    `switch` gives a compare tree.
  - The channel's 3D position goes through an inline helper with a
    reference parameter (`ToFMODVector`, z negated): the stores then go
    through a pointer, one component at a time. The play handler
    (`Unk7F03F370`) has the same code and now uses it too.
  - `pDone = it; Iterator itErase(pDone); it = Erase(itErase);
    Delete(pDone)` (as in the play handler) keeps the part in a register.
  - Indexing through a pointer local declared where it is used
    (`TINT *aLoops = pVoice->m_oUnk70.m_aItems;` inside the loop) gives the
    original's `lwzx rIndex, rBase` operand order (rule in
    docs/prodg_notes.md).
  - FMOD calls now return `signed char` as FMOD's do (SetFrequency,
    SetVolume, SetPaused, 3D_SetAttributes, 3D_SetMinMaxDistance,
    Sample_SetMode); `fn_7F2D9040`'s void declaration swapped its argument
    loads.
  - Named: `IsEmpty`/`Front` of `T2DList<ASoundVoiceBuffer>` and
    `Begin`/`End` of `T2DList<ASoundStream>` (VERIFIED).

<!-- archive: L14750-L14788 -->
- `game/Unk7F037D6C`: `fn_7F0404D4` (play a track of a voice's sound: one
  sample, or every sample in [start, end)), `fn_7F040A14` (the track's next
  sample: modes 1-3 one past the highest in its history, wrapped; 4-6 at
  random), `fn_7F040BB8` (queue one sample) and `fn_7F0410BC` (find a
  sample by its bank name) match.
  - The volume times the group's volume is a new local (`fGroupVolume`),
    not `fVolume *=` (Clip takes `fVolume`'s address, so `*=` stores it
    back). The `TVector3` argument is a local filled member by member
    (`v.x = ...; v.y = ...; v.z = 0.0f;`): the constructor's `Set` stores
    through a pointer register.
  - The group goes through `ASoundGroup *pGroups = m_aGroups;
    pGroups[i].m_fVolume` (`addis; add; lfs -0x739c`), as in the other
    functions. `TFLOAT fVarDelay = pSample->m_fVarDelay;` before the random
    call keeps it in f31 across the inline `GetFloat`.
  - The track is read as `aTracks[a_iTrack].m_iUnk0` and passed as
    `&aTracks[a_iTrack]` with `aTracks` a pointer local: a `pTrack =
    &aTracks[i]` variable gives base-first `lwzx`/`add`.
  - `TSoundIntArray::operator[]` goes through a pointer to the items
    (`addi rB,this,0x34` first); `if (x == -1) a = s; else a = f();`
    schedules the compare before the `mr`, where `a = s; if (x != -1)`
    does not.
  - The int arrays are `T2Vector<TINT, 12>` and the track array
    `T2Vector<ASoundTrack, 12>` (a track: play mode and history). Their
    copies at the unit's end are named from the compiled template
    (Size, IsEmpty, Begin, End, Clear, PushBack, Copy, `operator=`; all
    VERIFY except `PushBack<ASoundTrack>`, which no written function calls
    yet). `T2Vector()` now sets the count in its initialiser list: in the
    body, the count is stored after the items are built (ASoundVoice's and
    ASoundDefArray's constructors).
  - The iterators (index, vector) have their own copy constructor; without
    it Begin's result is not built in the variable and the calls get a
    `crclr`. The sample vector's copy (`operator=`), Begin and End are
    declared by label (fn_7F0421E8, fn_7F042228, fn_7F04223C: its template
    is unknown); its copy constructor is `T2GenericDynamicVector(alloc, 0,
    0, 0)` then `*this = other`.
  - An inline in the nested iterator that called the vector's in-class
    `operator[]` (`(*m_pVector)[i]`) was emitted out of line
    (`__vc__18ASoundSampleVectori`); indexing `m_poElements` directly
    inlines.

<!-- archive: L14798-L14829 -->
- `game/Unk7F037D6C`: the sound definition parser `fn_7F03BD28` matches
  (776 instructions). It walks the TRB file's binary properties
  (`include/toshi/PBProperties.h`, new, with OpenBarnyard's layout and
  names) and compares each key with `String8Compare` against the .sdata
  string pointers `lbl_80195748`... ("Sound", "category", "flags", "banks",
  "waves", "volumes", "pitches", "starts", "mindist", "priority", "volrand",
  "pitchrand", "playlisttype", "vardelays", "tracks", "weights",
  "trackloop", "loopstarts", "id"), where OpenBarnyard's LoadSoundBank looks
  each key up. The sample field at 0x14 is the "pitches" value
  (`m_fPitch`). `PushBack<ASoundTrack>` now VERIFIES too (the parser calls
  it).
  - `ASoundSample()` sets the volume range in its body (`m_fMinVolume =
    m_fMaxVolume = 0.0f`: the maximum is stored before the minimum, after
    the other members) and leaves the pitch range unset.
  - The category lookup is `it = Find(str); if (it != End())`;
    `IsValid(it)` shares End's stack slot with Insert's result.
  - Each float array loop takes `ASoundSample *pSamples =
    &pSound->m_oSamples[0];` before reading the value into a local, then
    stores `pSamples[n].m_fX = f`: the elements pointer is loaded first and
    the address add comes after the value. Writing the store directly
    computes the address first; reading the value first loads the
    pointer late.
  - The pairs ("volrand", "pitchrand") read the second value as
    `pArray->m_pValues[n + 1]`: through an inline `GetValue(n + 1)` the
    `n + 1` is CSE'd with the loop's `n++` and the offset is no longer
    strength-reduced (`lwzu r9,8(r11)` in the original). The parity test
    is `(n & 1) == 0` (`!(n & 1)` computes it with `xori`).
  - A failed bank load falls through to the bank name's destructor
    (`if (!pBank) pBank = LoadBank(...); if (pBank) {...}`); a `continue`
    duplicates the destructor. `LoadBank` takes the name through
    `*(const TString8 *)strBank` (the conversion whose test jumps to the
    empty string).

## game/Unk7F037D6C.cpp: the sound index list

<!-- archive: L19961-L19969 -->
- `TSoundIndexList::Push` (fn_7F0417F4) and `Clear` (fn_7F041524), template
  copies in the original, are written and verify. `Push` is
  `m_pAllocator->New<Node, TINT>(a_riIndex)` (the index is read before the
  allocation, as `New`'s by-value argument) and `InsertBefore(&m_oRoot)`;
  the node needed `Node(TINT)` and an empty `Node()` (the pool still
  default-constructs them, with no change in code). `Clear` tests
  `(pNode = m_oRoot.m_pNext) != &m_oRoot`: the `IsLinked()` inline makes a
  bool (`li r0,1` / `li r0,0` / `cmpwi`).

## Unk7F037D6C split into eleven files

<!-- archive: L20460-L20468 -->
- `Unk7F037D6C.cpp` was eleven source files: TUnk7F037D6C.cpp,
  TUnk7F03800C.cpp, TUnk7F038698.cpp, TUnk7F038B90.cpp, TUnk7F038C88.cpp,
  TUnk7F038DD8.cpp, TUnk7F038FAC.cpp, TUnk7F038FFC.cpp, TUnk8019570C.cpp
  (0x7F039648, the sound loader), TUnk80195710.cpp (0x7F039DC4, the music
  manager) and ASoundManager.cpp (0x7F03AE0C). The two data-only files at
  the end stay in ASoundManager's range. Seven link at first (TUnk8019570C
  later): TUnk7F037D6C,
  TUnk7F038698, TUnk7F038B90, TUnk7F038C88, TUnk7F038DD8, TUnk7F038FAC and
  TUnk80195710.

<!-- archive: L20469-L20470 -->
- Not linked: TUnk7F03800C (`Unk7F038550`, 4 instructions),
  TUnk7F038FFC (`SetTransform`, 10) and ASoundManager (5 functions).

## game/ASoundManager (.rodata, partly)

<!-- archive: L20881-L20883 -->
- `.rodata` now starts at its own `"bad_alloc"` (0x80049AE8): blocks 0x80049A30
  ("data/Sound/SoundData.trb") and 0x80049A58 ("SOU: ", "SPE: ", "ERROR!! ")
  are two other source files that no ASoundManager function reads.

<!-- archive: L20884-L20887 -->
- The unit defines its `.sdata` 0x80195730-0x80195798 (singleton, file system,
  counter, "local", "Data/Sound/", and the 21 sound-definition key names; the
  keys after OnUpdate, the first five before the constructor) and no longer
  includes `TUnk7F20EFA4.h` (its `L""`). A 1.0f stand-in follows OnUpdate.

<!-- archive: L20888-L20893 -->
- Still open: after fn_7F03BD28 the original has many unreferenced constants
  (int-to-float doubles, 0/1.0 runs) of removed functions, and the
  "FMOD_ERR_NONE" ... "Unknown FMOD Error" strings (a removed error-name
  function) before the 255/10000/0.1 constants; "data/%s.ini" later. The unit
  needs its `.sdata` range and these before its data counts.

## game/ASoundManager: .rodata identical

<!-- archive: L21491-L21498 -->
- Thirteen `TSTRIPPED` stand-ins fill the constants of functions the original
  linker stripped (between Unk7F03CAC4/Unk7F03CBE8, before Unk7F03CE84,
  Unk7F03D688, Unk7F03D92C, Unk7F03DA64, Unk7F03DCB8, Unk7F03EB58 and
  Unk7F0404D4). One of them was an FMOD 3 error-name function: the 20
  "FMOD_ERR_..." enum names in FMOD_ERRORS order, then "Unknown FMOD Error";
  another returned "data/%s.ini". The grouping of the loose 0/1/2/3 floats
  into functions is a guess (any grouping without a repeated constant inside
  one function gives the same bytes).

