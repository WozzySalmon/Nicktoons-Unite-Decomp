# Milestones

Hand-written entries for the dashboard's log (`tools/dashboard.py` adds the
automatic ones: each 10% of in-scope code matched, each 100 files linked).
One line per entry: `- YYYY-MM-DD: text`.

- 2026-11-26: Build set up: main.dol and vmtext.bin rebuild byte-identical from split objects.
- 2026-11-28: Unit swarm starts: free models write whole units, Claude reviews and lands.
- 2026-12-01: Unit swarm stops (free models retired or rate-limited); Claude finishes its jobs.
- 2026-12-04: The last generated class stub is replaced with real source.
- 2026-12-10: Function swarm: muse-ember-1.1 (free) on small functions, DeepSeek v4.1 Flash on leftovers.
- 2026-12-11: Work list, attempts log, model tests and this dashboard.
- 2026-12-19: Astra (Codex, gpt-6.3-astra) retries functions Claude passed up, one batch at a time; Claude reviews and lands.
- 2026-12-22: The game turns out to be compiled with debug info (`-g`): four long-stuck functions match, none break.
- 2026-12-24: AGUIDisplayContext, TSkeleton, TString and AAnimatableObject link: 9 functions of the game and the engine are left.
- 2026-12-24: Nearly every function has a name: 15,405 of the game's and engine's 15,646 (9,486 before).
- 2026-12-24: Two thirds of the class variables have a name: 6,238 of 9,377, plus 520 classes and 200 source files. The game's tuning tables each have their own class, and 608 globals (470 shared strings) have names.
- 2026-12-24: The engine is done: all 109 Toshi files link from source. Eight functions open since the first weeks match (tools/manyvar.py tries thousands of versions in seconds); 2 functions of the game are left.
- 2026-12-25: The PS2 version of the game becomes a second witness (tools/ps2). ASmokeParticles links with a marked guess for code nothing uses; one function is left, RenderWithSkin.
- 2026-12-25: Real names from another Blue Tongue game: The Polar Express (PC) prints the cutscene commands by name, and Unite uses the same ones (Spawn, Goto, WaitForEvent, PlayAnim...).
- 2026-12-25: The names are nearly complete: 1,600 more class variables, 330 classes, 430 globals and the C math library (newlib's libm). Left: 155 functions, 24 classes and 879 variables whose code doesn't show what they are.
- 2026-12-25: The game's own code in main.dol matches too: 26 C functions (start-up, disc error text, video set-up) that were counted as Nintendo's library.
- 2026-12-25: The game's data comes from the source too: 792 variables that were only declared now start with their values in the right file, and 18 more of the original's files are recovered, 17 of them without code.
- 2026-12-26: All 1,312 game texts get Blue Tongue's own names from `Data/Locale/enumMap.trb`, GX call arguments use Nintendo's enum names, and Bink and OPCODE structures get their libraries' own field names.
- 2026-12-26: `TVector4`, `TMatrix44`, `TPlane` and `TModelLOD` are 16-byte aligned, removing 392 made-up padding gaps; enemy tuning structs and model vertex counts are named from the disc data.
