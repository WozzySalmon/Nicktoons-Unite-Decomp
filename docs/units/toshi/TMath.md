# Unit notes: `toshi/TMath.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11782-L11798 -->
  - `toshi/TMath.cpp` (was `game/Unk7F28F5D8.cpp`, 0x7F28F5D8-0x7F292AE8): OpenToshi's TMath.cpp, all 35 functions written, NonMatching. 18 VERIFIED; `HermitePosition` (fn_7F28FEE8), the `TVector3` `SweptSphereVsTriangle` wrapper (fn_7F291E64) and the static initialiser (fn_7F292A20) have 0 differences but stay UNVERIFIED (`s_mHermite` `lbl_8012EDD0`, the wrapper's `s_aVertices` `lbl_8012ED50` and guard `lbl_801975D0` are unnamed). Declarations are in `include/toshi/TMath.h` with their `fn_` labels; no `symbols.txt` renames yet.
  - TMath now owns `.rodata` 0x800ADA50-0x800ADF30 (`lbl_800ADA44` split:
    its first 12 bytes are padding after TManagedPtr). The definitions are
    in address order (they were in OpenToshi's order) and 47
    `TMath_StrippedNN` stand-ins (each stores its constants through a
    pointer, in pool order) fill the slots of the stripped functions
    between them; `HermiteLength` names its step first
    (`const TFLOAT fStep = 0.1f;`) so 0.1f takes the first slot. The
    static constructor is `_GLOBAL_.I.RayVsCircle3D__5TMathRC8TVector3N21fRfT5`
    (scope:local). Still off: `SweptAABBVsAABB` (fn_7F291528) makes 1e-4
    before -1e-4 in the original although it tests -1e-4 first, and its
    constant loads are scheduled differently.
    - The game's versions differ from OpenToshi's: `RayVsTriangle`, `GetSweptSegmentTriangleEdgeDirs`, `TriangleUnscaledNormalCounterClockwise`, `SweptSegmentVsTriangle` and `SweptAABBVsTriangle` take `const TVector3 *const *` vertices; `SweptAABBVsTriangle` first tests the triangle's box with `SweptAABBVsAABB` (box grown by 0.01), tests the vertices with `RayVsAABB`, writes the hitting vertex to an optional `TVector4 *`, and keeps OpenToshi's never-read `s_fOneOverSqrt8` (`lbl_801975C8`, guard `lbl_801975CC`); `SweptSphereVsTriangle` has no "already touching" restore and only pushes back by `s_fPushBack` (`lbl_801975D4`, guard `lbl_801975D8`, built from the `.sdata` float 0.001f at `lbl_80196014`, a non-const file static).
    - The box tables (`lbl_800ADD30` corners, `lbl_800ADDB0` edges) are float arrays cast to `TVector4 *`: as `TVector4` arrays the static initialiser builds them.
    - Forms that matched: float tests as `!(a <= b)` / `!(a >= b)` where the original has `cror`; `TBOOL b = a > c; i = b * 2;` for the `mfcr` axis pick; locals declared at the top of `RayVsTriangle` for the stack order; `HermitePosition`'s powers as direct member stores and `s_mHermite * vPowers` through a file-local `operator*(const TMatrix44 &, const TVector4 &)` around `TMatrix44::TransformVector`; the wrapper's vertices through a new `TVector4::Set(const TVector3 &)` (w = 1.0f), each pointer stored right after its vertex.
    - Still differing: `LineVsLine2D` (14, registers only), `DistancePointToLineSq(TVector3)` (27, the line copy goes through a pointer), `DistanceAlongSegment` (+3), `IsPointInTriangle` (+2), `DistancePointToLineSq(TVector4)` (-1) and `SweptSegmentVsTriangle` (+1: everything else lines up) all keep a vector's address in a saved register that the original recomputes with `addi` each time; `GetSweptSegmentTriangleEdgeDirs` (22), `TriangleNormalCounterClockwise` (40), `TriangleUnscaledNormalCounterClockwise` (41, the original stores each component through a pointer and reloads), `SweptAABBVsAABB` (50, `iAxis * 4` CSE'd and r30/r31 swapped).
    - `SweptAABBVsTriangle` (fn_7F2905D0, 557 vs 553, 99.2%): every instruction matches the original except the early returns. The original's early exits (the facing test, the failed box test, and `fT <= 0.0f` in the corner and vertex loops) all branch to the one `mr r3, r17` before the epilogue; here CSE knows `bHit` (0 or 1) at each `return bHit;` and makes `li r3,0` / `li r3,1` blocks (4 more instructions). `return TTRUE`, taking `bHit`'s address and every ProDG version give the same; a `goto` to the end is rejected (it crosses `vecBackDir`'s and the arrays' initialisation). What matched the rest: `TMath::Min/Max(a, b, c)` (`!(a >= b) ? Min(a, c) : Min(b, c)`: the original compares c in both arms and cross-jumps the tail), the triangle box as `Add(vecMax, vecMin)` / `Substract(vecMax, vecMin)` in place, index loops over the corner and edge tables, `vecCorner`/`vecVertex` declared before their loops (their slots), `vecBackDir.Negate3(vecBackDir)` on the copy, the edge vectors declared before the loop and assigned (two copies each), and `!(fT <= -eps)` / `!(fT >= dist)` tests.
    - `SweptSphereVsTriangle` (fn_7F291F40, 696 vs 696, 94.7%): the code and the stack frame now line up; what differs is register allocation in the edge loop. The original recomputes `&oEdgePlane` (0x38) and the `vecEnd - vecDirection` temporary (0x48) with `addi` at each use (`Unk7F294944`'s `this` and third argument, `DistancePointToLineSq`'s first) and keeps the plane normal's address in r14, set in the edge loop's preheader; here GCSE puts both addresses in saved registers set before the vertex loop and the normal goes through the same register, which shifts the other registers. What matched the rest: one `TINT i` for both loops (the vertex loop's count-down and the edge index share r29), `TINT iNext = i + 1; if (i == 2) iNext = 0;`, the edge-plane distance written out twice as a new `TPlane::GetDistance` (the original works it out again after the `sqrt` call) with the circle centre as `vecCircleCenter.Set(a_rcCenter.AsVector3() - oEdgePlane.m_Normal * GetDistance)` (two `TVector3` temporaries), `-a_fRadius` in the loop test (GCSE copies the first `-a_fRadius` into f28), `vecOffset.Negate3(vecOffset)` and a named `vecPoint` in the vertex hit, `operator[]` for the 2D components (one saved base register per vector), the first line's two `TVector2`s named and the edge's two as temporaries in a `TBOOL bCross = LineVsLine2D(...)` statement (that frees 0xA8 for `vecHit`), and `!(fT < 0.0f) && !(fT >= a_rfDistance)`.
    - Not linked: besides the differing functions, `.rodata` (0x800ADA50-0x800ADF30) holds stripped functions' constants between the tables, and `.sdata` 0x80196014 is one label with seven unreferenced words after it.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20163-L20169 -->
- `TVector4::DotProduct3(a, b)` sweep (2026-12-07): replacing a direct
  `a.Unk7F299154(b)` with the inline wrapper, one call at a time, fixed
  toshi/TMath.cpp's fn_7F28F958 and fn_7F291C90, APlayerBehaviour.cpp's
  TUnk7F0B2034::Unk7F0B21B0 and Unk7F06FAC0.cpp's fn_7F0705A8, and brought
  AGorilla's Unk7F1A857C from 106 to 29 differing instructions. The wrapper
  changes whether GCC keeps the vector's address in a register or forms it
  again for the call.

## operator*= / operator/= sweep (+2520)

<!-- archive: L21690-L21696 -->
- `tools/trysub.py` rewrote `v.Multiply(f);` as `v *= f;` and `v.Divide(f);`
  as `v /= f;` in the 59 units with differing functions; 9 places kept.
  Matched: Unk7F0B6614 fn_7F0B856C (+1620), TUnk7F053E80::Unk7F054054
  (+900). Closer: TMath fn_7F290F14 (267 -> 19), AAIMoveProbe fn_7F1BC054
  (102 -> 45), AProjectileGhostFist Unk03, Unk7F0B6614 fn_7F0B7290,
  AFleabotBoss, Unk7F1DB3D8 fn_7F1DC20C, TUnk7F1DC898Beam::Unk7F1DD090.

