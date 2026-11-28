#ifndef GAME_AANIMATIONBREAKPOINTANIMATION_H
#define GAME_AANIMATIONBREAKPOINTANIMATION_H

#include "game/AAnimationBreakpoint.h"

// Plays an animation ("Animation") on the object, as in OpenBarnyard's
// Animation/AAnimationBreakpointAnimation.h (0x18 bytes). Unlike
// OpenBarnyard's, the only mode ("Mode") is "PlayAnimation": the model and
// bone names of the child mode are never read. Its destructor is implicit.
// The code is in src/game/AAnimationBreakpointAnimation.cpp.
class AAnimationBreakpointAnimation : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    typedef TINT MODE;
    enum {
        MODE_PLAY_ANIMATION // "PlayAnimation", the object itself
    };

    AAnimationBreakpointAnimation();

    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F025B48");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F025BE8");

    MODE m_eMode;              // 0x08
    TPString8 m_strModelName;  // 0x0C
    TPString8 m_strBoneName;   // 0x10
    TPString8 m_strAnimation;  // 0x14
};

#endif
