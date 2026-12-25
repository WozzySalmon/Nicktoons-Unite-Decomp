// Unit 0x7F069724-0x7F069938: the search callback base and the team filter.
#include <new>
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionFunctor.h"

// Accepts the collision objects of the characters of one team (ATeamFunctor::ATeamFunctor
// builds it, ATeamFunctor::~ATeamFunctor deletes it). The base's slots it doesn't override
// (the trivial ones the ground search below shares, _vt.24AGroundSearchFunctorBase) are
// emitted here with the filter's vtable (_vt.12ATeamFunctor), as inline members of
// the class that emits it; the base class's own vtable isn't in the game.
class ATeamFunctor : public ACollisionFunctor {
public:
    ATeamFunctor();
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual void HitGroup(const TPString8 &a_rName);
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity);
    virtual ~ATeamFunctor();

    // Stand-ins for inline members the original linker removed: an empty
    // string, the error text of a name that is too long and a -1.0f stay in
    // this unit's .rodata, before the vtable.
    static const TCHAR *UnkStripped() TSTRIPPED;
    static const TCHAR *UnkStrippedError() TSTRIPPED;
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    void *m_pTeam; // 0x4
};

inline TBOOL ATeamFunctor::PreFilterSweptAABBPoly(const TVector4 &, const TVector4 *) { return TFALSE; }
inline TBOOL ATeamFunctor::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL ATeamFunctor::PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL ATeamFunctor::PreFilterAABBPoly(const TVector4 &) { return TFALSE; }
inline void ATeamFunctor::HitGroup(const TPString8 &) {}
inline ATeamFunctor::~ATeamFunctor() {}

ATeamFunctor::ATeamFunctor()
{
    m_pTeam = TNULL;
}


static inline void *GetCharTeam(TObject &a_rObject)
{
    ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
    return rChar.GetPhasedOut();
}

// Takes the collision object (ACollisionObject) where the base's declaration has
// the entity: it reads the owner at 0x34.
TBOOL ATeamFunctor::HitIgnorableObject(ANTWorldEntity *a_pEntity)
{
    TObject &rObject = *((ACollisionObject *)a_pEntity)->m_pOwner;
    if (rObject.IsA(&ANTWorldEntity::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (!rEntity.IsVisible() || rObject.IsA(&APropPlatform::ms_oClass))
            return TTRUE;
        if (rObject.IsA(&ANTCharEntity::ms_oClass) && rEntity.IsDead())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ATeamFunctor::HitNonSolidObject(ACollisionObject *a_pHit)
{
    TObject *pObject;
    if (a_pHit != TNULL && (pObject = a_pHit->m_pOwner, pObject->IsA(&ANTCharEntity::ms_oClass)) &&
        GetCharTeam(*pObject) == m_pTeam)
        return TTRUE;
    return TFALSE;
}

const TCHAR *ATeamFunctor::UnkStripped() { return ""; }
const TCHAR *ATeamFunctor::UnkStrippedError()
{
    return "[ERROR] %s is to long, needs to be less then %d characters\n";
}
TFLOAT ATeamFunctor::UnkStrippedMinusOne() { return -1.0f; }
