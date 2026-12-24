#ifndef GAME_ATOSHIANIMATIONREF_H
#define GAME_ATOSHIANIMATIONREF_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TSkeletonInstance;
class ANamedAnimation; // game/ANamedAnimation.h: the named animation

// A playing animation (0x28 bytes), as in OpenBarnyard's AToshiAnimationRef:
// a node of one of the two lists of AToshiAnimationInterface (the animation interface),
// the named animation it plays and the skeleton instance that plays it. The
// interface takes them from a pool of 0x200 (game/AToshiAnimationInterface.cpp).
class AToshiAnimationRef : public T2DList<AToshiAnimationRef>::Node {
public:
    AToshiAnimationRef();
    // Empty: the pool frees refs with delete (a null test, then TFree).
    ~AToshiAnimationRef() {}

    // Starts the ref on a_pAnimation, played by a_pSkeleton.
    void Create(ANamedAnimation *a_pAnimation, TSkeletonInstance *a_pSkeleton, TFLOAT a_fWeight);
    // The named animation's duration.
    TFLOAT GetDuration();
    // Sets the sequence time of the playing animation.
    void SetTime(TFLOAT a_fTime);
    // Sets the speed of the playing animation.
    void SetSpeed(TFLOAT a_fSpeed);
    // The sequence time of the playing animation (APropDoor uses it for the
    // open speed), 0 when it doesn't play.
    TFLOAT GetTime();
    // Sets the weight of the ref and blends the playing animation to it.
    void SetWeight(TFLOAT a_fWeight);

    TBOOL HasNamedAnimation() const { return m_pNamedAnimation != TNULL; }

    ANamedAnimation *m_pNamedAnimation;      // 0x08
    ANamedAnimation *m_pNextAnimation;       // 0x0C: played when this one ends
    TFLOAT m_fWeight;                     // 0x10: -1 at first; the next animation's weight
    TINT m_iStarted;                      // 0x14: the start event was sent
    TINT m_iBreakpoint;                   // 0x18: the next breakpoint
    TINT m_iLoopEnding;                   // 0x1C: the looped animation wraps in this update
    TINT m_iEnded;                        // 0x20
    TSkeletonInstance *m_pSkeleton;       // 0x24
};

#endif
