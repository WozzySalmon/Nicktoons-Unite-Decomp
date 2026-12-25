#ifndef GAME_APHASEFUNCTOR_H
#define GAME_APHASEFUNCTOR_H

#include "game/ACollisionFunctor.h"

// Counts the characters in one phase state (ANTCharEntity::GetPhasedOut) as hit (APhaseFunctor::APhaseFunctor
// builds it, APhaseFunctor::~APhaseFunctor deletes it). The base's slots it doesn't override
// (the trivial ones the ground search below shares, _vt.24AGroundSearchFunctorBase) are
// emitted here with the filter's vtable (_vt.13APhaseFunctor), as inline members of
// the class that emits it; the base class's own vtable isn't in the game.
class APhaseFunctor : public ACollisionFunctor {
public:
    APhaseFunctor();
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual void HitGroup(const TPString8 &a_rName);
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual ~APhaseFunctor();

    // Stand-ins for inline members the original linker removed: an empty
    // string, the error text of a name that is too long and a -1.0f stay in
    // this unit's .rodata, before the vtable.
    static const TCHAR *UnkStripped() TSTRIPPED;
    static const TCHAR *UnkStrippedError() TSTRIPPED;
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    TINT m_iPhasedOut; // 0x4: the phase state that is hit (0 or 1)
};

#endif
