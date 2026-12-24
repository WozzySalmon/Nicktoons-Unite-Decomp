---
name: near-miss
description: Recipes and tools for a function that almost matches in fncmp (register numbers, stack slots, instruction order, loop hoisting, float branches, reused variables, permuter). Use when a decompiled function is a few instructions off.
---

# Fixing a function that almost matches

Moved from `CLAUDE.md`, "Decompiling a function", step 4 (Verify). The rules in
`CLAUDE.md` still apply, above all "No codegen hacks" and "No padding locals".

- For a function a few instructions off, try rewrites in parallel instead of
  one edit per run: wrap each candidate in `#if VARIANT == N` blocks and run
  `--variants 0..N` (compiles with `-DVARIANT=0` … `N`), or write whole
  candidate files and pass them to `--sweep` (SRC still names the unit).
  Results come back ranked best first, with the best one's diff.
- When only register numbers differ in a block of independent statements,
  try `tools/stmtswap.py SRC "FUNC_DEF_START(" MANGLED_NAME [TARGET]`: it
  moves each one-line statement to every other place in its run, compiles
  all of them in parallel and keeps the best, round after round (prints
  the result; `--apply` writes it). Read the result: a move can change
  what the code does.
- When a constant or address is hoisted out of a loop here but not in
  the original (or the reverse), run `tools/loopdump.sh SRC FUNC_REGEX`
  to see the loop pass's size test (see `docs/prodg_notes.md`).
- When two independent instructions are swapped, run
  `tools/schedrank.py SRC FUNC_SUBSTR UID_A UID_B` (UIDs from `--find
  REGEX` on the RTL): it prints the scheduler's own priorities and says
  which tie-break key orders them (see `docs/prodg_notes.md`). When the
  swapped pair sets up a call's arguments, also check the callee's
  return type (`void` or not changes which setup wins).
- When only the stack slots of spilled values differ (same
  instructions), run `tools/gcseorder.py SRC FUNC_SUBSTR [CANDS...]`:
  the slot order can follow GCSE's hash table, whose size comes from
  the insn count (see `docs/prodg_notes.md`).
- When instructions from the top of a loop body sit in the loop's test
  block here but not in the original (or the reverse), check
  `fncmp ... -- -fno-sched-interblock` and run `tools/scheddump.sh SRC
  FUNC_REGEX` to see the scheduler's regions (see `docs/prodg_notes.md`).
- When float branches differ: write the compare the natural way (`a < b`,
  `a > b`): the whole game was built with `-ffast-math`, which gives the
  original's `cror`/`bso` branches. `!(a >= b)` forms are left over from before
  that was known. `tools/fpbranches.py` lists near misses with a `bge`, `ble` or
  `bns` after `fcmpu`, which the original never has.
- When the original loads every value before a group of stores, try an
  existing inline setter instead of the field writes:
  `tools/trysub.py PATTERN REPLACEMENT FILES...` tries a regex rewrite at
  each place separately and keeps the ones that make a function better
  and none worse. `tools/sweep.py PATTERN REPLACEMENT` runs it in
  parallel over every unit with differing functions and then drops the
  files whose total differing instructions went up (engine inline
  forms such as `DotProduct3`, `*=` and `a * b` matched several
  functions this way). Add `--noreg` to both to score with the
  register-blind diff, so a rewrite that fixes the shape but renumbers
  registers is kept (`fncmp --all --noreg` prints those counts), and
  `--objdiff` to sweep.py to build the kept files and put back any whose
  objdiff score fell.
- **Check the classes before the code:** every list, pool, array, map and
  string the function touches should be the engine's real template (`TNodeList`,
  `T2ObjectPool`, `TKeyedArray`, ...), not a class of ours with the same fields.
  AEntityHash's constructor and queries looked impossible until then.
