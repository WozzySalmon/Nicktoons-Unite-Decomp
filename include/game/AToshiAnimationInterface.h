#ifndef GAME_ATOSHIANIMATIONINTERFACE_H
#define GAME_ATOSHIANIMATIONINTERFACE_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "toshi/T2DList.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/TRef.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimationRequest.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator g_oGlobalAllocator;

class ANamedAnimationSet;
class AAnimationRequest;
class ANamedAnimation;
class TPString8;
class TAnimation;
class TSkeletonInstance;

// The events an animation update makes (OpenBarnyard's
// AToshiAnimationInterface::AnimEventList): a count, then the events.
class AAnimationEventList {
public:
    AAnimationEventList() : m_iNumEvents(0) {}
    // Written (inline) at the end of game/AAnimatableObject.cpp: the
    // original calls it out of line.
    ~AAnimationEventList();

    // Returns the next free event (a template copy in AApplication's unit).
    AAnimationRequest &Push();
    // The number of events (a template copy in AApplication's unit).
    TINT Size();

    TINT m_iNumEvents;           // 0x0
    AAnimationRequest m_aEvents[20];  // 0x4
};

// The animations of an animated object (0x24 bytes), as in OpenBarnyard's
// AToshiAnimationInterface: the main and the overlay animations playing
// (lists of AToshiAnimationRef), the named animation set and the skeleton
// instance. AAnimatableObject holds one at +0x18. The code is in
// game/AToshiAnimationInterface.cpp.
class AToshiAnimationInterface {
public:
    typedef T2DList<AToshiAnimationRef> RefList;

    // The allocator isn't used.
    AToshiAnimationInterface(T2Allocator *a_pAllocator = &g_oGlobalAllocator);
    ~AToshiAnimationInterface();

    void Update(TFLOAT a_fDeltaTime, AAnimationEventList &a_rEvents);
    // Plays the named animation (a_fWeight below 0: its own weight). Returns
    // its ref when one is made or it already plays; when main animations
    // play, the new one is queued after each of them instead (TNULL).
    AToshiAnimationRef *PlayAnim(const TPString8 &a_rName, TFLOAT a_fWeight);
    // Finds the ref of the animation called a_rName in a_rList.
    AToshiAnimationRef *FindRef(RefList &a_rList, const TPString8 &a_rName);
    // Returns the first main animation's ref, or TNULL.
    AToshiAnimationRef *GetMainAnimation();
    // TTRUE while a main animation plays (AGorilla's fidgets test it).
    TBOOL HasMainAnim() { return GetMainAnimation() ? TTRUE : TFALSE; }
    // The sequence time of the ref's animation, 0 if it doesn't play.
    TFLOAT GetRefTime(AToshiAnimationRef *a_pRef);
    // Blends the ref's animation out; TFALSE if it doesn't play.
    TBOOL StopRef(AToshiAnimationRef *a_pRef);
    TBOOL SetRefSpeed(AToshiAnimationRef *a_pRef, TFLOAT a_fSpeed);
    void UpdateAnimations(RefList &a_rList, TFLOAT a_fDeltaTime, AAnimationEventList &a_rEvents);
    void UpdateAnimation(TFLOAT a_fDeltaTime, AToshiAnimationRef *a_pRef, TAnimation *a_pAnimation,
                         AAnimationEventList &a_rEvents);
    // Sends the ref's end event.
    void SendEndEvent(TFLOAT a_fDeltaTime, AToshiAnimationRef *a_pRef, AAnimationEventList &a_rEvents);
    void SetSkeletonInstance(TSkeletonInstance *a_pInstance);
    TAnimation *GetAnimation(AToshiAnimationRef *a_pRef);
    // TTRUE if the ref's animation finishes blending out within the time
    // (or doesn't play).
    TBOOL IsAnimFinishing(AToshiAnimationRef *a_pRef, TFLOAT a_fDeltaTime);
    // TTRUE if the looped animation wraps around within the time.
    TBOOL IsAnimLoopEnding(AToshiAnimationRef *a_pRef, TFLOAT a_fDeltaTime);
    TAnimation *PlayAnimImpl(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight, AToshiAnimationRef *a_pRef);
    AToshiAnimationRef *CreateAnimationRef(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight);
    AToshiAnimationRef *CreateOverlayAnimationRef(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight);
    AToshiAnimationRef *CreateRef(RefList &a_rList, ANamedAnimation *a_pAnimation, TFLOAT a_fWeight);
    // Sends the end event of every animation and removes them all.
    void KillAllAnimations(AAnimationEventList &a_rEvents);
    TBOOL IsAllStatic();
    // The duration of the ref's sequence, -1 if it doesn't play.
    TFLOAT GetAnimDuration(AToshiAnimationRef *a_pRef);
    AToshiAnimationRef *FindQueued(const TPString8 &a_rName);
    void Unk7F0257F0();

    TRef<ANamedAnimationSet> GetNamedAnimationSet() const { return m_pNamedAnimationSet; }

    AToshiAnimationRef *FindAnimationRef(const TPString8 &a_rName)
    {
        AToshiAnimationRef *pRef = FindRef(m_llAnimRefs, a_rName);
        if (pRef == TNULL)
            pRef = FindRef(m_llOverlayAnimRefs, a_rName);
        return pRef;
    }

    RefList m_llAnimRefs;                     // 0x00
    RefList m_llOverlayAnimRefs;              // 0x08
    // 0x10 (AAnimatableObject's 0x28). A TRef: callers copy it through
    // GetNamedAnimationSet (null stored before the pointer is read), and the
    // destructor's release is this member's own.
    TRef<ANamedAnimationSet> m_pNamedAnimationSet;
    TSkeletonInstance *m_pSkeletonInstance;   // 0x14
    TFLOAT m_fTime;                           // 0x18: since an animation last started or ended
    TINT m_iAllStatic;                        // 0x1C
    TINT m_iUnk20;                            // 0x20
};

#endif
