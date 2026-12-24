// Unit 0x7F069724-0x7F069938: the search callback base and the team filter.
#include <new>
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ACollisionObject.h"
#include "game/TUnk7F1808E0Base.h"

// Accepts the collision objects of the characters of one team (fn_7F069724
// builds it, fn_7F069904 deletes it). The base's slots it doesn't override
// (the trivial ones the ground search below shares, lbl_8004FF50) are
// emitted here with the filter's vtable (lbl_8004FEF0), as inline members of
// the class that emits it; the base class's own vtable isn't in the game.
class TUnk7F069724Filter : public TUnk7F1808E0Base {
public:
    TUnk7F069724Filter() __asm__("fn_7F069724");
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual void HitGroup(const TPString8 &a_rName);
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity);
    virtual ~TUnk7F069724Filter();

    // Stand-ins for inline members the original linker removed: an empty
    // string, the error text of a name that is too long and a -1.0f stay in
    // this unit's .rodata, before the vtable.
    static const TCHAR *UnkStripped() TSTRIPPED;
    static const TCHAR *UnkStrippedError() TSTRIPPED;
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    void *m_pTeam; // 0x4
};

inline TBOOL TUnk7F069724Filter::PreFilterSweptAABBPoly(const TVector4 &, const TVector4 *) { return TFALSE; }
inline TBOOL TUnk7F069724Filter::PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL TUnk7F069724Filter::PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
inline TBOOL TUnk7F069724Filter::PreFilterAABBPoly(const TVector4 &) { return TFALSE; }
inline void TUnk7F069724Filter::HitGroup(const TPString8 &) {}
inline TUnk7F069724Filter::~TUnk7F069724Filter() {}

TUnk7F069724Filter::TUnk7F069724Filter()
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
TBOOL TUnk7F069724Filter::HitIgnorableObject(ANTWorldEntity *a_pEntity)
{
    TObject &rObject = *((ACollisionObject *)a_pEntity)->m_pUnk34;
    if (rObject.IsA(&ANTWorldEntity::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (!rEntity.IsVisible() || rObject.IsA(&APropPlatform::ms_oClass))
            return TTRUE;
        if (rObject.IsA(&ANTCharEntity::ms_oClass) && rEntity.IsDead())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F069724Filter::HitNonSolidObject(ACollisionObject *a_pHit)
{
    TObject *pObject;
    if (a_pHit != TNULL && (pObject = a_pHit->m_pUnk34, pObject->IsA(&ANTCharEntity::ms_oClass)) &&
        GetCharTeam(*pObject) == m_pTeam)
        return TTRUE;
    return TFALSE;
}

const TCHAR *TUnk7F069724Filter::UnkStripped() { return ""; }
const TCHAR *TUnk7F069724Filter::UnkStrippedError()
{
    return "[ERROR] %s is to long, needs to be less then %d characters\n";
}
TFLOAT TUnk7F069724Filter::UnkStrippedMinusOne() { return -1.0f; }
