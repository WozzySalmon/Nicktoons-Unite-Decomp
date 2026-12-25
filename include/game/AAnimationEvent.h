#ifndef GAME_AANIMATIONEVENT_H
#define GAME_AANIMATIONEVENT_H

#include "toshi/TPString8.h"

class AAnimationBreakpoint;

// One event of an animation update (0x14 bytes, code in
// game/AAnimationEvent.cpp): an animation started or ended, or one of its
// breakpoints was reached. AAnimatableObject hands the list of them to the
// listeners of its event emitter.
class AAnimationEvent {
public:
    enum
    {
        STARTED = 0,
        ENDED = 1,
        BREAKPOINT = 2,
        NONE = 3
    };

    AAnimationEvent();
    void Set(TINT a_iKind, TINT a_iOverlay, const TPString8 &a_rName, TFLOAT a_fTime);
    void SetBreakpoint(AAnimationBreakpoint *a_pBreakpoint, TINT a_iOverlay, const TPString8 &a_rName, TFLOAT a_fTime);

    TINT m_iKind;       // 0x0
    TINT m_iOverlay;    // 0x4: 1 for an overlay animation
    TPString8 m_strName;  // 0x8: the animation
    AAnimationBreakpoint *m_pBreakpoint; // 0xC: the breakpoint reached (kind BREAKPOINT)
    TFLOAT m_fTime;     // 0x10
};

#endif
