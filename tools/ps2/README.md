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

Example: [`docs/units/game/ASmokeParticles.md`](../../docs/units/game/ASmokeParticles.md).
