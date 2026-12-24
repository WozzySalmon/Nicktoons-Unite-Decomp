#ifndef GAME_AANIMATIONREQUEST_H
#define GAME_AANIMATIONREQUEST_H

#include "toshi/TPString8.h"

// What an animated object is told to play next (0x14 bytes, code in
// game/AAnimationRequest.cpp): a kind, a named animation (or a count) and a
// blend time. The constructor makes the empty request (kind 3). Its name is
// still unknown, so it keeps the address of its constructor.
class AAnimationRequest {
public:
    AAnimationRequest();
    // Request of kind a_iKind for a_iUnk4 (the animation), named a_rName.
    void Set(TINT a_iKind, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime);
    // Request of kind 2 with a_iUnkC.
    void SetBreakpoint(TINT a_iUnkC, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime);

    TINT m_iKind;       // 0x0
    TINT m_iUnk4;       // 0x4
    TPString8 m_oName;  // 0x8
    TINT m_iBreakpoint;       // 0xC: kind 2: the AAnimationBreakpoint to execute
    TFLOAT m_fTime;     // 0x10
};

#endif
