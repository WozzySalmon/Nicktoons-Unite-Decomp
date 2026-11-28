#ifndef GAME_AANIMATIONBREAKPOINTDEBUG_H
#define GAME_AANIMATIONBREAKPOINTDEBUG_H

#include "game/AAnimationBreakpoint.h"

// Holds a message ("Message") and does nothing when executed, as in
// OpenBarnyard's Animation/AAnimationBreakpointDebug.h (0xC bytes). Its
// destructor is implicit. The code is in src/game/AAnimationBreakpointDebug.cpp.
class AAnimationBreakpointDebug : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointDebug();

    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F025E98");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F025EE0");

    TPString8 m_strMessage; // 0x8
};

#endif
