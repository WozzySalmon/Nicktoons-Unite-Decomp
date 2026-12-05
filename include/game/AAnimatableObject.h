#ifndef GAME_AANIMATABLEOBJECT_H
#define GAME_AANIMATABLEOBJECT_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F0247A4.h"
#include "game/TUnk7F02496C.h"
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

class TUnk7F021D50;

// An object that plays animations (0x54 bytes), as in OpenBarnyard's
// Animation/AAnimatableObject.h: a TObject in a T2DList and a T2SList, a
// value given to Create, its type, the animation interface (TUnk7F0247A4) and the model
// instance. The code is in src/game/AAnimatableObject.cpp.
class AAnimatableObject : public TObject,
                          public T2DList<AAnimatableObject>::Node,
                          public T2SList<AAnimatableObject>::Node {
    TDECLARE_CLASS();

public:
    AAnimatableObject();
    virtual ~AAnimatableObject();

    // Updates the animations and sends their events (breakpoints, then the
    // emitter). Returns TTRUE. (Not matched yet: the original keeps the
    // event list's address in a register.)
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0206E8");
    void UpdateAnimControllers(TFLOAT a_fDeltaTime);
    // Creates the object from a model name (its animation set is a new,
    // empty one called "default"). Returns whether it was created.
    // (Not matched yet: two loads in another order.)
    TBOOL Unk7F0207F8(const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk) __asm__("fn_7F0207F8");
    // Creates the object from a type (the model and its animation sets).
    TBOOL Unk7F020AA0(TUnk7F021D50 *a_pType, TINT a_iUnk10, TINT a_iUnk);
    // Whether the animation set has the named animation.
    TBOOL Unk7F020C54(const TPString8 &a_rcName) const;
    // Plays the named animation; returns it or TNULL.
    TUnk7F02496C *PlayAnimation(const TPString8 &a_rcName);
    TUnk7F02496C *Unk7F020D24(const TPString8 &a_rcName);
    // Blends the named animation out; TFALSE if it doesn't play.
    TBOOL Unk7F020DF4(const TPString8 &a_rcName);
    // Whether the named animation plays.
    TBOOL Unk7F020E64(const TPString8 &a_rcName);
    // Whether the named animation neither plays nor is queued.
    TBOOL Unk7F020ECC(const TPString8 &a_rcName);
    // The named animation's time (0 if it doesn't play) and duration (-1 if
    // the set doesn't have it).
    TFLOAT Unk7F020F20(const TPString8 &a_rcName);
    TFLOAT Unk7F020F98(const TPString8 &a_rcName);
    // Sets the speed of a named main animation; TFALSE if it doesn't play.
    TBOOL Unk7F021050(const TPString8 &a_rcName, TFLOAT a_fSpeed);
    // Stops every animation, sending their events.
    // (Not matched yet, as Update.)
    void KillAllAnimations() __asm__("fn_7F0210AC");
    // Passes a_iUnk on to the model's Unk7F05C010.
    void Unk7F021188(TINT a_iUnk);
    TFLOAT Unk7F024674() const __asm__("Unk7F024674__12TUnk7F02496C");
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
    TUnk7F021D50 *m_pType;        // 0x14
    TUnk7F0247A4 m_oUnk18;        // 0x18..0x3B

private:
    TRef<AModelInstance> m_refModelInstance; // 0x3C

public:
    TBOOL m_bCreated;                          // 0x40
    TGenericEmitter m_oEmitter44;              // 0x44..0x4F: AActor listens to this
    TRef<ANamedAnimationSet> m_refAnimationSet; // 0x50: the set Unk7F0207F8 makes
};

#endif
