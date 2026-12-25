# Comparing with the PS2 version

The PS2 version of the game (SLUS-21284) was built from the same source with SN's PS2 compiler
(GCC 2.95.3, build 1.36; `-O2 -G8 -ffast-math -fvtable-thunks`). It has no symbols and no extra names,
but it is a second compilation: when several versions of a function match on the
GameCube, the PS2 version can rule some out (unused code, shared variables, declaration order).
The platform code (rendering, vector maths, colours) differs.

1. `tools/ps2/setup.sh`: takes the program from your own disc image (in the repo's root, never
   committed), disassembles it and unpacks the compiler, all in `/root/tools/nicktoons_ps2` (`$NICK_PS2`).
2. Find the function in `unite/text.dis` there: by a string's address (`lui`/`addiu`), or by
   a rare constant in `.lit4` (reached from gp, 0x48B370).
3. `tools/ps2/pp.sh src/game/X.cpp /dev/shm/x.ii`: preprocesses with the headers changed for the PS2
   (`headers.patch`: add a class's PS2 differences there).
4. `tools/ps2/ps2cmp.py /dev/shm/x.ii FUNCTION START END` compares one function;
   `--variants FILE` compares thousands of versions (the file format of `tools/manyvar.py`, so the
   same file runs on both consoles).

Reading the PS2 code: a value loaded into the register that held its address
(`lbu v0,0(v0)`) is used in more than one block; within one block the compiler keeps the two apart.

## Example: the unused code in `ASmokeParticles::Render`

The original works something out for each particle that nothing uses, so both compilers threw
it away. The GameCube version alone fits 690 versions in several kinds (2026-12-24); no kind that was
tried is exact on the PS2.

Well supported:

- The particle's age (`m_oAges[i]`) was read before its frame (both versions: the order of the
  addresses set up before the loop).
- The frame, `m_oFrames[i]`, was compared with 1 by `==` or `!=` (GameCube: `cmpwi r0,1`; PS2:
  `li a1,1`, which rules out `< 2` and `> 1`).
- Between `iVertex = j * 4` and the frame's read stood something that split the block on the PS2 and
  left no instruction. An unsigned number turned into a float does that: the PS2 tests its sign bit
  with a branch. Without it 260 of 417 differ in place. No other cause was found.
- The frame was used again after the test's compare: the PS2's frame value is in v0 (without a second
  use: 13 differ).

Not known:

- Which unsigned number: `i` fits, but so does the batch's size (`(TUINT)iSize`).
- Where the frame was used again and how: in an arm of the test or after both; as a float from an
  unsigned value (a signed one: 12 differ) or in a test `< 0`. So the variable can be a `TUINT` or a
  `TINT` with a cast.
- The formula. 480 of 20,520 short versions are exact on both consoles, and 234 of 2,250 that
  use the frame only after the test (Astra, 2026-12-25). A turn by quarters is a plausible one,
  `fPhase = (uiFrame + fPhase) * 0.25f` with `fPhase = m_oAges[i] * 4.0f + i` and a minus sign for frame 1, but
  either way round of the minus matches, and nothing in the class or its siblings says why
  frame 1 would turn back.

By the `DEADCODE` rule (CLAUDE.md) none would be written. The owner decided to write in the turn by quarters,
marked as a guess (2026-12-25). It is exact on both consoles: 342 of 342 and 417 of 417 instructions.
