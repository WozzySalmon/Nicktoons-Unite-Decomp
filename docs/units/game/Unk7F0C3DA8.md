# Unit notes: `game/Unk7F0C3DA8.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F0C3DA8.cpp and game/Unk7F0C4D80.cpp (0x7F0C3DA8-0x7F0C5534, the enemy pool and the knock animations; not linked yet)

<!-- archive: L12725-L12725 -->
- The old unit was two source files, each with its own `"bad_alloc"` (rodata 0x8005D8B0 and 0x8005D948): the enemy pool `TUnk80195AE0` (0x7F0C3DA8-0x7F0C4D80, the singleton in `lbl_80195AE0`, now `_t10TSingleton1Z12TUnk80195AE0.ms_pSingleton`) and `TUnk7F0C4D80` (0x7F0C4D80-0x7F0C5534), the knock-back/knock-down animation controller an `AEnemy` keeps at 0x3F4, with the 14 `TPString8Static` names ("knock_down_back" ...) and the static initialiser (`.ctors`/`.dtors`). The third `"bad_alloc"` at 0x8005DBE0 begins `AEnemySchedule`'s data (its splits.txt `.rodata` start of 0x8005DF88 is too late).

<!-- archive: L12726-L12726 -->
- The pool derives from `TSingleton<TUnk80195AE0>` (its 4 empty-base bytes are the word at 0, its constructor stores the singleton before the vtable pointer and the list loops); `m_aoUnk04[27]` are the enemies waiting for each of the 27 types (`T2DList<TUnk7F0C4D4C>`, node = 0x10 bytes with the `AEnemy *` at 8 and a vtable pointer at 0xC), `m_aoUnkDC[27]` those out in the level. The `T2DList` instances (`IsEmpty`, `PopFront`, `DeleteAll`, `Begin`, `End`, `PushBack`, `PopBack`, `Size`, `Back`) are in this unit; their symbols were renamed to the mangled names so `-frepo` emits them (all 9 verify), as does the node destructor. `Unk7F0C4028`, `4768`, `4794`, `4894`, `48FC`, `49A8` verify.

<!-- archive: L12727-L12727 -->
- Differing: the constructor (the second `new TUnk7F0C8CD0` passes no argument in the original: r4 is left over from the first `TMalloc`), the destructor (register allocation; the items are deleted through the ANTCharEntity vptr), `Unk7F0C404C` (type switch matches; the new enemy's `m_uiUnk3D4 |= 0x80` is an indexed access with a zero index register in the original), `Unk7F0C4380` (spawn), `Unk7F0C4630`, `Unk7F0C4A30`, `Unk7F0C4AF8` and `Unk7F0C47C0` (BLOCKED(header): the original passes a value to slot 156, `AEnemy::Unk7F0BFB04`, which is declared without a parameter; queued in header_queue.jsonl).

<!-- archive: L12728-L12729 -->
- `TUnk7F0C4D80`: `Start` (the facing is flipped with `Negate3`), `Stop`, `IsDone`, `Play`, `GetEnded` and `Unk7F0C5258` verify, and the static initialiser has no differing instruction; `Find` verifies only with the true branch falling off the end (ProDG leaves r3 alone), `Update` is 2 instructions short (the original adds 0x10 to the owner before storing 0x280), `Select` has one `lwzx` with swapped operands. The sets it picks from (`lbl_80195AE4`, .data 0x800B8150) and the tables at 0x8005DAC0 are not owned by this unit yet.

## Small fixes from the one-instruction-longer list

<!-- archive: L18005-L18007 -->
- `TUnk80195AE0`'s constructor (game/Unk7F0C3DA8.cpp, `fn_7F0C3DA8`, now
  `__12TUnk80195AE0`) doesn't set `ms_pSingleton` itself: the
  `TSingleton` base constructor's store is the only one. VERIFIED.

## game/Unk7F0C3DA8, game/Unk7F1FD720 (.rodata counted)

<!-- archive: L21166-L21167 -->
- Unk7F0C3DA8: range, header strings, order; stand-ins for the unread
  "centreway" and -2.0f, -5.0f, 1.0f before the vtables.

