// Unit 0x7F069444-0x7F069724: the collision object's box tests (no data of its own).
#include <new>
#include "game/ACameraCollisionEdge.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionHitPool.h"
#include "game/ACollisionHitView.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"


void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

TBOOL ACollisionObject::CollideSweptSphere(const TVector4 &a_rStart, TFLOAT a_fRadius, const TVector4 &a_rDirection,
                                          TFLOAT *a_pfDistance, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                                          ACollisionFunctor *a_pFilter, TINT a_iMeshMask)
{
    TBOOL bResult;
    if (m_pList == TNULL) {
        TVector4 vHalf = m_vHalfSize;
        bResult = SweptSphereVsBox(a_rStart, a_fRadius, a_rDirection, a_pfDistance, a_pNormal, m_vCentre, vHalf);
    } else
        bResult = m_pList->CollideSweptSphere((TVector4 *)&a_rStart, a_fRadius, (TVector4 *)&a_rDirection, a_pfDistance,
                                              a_pNormal, a_fMaxStep, a_pfStep, a_iMeshMask, a_pFilter);
    return bResult;
}

TBOOL ACollisionObject::SphereIntersectsAABB(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf)
{
    TVector4 vDelta = a_rSphere - a_rCenter;
    TFLOAT fX = __builtin_fabsf(vDelta.x);
    TFLOAT fY = __builtin_fabsf(vDelta.y);
    TFLOAT fZ = __builtin_fabsf(vDelta.z);
    TFLOAT fDX = fX - a_rHalf.x;
    TFLOAT fDY = fY - a_rHalf.y;
    TFLOAT fDZ = fZ - a_rHalf.z;
    TFLOAT fRadius = a_rSphere.w;
    if (fX <= a_rHalf.x) {
        if (fY <= a_rHalf.y) {
            if (fZ <= a_rHalf.z)
                return TTRUE;
            return fDZ <= fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDY <= fRadius;
            return fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    } else {
        if (fY <= a_rHalf.y) {
            if (fZ <= a_rHalf.z)
                return fDX <= fRadius;
            return fDX * fDX + fDZ * fDZ <= fRadius * fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDX * fDX + fDY * fDY <= fRadius * fRadius;
            return fDX * fDX + fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    }
}

TBOOL ACollisionObject::CollideSphere(const TVector4 &a_rSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal, TINT a_iMeshMask,
                                      ACollisionFunctor *a_pFilter)
{
    TBOOL bResult;
    if (m_pList == TNULL)
        bResult = SphereIntersectsAABB(a_rSphere, m_vCentre, m_vHalfSize);
    else
        bResult = m_pList->CollideSphere((TVector4 *)&a_rSphere, a_pfDepth, a_pNormal, a_iMeshMask, a_pFilter);
    return bResult;
}

void ACollisionObject::CollideBox(const TVector4 &a_rCenter, const TVector4 &a_rHalf, ACollisionHitBlockOwner *a_pHits,
                                  TINT a_iMeshMask)
{
    if (m_pList != TNULL) {
        m_pList->CollideBox((TVector4 *)&a_rCenter, (TVector4 *)&a_rHalf, a_pHits, a_iMeshMask);
        return;
    }
    if (TMath::AABBVsAABB(a_rCenter, a_rHalf, m_vCentre, m_vHalfSize, TNULL)) {
        ACollisionHitBlock *pBlock = a_pHits->NewBlock(ACollisionHitBlock::TYPE_BOX);
        TVector4 *pCenter = pBlock->GetBox();
        *pCenter = m_vCentre;
        TVector4 *pHalf = pCenter + 1;
        *pHalf = m_vHalfSize;
    }
}

ANTWorldEntity *GetHitEntity(void *a_pResult)
{
    TObject &rObject = *((ACollisionObject *)a_pResult)->m_pOwner;
    return &static_cast<ANTWorldEntity &>(rObject);
}
ACollisionHitRecord *ACollisionHitList::Back()
{
    return &m_aHits[m_iCount - 1];
}
