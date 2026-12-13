# Unit notes: `game/AAINodeHash.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AAISteer split into AAINode, AAINodeHash, ANetworkEditState, AAISteer

<!-- archive: L21245-L21251 -->
- Four source files (`"bad_alloc"` blocks 549, 551, 553, 554). AAINode
  (0x7F1B4744-0x7F1B4D10: AAINode, AAILink's two methods and the
  `T2DynamicVector<AAILink *>` instances) links: its block holds only
  `"bad_alloc"` and `_vt.t15T2DynamicVector1ZP7AAILink` (named). Blocks 550
  and 552 (only `"bad_alloc"`) belong to files with no code: giving AAILink's
  methods their own piece with block 550 left the vector instances
  unwritten (nothing there uses them).

<!-- archive: L21258-L21259 -->
- AAINodeHash: no header strings; `fn_7F1B4F58` still differs (the original
  has a signed int-to-float constant at the end that ours lacks).

