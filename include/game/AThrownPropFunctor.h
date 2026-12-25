#ifndef GAME_ATHROWNPROPFUNCTOR_H
#define GAME_ATHROWNPROPFUNCTOR_H

// Global vtables and copies of the inline functions, in game/APropInteractable.cpp
// and again in game/APropPickupable.cpp (#pragma implementation in both). The
// linker sent every reference to the first copy and left out the second
// destructor: game/APropPickupable.cpp defines ATHROWNPROPFUNCTOR_SECOND_COPY, so
// it compiles that one TSTRIPPED.
#pragma interface

#include "game/ACollisionFunctor.h"

#ifdef ATHROWNPROPFUNCTOR_SECOND_COPY
#define ATHROWNPROPFUNCTOR_COPY TSTRIPPED
#else
#define ATHROWNPROPFUNCTOR_COPY
#endif

// The small search callback the interactable props stack-allocate. Its vtable
// is _vt.18AThrownPropFunctor, written by game/APropInteractable.cpp, which also owns the
// functions in its slots; this class only replaces slots 5 and 7. The
// object keeps the searching prop at +4.
class ACarryableProp;

class AThrownPropFunctor : public ACollisionFunctor {
public:
    // TSTRIPPED: the implementation unit writes every inline member; the
    // original has no copy of the constructor.
    AThrownPropFunctor(ACarryableProp *a_pOwner) TSTRIPPED;

    // Inline (the stack copies end with only the vtable store).
    virtual ~AThrownPropFunctor() ATHROWNPROPFUNCTOR_COPY;
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);

    ACarryableProp *m_pOwner; // 0x4: the prop (APropInteractable or APropPickupable)
    ANTWorldEntity *m_pThrower;   // 0x8
    TINT m_iHitThrower;              // 0xC
};

inline AThrownPropFunctor::~AThrownPropFunctor()
{
}

inline AThrownPropFunctor::AThrownPropFunctor(ACarryableProp *a_pOwner)
    : m_pOwner(a_pOwner), m_pThrower(TNULL), m_iHitThrower(0)
{
}

#endif
