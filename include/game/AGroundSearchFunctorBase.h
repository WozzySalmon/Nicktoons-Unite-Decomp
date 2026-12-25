#ifndef GAME_AGROUNDSEARCHFUNCTORBASE_H
#define GAME_AGROUNDSEARCHFUNCTORBASE_H

// The ground search callback whose vtable is _vt.24AGroundSearchFunctorBase
// (game/ACollisionFunctor.cpp). The original's class has only inline virtual functions, so its unit
// (the only one with #pragma implementation) emits the vtable first and the functions
// after it, in declaration order. ANTCharEntity's CanGrow inlines the
// destructor (it stores the vtable again after the search). The header's AGroundSearchFunctor stands for the
// same class in the AI network and the character entity (its vtable has no
// destructor slot there), so this one has a name of its own.
#pragma interface

#include "game/ACollisionFunctor.h"

class AGroundSearchFunctorBase : public ACollisionFunctor {
public:
    virtual TBOOL HitNonSolidObject(ACollisionObject *);
    virtual TBOOL HitIgnorableObject(ACollisionObject *);
    virtual ~AGroundSearchFunctorBase();
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
};

inline TBOOL AGroundSearchFunctorBase::HitNonSolidObject(ACollisionObject *) { return TFALSE; }
inline TBOOL AGroundSearchFunctorBase::HitIgnorableObject(ACollisionObject *) { return TFALSE; }
inline AGroundSearchFunctorBase::~AGroundSearchFunctorBase() {}
inline TBOOL AGroundSearchFunctorBase::PreFilterAABBPoly(const TVector4 &a_rcNormal)
{
    return a_rcNormal.DotProduct3(TVector4::VEC_NEGY) >= 0.7f;
}

#endif
