#ifndef GAME_AANIMATABLEOBJECT_H
#define GAME_AANIMATABLEOBJECT_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/AToshiAnimationInterface.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/T2DList.h"
#include "toshi/T2SList.h"
// Not used here, but the units that include this header
// (AAnimationBreakpointAnimation's, AAnimationBreakpointFrame's) have
// TSkeleton.h's "[ERROR]" message, then TRenderName.h's "" (its copy of
// the message is merged), right after their "bad_alloc": the original's
// header includes both, in this order (an animated object has a skeleton
// and a model).
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"

class AAnimatableObjectType;

// An object that plays animations (0x54 bytes), as in OpenBarnyard's
// Animation/AAnimatableObject.h: a TObject in a T2DList and a T2SList, a
// value given to Create, its type, the animation interface (AToshiAnimationInterface) and the model
// instance. The code is in src/game/AAnimatableObject.cpp.
class AAnimatableObject : public TObject,
                          public T2DList<AAnimatableObject>::Node,
                          public T2SList<AAnimatableObject>::Node {
    TDECLARE_CLASS();

public:
    AAnimatableObject();
    virtual ~AAnimatableObject();

    // Updates the animations and sends their events (breakpoints, then the
    // emitter). Returns TTRUE.
    TBOOL Update(TFLOAT a_fDeltaTime);
    void UpdateAnimControllers(TFLOAT a_fDeltaTime);
    // Creates the object from a model name (its animation set is a new,
    // empty one called "default"). Returns whether it was created.
    // (Not matched yet: two loads in another order.)
    TBOOL CreateFromModel(const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk);
    // Creates the object from a type (the model and its animation sets).
    TBOOL CreateFromType(AAnimatableObjectType *a_pType, TINT a_iUnk10, TINT a_iUnk);
    // Whether the animation set has the named animation.
    TBOOL HasAnimation(const TPString8 &a_rcName) const;
    // Plays the named animation; returns it or TNULL.
    AToshiAnimationRef *PlayAnimation(const TPString8 &a_rcName);
    AToshiAnimationRef *TryPlayAnimation(const TPString8 &a_rcName);
    // Blends the named animation out; TFALSE if it doesn't play.
    TBOOL StopAnimation(const TPString8 &a_rcName);
    // Whether the named animation plays.
    TBOOL IsPlayingAnimation(const TPString8 &a_rcName);
    // Whether the named animation neither plays nor is queued.
    TBOOL IsAnimationDone(const TPString8 &a_rcName);
    // The named animation's time (0 if it doesn't play) and duration (-1 if
    // the set doesn't have it).
    TFLOAT GetAnimationTime(const TPString8 &a_rcName);
    TFLOAT GetAnimationDuration(const TPString8 &a_rcName);
    // Sets the speed of a named main animation; TFALSE if it doesn't play.
    TBOOL SetAnimationSpeed(const TPString8 &a_rcName, TFLOAT a_fSpeed);
    // Stops every animation, sending their events.
    void KillAllAnimations();
    // Passes a_iUnk on to the model's SetVisible.
    void SetVisible(TINT a_iUnk);
    // GCC 2.95 would write these out of line in AAnimatableObject.cpp (it
    // emits every inline member of a class whose vtable it writes); the
    // original has no copies.
#ifndef AANIMATABLEOBJECT_CPP
    AModelInstance *GetModelInstance() { return m_refModelInstance.Get(); }
    TRef<AModelInstance> GetModelRef() const { return m_refModelInstance; }
    T2DList<AAnimatableObject>::Node &GetListNode() { return *this; }
    static AAnimatableObject *FromListNode(T2DList<AAnimatableObject>::Node *a_pNode)
    {
        return a_pNode ? &static_cast<AAnimatableObject &>(*a_pNode) : TNULL;
    }
#endif

    TINT m_iUnk10;                // 0x10: given to Create
    AAnimatableObjectType *m_pType;        // 0x14
    AToshiAnimationInterface m_oAnimations;        // 0x18..0x3B

private:
    TRef<AModelInstance> m_refModelInstance; // 0x3C

public:
    TBOOL m_bCreated;                          // 0x40
    TGenericEmitter m_oEventEmitter;              // 0x44..0x4F: AActor listens to this
    TRef<ANamedAnimationSet> m_refAnimationSet; // 0x50: the set CreateFromModel makes
};

#endif
