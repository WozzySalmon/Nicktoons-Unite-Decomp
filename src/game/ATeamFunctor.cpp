// Unit 0x7F069724-0x7F069938: the search callback base and the phase filter.
#include <new>
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ACollisionObject.h"
#include "game/APhaseFunctor.h"

inline TBOOL APhaseFunctor::PreFilterSweptAABBPoly(const TVector4 &) { return TFALSE; }
inline TBOOL APhaseFunctor::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL APhaseFunctor::PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL APhaseFunctor::PreFilterAABBPoly(const TVector4 &) { return TFALSE; }
inline void APhaseFunctor::HitGroup(const TPString8 &) {}
inline APhaseFunctor::~APhaseFunctor() {}

APhaseFunctor::APhaseFunctor()
{
    m_iPhasedOut = 0;
}


static inline TINT GetCharPhase(TObject &a_rObject)
{
    ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
    return rChar.GetPhasedOut();
}

TBOOL APhaseFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    TObject &rObject = *a_pObject->m_pOwner;
    if (rObject.IsA(&ANTWorldEntity::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (!rEntity.IsVisible() || rObject.IsA(&APropPlatform::ms_oClass))
            return TTRUE;
        if (rObject.IsA(&ANTCharEntity::ms_oClass) && rEntity.IsDead())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL APhaseFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    TObject *pObject;
    if (a_pHit != TNULL && (pObject = a_pHit->m_pOwner, pObject->IsA(&ANTCharEntity::ms_oClass)) &&
        GetCharPhase(*pObject) == m_iPhasedOut)
        return TTRUE;
    return TFALSE;
}

const TCHAR *APhaseFunctor::UnkStripped() { return ""; }
const TCHAR *APhaseFunctor::UnkStrippedError()
{
    return "[ERROR] %s is to long, needs to be less then %d characters\n";
}
TFLOAT APhaseFunctor::UnkStrippedMinusOne() { return -1.0f; }
