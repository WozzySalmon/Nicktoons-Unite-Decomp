#ifndef GAME_ABIKINIBOTTOMREBELBEHAVIOUR_H
#define GAME_ABIKINIBOTTOMREBELBEHAVIOUR_H

#include "game/AAIBehaviour.h"

// The behaviour of the Bikini Bottom rebels (0xE0 bytes, aligned to 16, all of
// it in AAIBehaviour). Its vtable (0x8005A3F8) overrides GetClass, the
// destructor, slot 14 and slot 33; tools/vtdiff.py against lbl_800977B0 gives
// the two other overrides. The code is in game/ABikiniBottomRebelBehaviour.cpp.
class ABikiniBottomRebelBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    ABikiniBottomRebelBehaviour();
    virtual ~ABikiniBottomRebelBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *ABikiniBottomRebelBehaviour::UnkStripped() { return ""; }

#endif
