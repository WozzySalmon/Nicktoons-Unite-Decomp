// Unit 0x7F1B6EEC-0x7F1B73E4: the AI's small helpers (a yaw from a direction
// and back, two line-of-sight tests), AAIWaypoint and its global free list.
#include "game/AAIWaypoint.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
void Unk7F082C48(TVector4 *a_pOut, ANTWorldEntity *a_pEntity) __asm__("fn_7F082C48");

TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection) __asm__("fn_7F1B6EEC");
TVector4 &Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fAngle) __asm__("fn_7F1B6F5C");
TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius) __asm__("fn_7F1B6FD8");

TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection)
{
    TFLOAT fAngle = TMath::AngleBetweenXZ(TVector4::VEC_POSZ, a_rvDirection) * 57.295776f;
    if (!(fAngle >= 0.0f))
        fAngle += 360.0f;
    if (!(fAngle <= 360.0f))
        fAngle -= 360.0f;
    return fAngle;
}

TVector4 &Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fAngle)
{
    TFLOAT fRadians = a_fAngle * 0.017453294f;
    TFLOAT fSin = Unk7F312518(fRadians);
    TFLOAT fCos = Unk7F312390(fRadians);
    a_rvOut.Set(fSin, 0.0f, fCos, 1.0f);
    return a_rvOut;
}

// Stand-in for an inline function the original linker removed: only its
// 180.0f and 360.0f constants remain, after Unk7F1B6F5C's.
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle) TSTRIPPED;
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle)
{
    if (a_fAngle > 180.0f)
        a_fAngle -= 360.0f;
    return a_fAngle;
}

TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius)
{
    TVector4 vDir;
    TVector4 vTarget;
    Unk7F082C48(&vTarget, a_pTarget);
    vDir = TVector4(vTarget.x - a_rvPosition.x, vTarget.y - a_rvPosition.y, vTarget.z - a_rvPosition.z, vTarget.w);
    TFLOAT fDistance = vDir.Magnitude();
    vDir.Divide(fDistance);
    TUnk7F068444 *pHit;
    if (!(a_fRadius > 0.0f)) {
        pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(a_rvPosition, vDir, fDistance, a_pOwner->m_pUnk20, TNULL, 0,
                                                        -0xB1, 0x27);
    } else {
        TFLOAT fUnused;
        pHit = TUnk801958E8::ms_pSingleton->Unk7F0640D8(a_rvPosition, a_fRadius, 0.0f, &vDir, &fDistance, &vTarget,
                                                        &fUnused, TNULL, a_pOwner->m_pUnk20, -0xB1, 0, 0x27);
    }
    if (pHit == TNULL || pHit == a_pTarget->m_pUnk20)
        return TTRUE;
    return TFALSE;
}

TBOOL ANTWorldEntity::Unk7F1B713C(const TVector4 *a_pPosition)
{
    TVector4 vTarget;
    Unk7F082C48(&vTarget, this);
    TVector4 vDir = vTarget - *a_pPosition;
    TFLOAT fDistance = vDir.Magnitude();
    vDir.Divide(fDistance);
    return TUnk801958E8::ms_pSingleton->Unk7F063D0C(*a_pPosition, vDir, fDistance, m_pUnk20, TNULL, 0, -0xB1, 0x27) ==
           TNULL;
}

// Stand-in for another removed function: its -1.0f and 0.0f constants.
static TFLOAT UnkStrippedSign(TBOOL a_bNegative) TSTRIPPED;
static TFLOAT UnkStrippedSign(TBOOL a_bNegative)
{
    return a_bNegative ? -1.0f : 0.0f;
}

// The rest of the unit includes <new>: "bad_alloc" lands after the constants above.
#include <new>

AAIWaypoint::AAIWaypoint()
    : m_vPosition(TVector4::VEC_ZERO)
{
    m_fRadius = 0.0f;
    m_pNode = TNULL;
    for (TINT i = 0; i < 1; i++)
        (&m_uiFlags)[i] = 0;
}

AAIWaypoint::~AAIWaypoint()
{
}

AAIWaypoint *AAIWaypoint::GetFreeWaypoint()
{
    if (sm_FreeList.IsEmpty()) {
        for (TINT i = 0x40; i != 0; i--)
            sm_FreeList.PushBack(new AAIWaypoint);
    }
    return (AAIWaypoint *)sm_FreeList.PopBack();
}

AAIWaypointFreeList AAIWaypoint::sm_FreeList;

T2GenericDList::Node *T2GenericDList::PopBack()
{
    Node *pNode = m_oRoot.m_pPrev;
    pNode->Remove();
    return pNode;
}
