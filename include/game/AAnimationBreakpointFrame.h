#ifndef GAME_AANIMATIONBREAKPOINTFRAME_H
#define GAME_AANIMATIONBREAKPOINTFRAME_H

#include "game/AAnimationBreakpoint.h"

// Holds a name ("Name", required) and does nothing when executed (0xC
// bytes). Not in OpenBarnyard; it is AAnimationBreakpointDebug with another
// property. Its destructor is implicit. The code is in
// src/game/AAnimationBreakpointFrame.cpp.
class AAnimationBreakpointFrame : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointFrame();

    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F0260F0");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F026138");

    TPString8 m_strName; // 0x8
};

#endif
