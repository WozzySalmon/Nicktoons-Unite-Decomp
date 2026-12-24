#ifndef GAME_TUNK7F1808E0BASE_H
#define GAME_TUNK7F1808E0BASE_H

#include "game/ANTWorldEntity.h"

class TPString8;


// The base of the collision callbacks (OpenToshi's ACollisionFunctor):
// seven slots. The functions a callback doesn't override belong to
// game/Unk7F067CF8.cpp and game/Unk7F069938.cpp and keep their addresses'
// names; the base's own vtable isn't in the game.
class TUnk7F1808E0Base {
public:
    // Slot 1 filters a polygon by its normal and corners (OpenToshi's
    // ACollisionFunctor::PreFilterSweptAABBPoly; the base returns 0).
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) __asm__("PreFilterSweptAABBPoly__18TUnk7F069724FilterRC8TVector4PC8TVector4");
    // Slots 2 and 3 filter a polygon by its normal too (OpenToshi's
    // PreFilterSweptSpherePoly and PreFilterSpherePoly): AGndMotorComponent's
    // ground filter reads the normal's y in both.
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) __asm__("PreFilterSweptSpherePoly__18TUnk7F069724FilterRC8TVector4");
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal) __asm__("PreFilterSpherePoly__18TUnk7F069724FilterRC8TVector4");
    // Slot 4 tests a surface normal (fn_7F0698F8 returns TFALSE; the
    // ground search below and the AI network's probe override it).
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) __asm__("PreFilterAABBPoly__18TUnk7F069724FilterRC8TVector4");
    // The base's slots 5 and 7 return TFALSE (fn_7F069938, fn_7F069940;
    // game/Unk7F069938.cpp): AAIMoveProbe's vtables keep them.
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit) __asm__("HitNonSolidObject__19TUnk8004FF50DeleterP16ACollisionObject");
    // Slot 6 is told the collision group hit (OpenToshi's HitGroup; the
    // base does nothing, AAIMoveProbe's step filters keep the name).
    virtual void HitGroup(const TPString8 &a_rName) __asm__("HitGroup__18TUnk7F069724FilterRC9TPString8");
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity) __asm__("HitIgnorableObject__19TUnk8004FF50DeleterP14ANTWorldEntity");
};

// A ground search callback (vtable lbl_8004FF50, also in
// game/Unk7F067CF8.cpp): slot 4 accepts the surfaces whose normal points
// up enough (fn_7F06997C dots it with VEC_NEGY), slots 5 and 7 return
// TFALSE. Its destructor (fn_7F069948, slot 8) isn't declared: an asm name
// on a virtual destructor breaks the derived classes' destructors.
class TUnk8004FF50 : public TUnk7F1808E0Base {
public:
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) __asm__("PreFilterAABBPoly__19TUnk8004FF50DeleterRC8TVector4");
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit) __asm__("HitNonSolidObject__19TUnk8004FF50DeleterP16ACollisionObject");
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity) __asm__("HitIgnorableObject__19TUnk8004FF50DeleterP14ANTWorldEntity");
};

#endif
