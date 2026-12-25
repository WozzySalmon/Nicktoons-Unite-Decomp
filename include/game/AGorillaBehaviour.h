#ifndef GAME_AGORILLABEHAVIOUR_H
#define GAME_AGORILLABEHAVIOUR_H

#include "game/AAIBehaviour.h"

// The behaviour of the gorillas (0xE0 bytes, aligned to 16, all of it in
// AAIBehaviour). Its vtable is _vt.17AGorillaBehaviour; tools/vtdiff.py
// against lbl_800977B0 gives the three overrides below (GetClass and the
// destructor are the other two differences). The code is in
// src/game/AGorillaBehaviour.cpp.
class AGorillaBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    AGorillaBehaviour();
    // Inline: the original writes this destructor after its static initialiser.
    virtual ~AGorillaBehaviour() {}

    virtual void SelectSchedule(); // slot 14
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AGorillaBehaviour::UnkStripped() { return ""; }

#endif
