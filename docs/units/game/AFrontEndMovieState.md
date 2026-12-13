# Unit notes: `game/AFrontEndMovieState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L914-L934 -->
- `game/AFrontEndMovieState.cpp` (was `game/Unk7F0077A0.cpp`) is
  NonMatching: every function matches but OnUpdate, which is one
  instruction short (in case 0 the original sets up a new zero for two
  stores; GCC reuses the switch value, known to be 0 there; the source
  comment lists what was tried). Findings:
  - The six picture and movie names are one array of pointers in `.data`
    (`lbl_800B6F60`, 0x18 bytes): six separate pointers went to `.sdata`.
  - The constructor stores the input map after the pooled string is
    released: the map is a local first.
  - A virtual call's function and its `this` are loaded before the
    arguments are worked out, so `PlayMovie(name, 0, GetVolume(...))`
    loads the movie player's slot before the volume call.
  - `if (m_fTimer > 0.0f) break;` gives the original's `bgt`; the same
    test written as `if (m_fTimer <= 0.0f) { ... }` gives `cror; bns`.
  - AGameState's slot 6 is OpenBarnyard's ProcessCommand (the state
    controller passes each command of an input event, then the event):
    this class's override compares the command with 7.
  - The movie player (`lbl_80195830`, game/Unk7F051598.cpp) has
    OpenBarnyard's AMoviePlayer slots, with its vtable pointer at 0x20;
    PlayMovie takes a third, float argument (the volume from the sound
    manager's fn_7F03D688 for "InGame").

