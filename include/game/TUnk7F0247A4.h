#ifndef GAME_TUNK7F0247A4_H
#define GAME_TUNK7F0247A4_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "toshi/T2DList.h"
#include "game/TUnk7F02496C.h"
#include "toshi/TRef.h"
#include "game/ANamedAnimationSet.h"
#include "game/TUnk7F022DFC.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator lbl_80197624;

class ANamedAnimationSet;
class TUnk7F022DFC;
class TUnk7F022F6C;
class TPString8;
class TAnimation;
class TSkeletonInstance;

// The events an animation update makes (OpenBarnyard's
// AToshiAnimationInterface::AnimEventList): a count, then the events.
class TUnk7F022DFCList {
public:
    TUnk7F022DFCList() : m_iNumEvents(0) {}
    // Written (inline) at the end of game/AAnimatableObject.cpp: the
    // original calls it out of line.
    ~TUnk7F022DFCList();

    // Returns the next free event (a template copy in AApplication's unit).
    TUnk7F022DFC &Push() __asm__("fn_7F00620C");
    // The number of events (a template copy in AApplication's unit).
    TINT Size() __asm__("fn_7F006228");

    TINT m_iNumEvents;           // 0x0
    TUnk7F022DFC m_aEvents[20];  // 0x4
};

// The animations of an animated object (0x24 bytes), as in OpenBarnyard's
// AToshiAnimationInterface: the main and the overlay animations playing
// (lists of TUnk7F02496C), the named animation set and the skeleton
// instance. AAnimatableObject holds one at +0x18. The code is in
// game/Unk7F024610.cpp.
class TUnk7F0247A4 {
public:
    typedef T2DList<TUnk7F02496C> RefList;

    // The allocator isn't used.
    TUnk7F0247A4(T2Allocator *a_pAllocator = &lbl_80197624) __asm__("fn_7F0247A4");
    ~TUnk7F0247A4();

    void Update(TFLOAT a_fDeltaTime, TUnk7F022DFCList &a_rEvents) __asm__("fn_7F0248CC");
    // Plays the named animation (a_fWeight below 0: its own weight). Returns
    // its ref when one is made or it already plays; when main animations
    // play, the new one is queued after each of them instead (TNULL).
    TUnk7F02496C *PlayAnim(const TPString8 &a_rName, TFLOAT a_fWeight) __asm__("fn_7F02496C");
    // Finds the ref of the animation called a_rName in a_rList.
    TUnk7F02496C *Unk7F024B3C(RefList &a_rList, const TPString8 &a_rName) __asm__("fn_7F024B3C");
    // Returns the first main animation's ref, or TNULL.
    TUnk7F02496C *Unk7F024BC8() __asm__("fn_7F024BC8");
    // The sequence time of the ref's animation, 0 if it doesn't play.
    TFLOAT Unk7F024C08(TUnk7F02496C *a_pRef) __asm__("fn_7F024C08");
    // Blends the ref's animation out; TFALSE if it doesn't play.
    TBOOL Unk7F024C40(TUnk7F02496C *a_pRef) __asm__("fn_7F024C40");
    TBOOL Unk7F024C7C(TUnk7F02496C *a_pRef, TFLOAT a_fSpeed) __asm__("fn_7F024C7C");
    void UpdateAnimations(RefList &a_rList, TFLOAT a_fDeltaTime, TUnk7F022DFCList &a_rEvents) __asm__("fn_7F024CC0");
    void UpdateAnimation(TFLOAT a_fDeltaTime, TUnk7F02496C *a_pRef, TAnimation *a_pAnimation,
                         TUnk7F022DFCList &a_rEvents) __asm__("fn_7F024E60");
    // Sends the ref's end event.
    void Unk7F02504C(TFLOAT a_fDeltaTime, TUnk7F02496C *a_pRef, TUnk7F022DFCList &a_rEvents) __asm__("fn_7F02504C");
    void SetSkeletonInstance(TSkeletonInstance *a_pInstance) __asm__("fn_7F0250A4");
    TAnimation *GetAnimation(TUnk7F02496C *a_pRef) __asm__("fn_7F0250AC");
    // TTRUE if the ref's animation finishes blending out within the time
    // (or doesn't play).
    TBOOL IsAnimFinishing(TUnk7F02496C *a_pRef, TFLOAT a_fDeltaTime) __asm__("fn_7F0250E8");
    // TTRUE if the looped animation wraps around within the time.
    TBOOL IsAnimLoopEnding(TUnk7F02496C *a_pRef, TFLOAT a_fDeltaTime) __asm__("fn_7F02512C");
    TAnimation *PlayAnimImpl(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight, TUnk7F02496C *a_pRef) __asm__("fn_7F0251A4");
    TUnk7F02496C *CreateAnimationRef(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight) __asm__("fn_7F025278");
    TUnk7F02496C *CreateOverlayAnimationRef(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight) __asm__("fn_7F0252A0");
    TUnk7F02496C *CreateRef(RefList &a_rList, TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight) __asm__("fn_7F0252C8");
    // Sends the end event of every animation and removes them all.
    void KillAllAnimations(TUnk7F022DFCList &a_rEvents) __asm__("fn_7F025368");
    TBOOL IsAllStatic() __asm__("fn_7F02554C");
    // The duration of the ref's sequence, -1 if it doesn't play.
    TFLOAT GetAnimDuration(TUnk7F02496C *a_pRef) __asm__("fn_7F025684");
    TUnk7F02496C *Unk7F0256D4(const TPString8 &a_rName) __asm__("fn_7F0256D4");
    void Unk7F0257F0() __asm__("fn_7F0257F0");

    TRef<ANamedAnimationSet> GetNamedAnimationSet() const { return m_pNamedAnimationSet; }

    TUnk7F02496C *FindAnimationRef(const TPString8 &a_rName)
    {
        TUnk7F02496C *pRef = Unk7F024B3C(m_llAnimRefs, a_rName);
        if (pRef == TNULL)
            pRef = Unk7F024B3C(m_llOverlayAnimRefs, a_rName);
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
