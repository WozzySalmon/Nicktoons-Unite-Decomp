#ifndef GAME_ACOLLISIONFUNCTOR_H
#define GAME_ACOLLISIONFUNCTOR_H

#include "game/ANTWorldEntity.h"

class TPString8;


// The base of the collision callbacks (OpenToshi's ACollisionFunctor): seven
// slots. The functions a callback doesn't override belong to
// game/ACollisionModelInstance.cpp and game/ACollisionFunctor.cpp; the base's
// own vtable isn't in the game.
class ACollisionFunctor {
public:
    // Slot 1 filters a polygon by its normal and corners (OpenToshi's
    // ACollisionFunctor::PreFilterSweptAABBPoly; the base returns 0).
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) __asm__("PreFilterSweptAABBPoly__12ATeamFunctorRC8TVector4PC8TVector4");
    // Slots 2 and 3 filter a polygon by its normal too (OpenToshi's
    // PreFilterSweptSpherePoly and PreFilterSpherePoly): AGndMotorComponent's
    // ground filter reads the normal's y in both.
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) __asm__("PreFilterSweptSpherePoly__12ATeamFunctorRC8TVector4");
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal) __asm__("PreFilterSpherePoly__12ATeamFunctorRC8TVector4");
    // Slot 4 tests a surface normal (ATeamFunctor::PreFilterAABBPoly returns TFALSE; the
    // ground search below and the AI network's probe override it).
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) __asm__("PreFilterAABBPoly__12ATeamFunctorRC8TVector4");
    // The base's slots 5 and 7 return TFALSE (AGroundSearchFunctorBase::HitNonSolidObject,
    // AGroundSearchFunctorBase::HitIgnorableObject; game/ACollisionFunctor.cpp): AAIMoveProbe's
    // vtables keep them.
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit) __asm__("HitNonSolidObject__24AGroundSearchFunctorBaseP16ACollisionObject");
    // Slot 6 is told the collision group hit (OpenToshi's HitGroup; the
    // base does nothing, AAIMoveProbe's step filters keep the name).
    virtual void HitGroup(const TPString8 &a_rName) __asm__("HitGroup__12ATeamFunctorRC9TPString8");
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity) __asm__("HitIgnorableObject__24AGroundSearchFunctorBaseP14ANTWorldEntity");
};

// A ground search callback (vtable _vt.24AGroundSearchFunctorBase, also in
// game/ACollisionModelInstance.cpp): slot 4 accepts the surfaces whose normal points
// up enough (AGroundSearchFunctorBase::PreFilterAABBPoly dots it with VEC_NEGY), slots 5 and 7
// return TFALSE. Its destructor (AGroundSearchFunctorBase::~AGroundSearchFunctorBase, slot 8) isn't
// declared: an asm name on a virtual destructor breaks the derived classes' destructors.
class AGroundSearchFunctor : public ACollisionFunctor {
public:
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) __asm__("PreFilterAABBPoly__24AGroundSearchFunctorBaseRC8TVector4");
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit) __asm__("HitNonSolidObject__24AGroundSearchFunctorBaseP16ACollisionObject");
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity) __asm__("HitIgnorableObject__24AGroundSearchFunctorBaseP14ANTWorldEntity");
};

#endif
