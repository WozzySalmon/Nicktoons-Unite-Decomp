# Unit notes: `game/ASmokeParticles.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/ASmokeParticles.cpp (0x7F2247B0-0x7F226548): ASmokeParticles, "smoke_particles" (NonMatching)

<!-- archive: L14136-L14140 -->
- A third particle-system class on `APagedParticles` (0xC0 bytes, vtable
  `lbl_800A5C78`, 20 slots, `GetType` 10 like "splash_particles"). It adds
  two paged arrays: bytes at 0x70 (the sprite frame, 0-3) and floats at 0x80
  (the time into the frame). Built with `cflags_game_norepo`; its static
  initialiser sets up the byte pool and the float pool, in that order.

<!-- archive: L14141-L14144 -->
- The byte pool is `_t17TPagedArrayBlocks1ZUc.sm_oPool` (`.bss` 0x8017FE50,
  guard `.sbss` 0x80197C00): AApplication's `fn_7F21EAB0` gives it blocks
  of 0x20 bytes, and the page shift and mask it stores (`lbl_80195E2C/30`)
  come from that size, so the elements are one byte (`lbzx`/`stbx` here).

<!-- archive: L14145-L14148 -->
- The real base headers now carry the slot signatures this class proves:
  slot 14 takes the frame time (`Unk14(TFLOAT)`), slots 16-18 are
  `IsType`, `Create` and `GetType`, `APagedParticles` has a word at 0x6C,
  and `GetFrameUVs` (verified in `Unk7F221854`).

<!-- archive: L14149-L14169 -->
- 10 of 13 verify (constructor, destructor, Reset, SetCount, the static
  initialiser, IsType, Create, GetType and the two `_GLOBAL_` functions;
  some only UNVERIFIED for unnamed targets). Still differing:
  - `Unk12` (slot 12, the random start): 22 registers, the `--m_uiRndCnt`
    of the second and later `GetFloatSigned`s goes into a new register in
    the original. The statement forms tried didn't change it.
  - `Unk14` (the update) matches since 2026-12-24, with a marked `DEADSTORE`
    (`fAge` starts at 0.0f).
  - `Unk15` (the quads), 76.6%: one vertex counter (`iVertex += 4`, the
    other three corners `iVertex + 1/2/3` in the body) gives the original's
    induction variables (corner 0's colour as an index, the others as byte
    offsets); the four corners declared first in the body (frame 0x8-0x47,
    `vFirst` at 0x48); `TVector2 vFirst = uv[iVertex];` (integer moves
    through r1); the UV lerps through `TVector2::Lerp(end, t)` (the inline
    two-argument form, so `&vFirst` is formed at the call); each position
    `m_pPositions[iVertexN].Add(vCornerN.AsVector3(), m_oPositions[i].AsVector3())`
    (the page table is read again for each corner); the batch size read
    into a local before `GetBatch`. Left: the original reads
    `m_oFrames[i]` and compares it with 1 right before `GetFrameUVs(..., 0, 0)`
    with nothing using the result. That is a conditional jump deleted by
    the last jump pass: after reload with sched2 on, `delete_computation`
    deletes only the jump (jump.c), so its compare stays. Identical
    `if`/`else` calls are not merged, and a dead store in a branch is
    removed before reload, so what the branch held is still unknown.

## game/ASmokeParticles (.rodata counted)

<!-- archive: L21238-L21242 -->
- `.rodata` 0x800A5B88-0x800A5D28 (`"bad_alloc"` block 745), header strings
  from `TRenderName.h` and `TTextureFactory.h`; `_vt.15ASmokeParticles` named
  at 0x800A5C78 (0xB0, split from a 0x124 label that ran into the next
  block).


## Unk15 (the quad writer): 4 of 342 off with unknown unused code

With these changes, and at least 24 instructions of *any* unused code hung on
the frame test, `Unk15` is 342/342 instructions with 4 differing (two hoisted
addresses in swapped stack slots). Without the unused code objdiff drops from
76% to 36%, so the source keeps its old shape.

- As the matched writers (`Unk7F2220F8`, `Unk7F2204E4`): `TUINT16
  uiVerticesLeft`, `AParticleQuadBatch::GetQuadVertices`, a separate `iMin`,
  `for (TINT j = 0; j < iSize; j++) { TINT iVertex = j * 4; ...` with no outer
  `if`, `pBatch->SetColour(iVertex, m_oColours[i])`.
- Every `pBatch->m_pUVs[k]` through an inline `TVector2 &GetUV(TINT)` (the
  original adds base + index, `add r3,r5,r26`).
- The lone `cmpwi m_oFrames[i], 1` before `GetFrameUVs(..., 0, 0)`: branches
  that only set a variable nothing reads. `uiNext = m_oFrames[i]; if (uiNext
  == 1) uiNext = 0; else uiNext++;` leaves exactly that compare (flow deletes
  the assignments, jump2 the branches, nothing the compare).
- The original's loop had more unused code than that: loop.c left `1.0f` in
  the loop and `iVertex * 4` unreduced, which needs more than 292
  instructions in the loop (that form has 270). `this + 0x70` (m_oFrames)
  comes after `this + 0x40` (m_oAges) in the frame, as if m_oFrames[i] were
  read in several blocks. It doesn't use `j` (the loop is reversed). Tried:
  next-frame forms, frame switches, corner rotation, the call in both
  branches. Several forms could fit, so none is written (DEADCODE rule).