- **Which copy of a pointer the original reads through** says which variable is
  used last (docs/prodg/regs_loads_stores.md, "CSE reads through whichever copy
  of a pointer is used last"). A few swapped registers at the top of a function
  are often this.
- **A fresh zero or vtable load after a small `if`/`else`:** both branches end
  with the same stores. Write them in both.
- **`mulli` in a loop, or constants moved out of the wrong loop:** the counter
  isn't a plain variable (docs/prodg/inlines_calls_args.md, `TLoopIndex`). Test
  by reading one variable through `template <class T> inline T Val(const T &)`.
- A branch that lands on another instruction than the original's means different
  logic, not registers: `tools/branchscan.py UNIT FUNC` lists them.
- When the function itself resists, `tools/inlinemut.py UNIT FUNC` rewrites the
  inline functions it calls, and `tools/headermut.py` makes one change at a time
  to the shared headers.
- **Any near miss, first:** `tools/mutate.py UNIT FUNC [--save DIR]` (about 2 to
  60 seconds) tries real rewrites and pairs of them, and goes on from the best
  result. A big drop names the cause even without a match: `local X` often
  means an inline helper's parameter (AAIBehaviour's ClaimSlot), `scope X` an
  `else` or a separate `if ...; continue;` (ASSeqController), `share i` one
  counter for two loops. Write that real form; don't keep `vTmp` names.
- When mutate.py stops, `tools/evolve.py UNIT FUNC [SECONDS] [SEED] [--from
  FILE]` keeps a pool of versions and combines rewrites over many rounds
  (377 differing instructions to 5 in one minute, Unk7F21C73C 0x7F21E01C).
- When only saved registers (r14-r31) are swapped, `tools/regprio.py SRC
  FUNC` prints the allocator's ranking. Two rows close together that the
  original has the other way round mean one or two references more or fewer:
  look for code the compiler merges later (one body in two branches).
- When the original keeps two values in one register that this source
  gives two (two blocks' `pProperty`, two loops' `i`, a counter and a
  later loop's index), the source reused one variable:
  `tools/varmerge.py [--apply] FILES...` declares each name that several
  sibling blocks declare once at the top of the function and keeps the
  merges that make a function better and none worse (move the
  declaration to its first use afterwards). `--rename` tries sibling
  loops whose counters have different names; `--reuse` tries assigning
  a new value to a variable that is not used afterwards instead of
  declaring another (`x = x * k`, one `iSize` for two sizes);
  `--split` tries `TYPE x = a OP b;` as `TYPE x = a; x OP= b;`;
  `--dead` tries assigning to an earlier variable of the same type
  that is no longer used instead of declaring a new one;
  `--together` merges all of a function's repeated names at once
  (C-style declarations at the top, when one at a time is worse).
- To see which compiler pass is behind a near miss, run
  `tools/flagdiag.py [--unit UNIT] [--flags=F1,F2]` (after `ninja`): it
  compiles every unmatched function with each diagnostic flag
  (`-fno-cse-follow-jumps`, `-fno-sched-interblock`, `-g`, ...) and lists
  the ones a flag matches or brings closer (`--versions` does the same
  with each ProDG version). Diagnosis only: the flags break matched units.
- When a constant is loaded earlier than here, or into another register, run
  `tools/constlocals.py UNIT FUNC "DEF("`: it puts each constant in a local
  at each place before its use (kept only as a marked `CONSTLOCAL`).
- When the original skips a float register or keeps a value out of its usual
  one with nothing to show for it, run `tools/ghosts.py UNIT FUNC "DEF("`:
  it tries a cancelling pair (`x = -x; x = -x;`) after each statement and
  shows where an operation vanished late (docs/prodg/floats_math.md).
- For register or order differences that resist that, run decomp-permuter:
  `tools/permute.py run SRC MANGLED_NAME fn_7FXXXXXX [-s SECONDS]` (runs at
  `nice 19` using `permute_fast`'s COW fork-server; handles operators, `new`/`delete`,
  templates, local references, and constructor decls/temporaries; only
  fncmp's `VERIFIED` on its tries counts). To sweep multiple Group C
  near-misses automatically, use
  `tools/permute_batch.py [--top N] [-s SECONDS] [-j THREADS] [--skip-existing]`.
  Permuter matches are often hacks (`do { } while (0)`, dummy temporaries):
  use them as hints and write the natural C++ that gives the same code.
