#ifndef GAME_AANIMATABLEOBJECT_H
#define GAME_AANIMATABLEOBJECT_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F0247A4.h"
#include "game/TUnk7F02496C.h"
#include "toshi/T2DList.h"
// Not used here, but the units that include this header
// (AAnimationBreakpointAnimation's, AAnimationBreakpointFrame's) have
// TSkeleton.h's "[ERROR]" message, then TRenderName.h's "" (its copy of
// the message is merged), right after their "bad_alloc": the original's
// header includes both, in this order (an animated object has a skeleton
// and a model).
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"

// An object that plays animations (0x54 bytes), as in OpenBarnyard's
// Animation/AAnimatableObject.h. Only declared as far as other units need:
// its unit (game/Unk7F0204C4.cpp) is still the original's code.
class AAnimatableObject : public TObject, public T2DList<AAnimatableObject>::Node {
    TDECLARE_CLASS();

public:
    AAnimatableObject() __asm__("fn_7F0204E8");
    // Returns the playing animation, or TNULL; APropSeesaw reads its
    // duration and bone matrices (the old TBOOL declaration was wrong).
    TUnk7F02496C *PlayAnimation(const TPString8 &a_rcName) __asm__("fn_7F020D04");
    // Sets the animation's mode/visibility; APickupLife passes 0 and 1.
    TBOOL Unk7F020E64(const TPString8 &a_rcName) __asm__("fn_7F020E64");
    // Applies a speed/weight to the named animation (fn_7F021050 reads the
    // string pointer in r4 and the float in f1).
    void Unk7F021050(const TPString8 &a_rcName, TFLOAT a_fUnk) __asm__("fn_7F021050");
    TBOOL Unk7F020ECC(const TPString8 &a_rcName) __asm__("fn_7F020ECC");
    // Tests the visibility/flag named by a_rcName (slot 11 reads it).
    TBOOL Unk7F020C54(const TPString8 &a_rcName) const __asm__("fn_7F020C54");
    // Advances the named animations (AActorFlyingDutchmanShip's slot 11).
    void Unk7F0206E8(TFLOAT a_fDeltaTime) __asm__("fn_7F0206E8");
    // Passes a_iUnk on to the model's Unk7F05C010 (fn_7F021188).
    void Unk7F021188(TINT a_iUnk) __asm__("fn_7F021188");
    // Copies the model's animation state into the object at 0x18.
    TBOOL Unk7F020DF4(const TPString8 &a_rcName) __asm__("fn_7F020DF4");
    // Creates an animatable object from a named animation or a model name.
    TBOOL Unk7F020AA0(void *a_pFound, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F020AA0");
    TBOOL Unk7F0207F8(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0207F8");
    // Returns the start and the end of the named animation.
    TFLOAT Unk7F020F20(const TPString8 &a_rcName) __asm__("fn_7F020F20");
    TFLOAT Unk7F020F98(const TPString8 &a_rcName) __asm__("fn_7F020F98");
    void Unk7F0210AC() __asm__("fn_7F0210AC");
    TFLOAT Unk7F024674() const __asm__("fn_7F024674");
    AModelInstance *GetModelInstance() { return m_refModelInstance.Get(); }
    TRef<AModelInstance> GetModelRef() const { return m_refModelInstance; }
    T2DList<AAnimatableObject>::Node &GetListNode() { return *this; }
    static AAnimatableObject *FromListNode(T2DList<AAnimatableObject>::Node *a_pNode)
    {
        return a_pNode ? &static_cast<AAnimatableObject &>(*a_pNode) : TNULL;
    }

private:
    TUINT8 m_aUnk0C[0xC]; // 0xC..0x17

public:
    TUnk7F0247A4 m_oUnk18; // 0x18..0x3B

private:
    TRef<AModelInstance> m_refModelInstance; // 0x3C

public:
    TUINT8 m_aUnk40[0x4];         // 0x40..0x43
    TGenericEmitter m_oEmitter44; // 0x44..0x4F: AActor listens to this
    TUINT8 m_aUnk50[0x4];         // 0x50..0x53
};

#endif
