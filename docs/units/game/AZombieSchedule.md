# Unit notes: `game/AZombieSchedule.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L4946-L4952 -->
- `game/AZombieSchedule.cpp` (was `game/Unk7F1A75F0.cpp`) has its real source but stays NonMatching: 16 of 17 functions verify (the rest UNVERIFIED on other units' data), but slot 16 (`Unk7F1C0EC0`, 261 vs 264 instructions, 159 differing) still differs.
  - `AZombieSchedule` (0x44 bytes, AAISchedule plus the random delay at 0x40) registers the eight `ZombieSchedule_*` schedules 0x7F–0x86 in the 8-record table at 0x8012C6D8. Its constructor allows schedules 1, 0, 0xD and 0xE to interrupt; slot 16 handles recoil (0x21), idle/attack (4), the navigator test (0), random delay (0xF), the 0x95–0x98 group, 0x26 and exorcism (0x98); slot 17 forwards most ids to the new slot 18 (`Unk7F1A7EB0`).
  - The shared headers already declare AAIBehaviour's slot 19 as `TVector4 (TFLOAT)` and slot 21 as `void *`, AAISchedule's 0x24 member as `void *`, and AAINavigator's `Unk7F1BD1FC(const TVector4 &, void *, TINT, TFLOAT)`; those declarations are used unchanged. Entity slot 19 is `Unk7F082814(TBOOL)`, so slot 16 passes `TTRUE`. Only `AZombieBase.h` needed new declarations (`Unk7F1A5BB0`, `Unk7F1A5FAC`, `m_iUnk328` at 0x328).
  - The globals are class-prefixed (`s_aAZombieScheduleWanderTasks` etc.) so SN's linker cannot bind them to same-named tables in other units; the existing label `s_aWanderTasks` at 0x8006C164 was one such clash. The first global now gives `_GLOBAL_.I/.D` their names, so those two symbols were renamed in `symbols.txt` as well.
  - Slot 16's source order follows the original's case-block order (0x95–0x97, 0x26, 0x21, 0x98, 0xF, 0, 4); this is what gives the matching switch tree and register allocation (this in r31, argument in r29). The remaining differences there are the vector subtraction/NormaliseXZ scheduling and case 4's second reload of the behaviour pointer; no source form tried (operator-, explicit Set, scalar subtraction, temporaries, pointer/reference locals, pThis aliases, all five ProDG versions) matched both blocks.
  - Slot 14 (`fn_7F1A7E64`) calls the parent slot with the shared one-argument declaration `Unk7F1C0B78(TINT)` and matches.
  - The pair tables are `extern const` so they are emitted before the strings; the last `-1.0f` in `.rodata` comes from a TSTRIPPED member. The `.rodata` range starts at the "bad_alloc" block at 0x80094570 and ends before the next unit's block at 0x80094828; this unit has no empty-string gap after "bad_alloc" and only one source file.

## AZombieSchedule (partial)

<!-- archive: L16407-L16407 -->
- Slot 16 (`Unk7F1C0EC0`) is 264 vs 264 with 9 differing. Behaviour fixes: id 0x21 turns the owner's motor toward the target (`m_pMotor->Unk25(dir)`, motor slot 25), not entity slot 19. Id 0xF only rolls the 2-5 delay and starts the task; it does not call `Unk7F1A5FAC(1)`. Id 4 tests `m_pUnk18->GetSchedule()` twice (the original recomputes it for the call). Id 0x98's `return 0` comes last.

<!-- archive: L16408-L16408 -->
- Left: id 0's probe point. The original keeps the address of the returned vector (stack 0x18) in r30 and loads `m_pUnk24` after the call. The probe point passed straight as the argument gets slot 0x8 and loads `m_pUnk24` first; a named local, a `const &` and an assignment are further off.

<!-- archive: L16409-L16410 -->
- `tools/permute.py` refused both this file and AProjectileCrockerPowerDrain.cpp ("the permuter can't take base.c").

## Near-miss pass (one or two functions a few instructions off), not matched

<!-- archive: L20610-L20614 -->
- `game/AZombieSchedule.cpp` `Unk7F1C0EC0` (9 off): case 0's returned
  vector goes to the stack slot at 0x18 (case 0x21's subtraction
  temporary) in the original and to 0x8 (case 0x21's `v`) here. A named
  local, a navigator local (as AEnemySchedule) and `v` at function scope
  don't fix it.

