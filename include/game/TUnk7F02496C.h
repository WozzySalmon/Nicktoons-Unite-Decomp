#ifndef GAME_TUNK7F02496C_H
#define GAME_TUNK7F02496C_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TSkeletonInstance;
class TUnk7F022F6C; // game/TUnk7F022F6C.h: the named animation

// A playing animation (0x28 bytes), as in OpenBarnyard's AToshiAnimationRef:
// a node of one of the two lists of TUnk7F0247A4 (the animation interface),
// the named animation it plays and the skeleton instance that plays it. The
// interface takes them from a pool of 0x200 (game/Unk7F024610.cpp).
class TUnk7F02496C : public T2DList<TUnk7F02496C>::Node {
public:
    TUnk7F02496C() __asm__("fn_7F024610");
    // Empty: the pool frees refs with delete (a null test, then TFree).
    ~TUnk7F02496C() {}

    // Starts the ref on a_pAnimation, played by a_pSkeleton.
    void Unk7F02464C(TUnk7F022F6C *a_pAnimation, TSkeletonInstance *a_pSkeleton, TFLOAT a_fWeight)
        __asm__("fn_7F02464C");
    // The named animation's duration.
    TFLOAT Unk7F024674() __asm__("fn_7F024674");
    // Sets the sequence time of the playing animation.
    void Unk7F024680(TFLOAT a_fTime) __asm__("fn_7F024680");
    // Sets the speed of the playing animation.
    void Unk7F0246C8(TFLOAT a_fSpeed) __asm__("fn_7F0246C8");
    // The sequence time of the playing animation (APropDoor uses it for the
    // open speed), 0 when it doesn't play.
    TFLOAT Unk7F02470C() __asm__("fn_7F02470C");
    // Sets the weight of the ref and blends the playing animation to it.
    void Unk7F024750(TFLOAT a_fWeight) __asm__("fn_7F024750");

    TBOOL HasNamedAnimation() const { return m_pNamedAnimation != TNULL; }

    TUnk7F022F6C *m_pNamedAnimation;      // 0x08
    TUnk7F022F6C *m_pNextAnimation;       // 0x0C: played when this one ends
    TFLOAT m_fWeight;                     // 0x10: -1 at first; the next animation's weight
    TINT m_iStarted;                      // 0x14: the start event was sent
    TINT m_iBreakpoint;                   // 0x18: the next breakpoint
    TINT m_iLoopEnding;                   // 0x1C: the looped animation wraps in this update
    TINT m_iEnded;                        // 0x20
    TSkeletonInstance *m_pSkeleton;       // 0x24
};

#endif
