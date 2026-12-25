// Unit 0x7F062D44-0x7F064A8C: the collision world (ACollisionManager2, the list of
// collision objects and its ray casts).
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TUtil.h"
#include "toshi/TModel.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionLibrary.h"
#include "game/ACollisionModel.h"
#include "game/ACollisionFunctor.h"


// A logging stub: it does nothing, but a function with `...` still saves the
// argument registers.
void DebugPrintf(const TCHAR *a_szFormat, ...);
TBOOL TMath_AABBVsAABB(const TVector4 &a_rStart, TVector4 *a_pBox, TVector4 *a_pMin, TVector4 *a_pMax,
                  TINT a_iUnk) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");
TBOOL CollideRay(ACollisionObject *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, TINT a_iUnk) __asm__("CollideRay__16ACollisionObjectRC8TVector4T1Rfi");
TBOOL CollideRay(ACollisionObject *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, void *a_pHits, TINT a_iType) __asm__("CollideRay__16ACollisionObjectRC8TVector4T1RfP17ACollisionHitListi");
TBOOL TMath_RayVsTriangle(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT **a_ppVertices,
                  TFLOAT *a_pfOut) __asm__("RayVsTriangle__5TMathRC8TVector4T1PCPC8TVector3Rf");

// The ray against a set of triangles: the nearest hit distance is stored.
TBOOL CollideRayWithTriangles(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  ACollisionHitBlockOwner *a_pHits, ACollisionFunctor *a_pFilter) __asm__("CollideRayWithTriangles__FRC8TVector4T0PfP21ACollisionTriangleSetP17ACollisionFunctor");

void TMath_TriangleUnscaledNormalCounterClockwise(TVector4 *a_pOut, void **a_ppVertices) __asm__("TriangleUnscaledNormalCounterClockwise__5TMathR8TVector4PCPC8TVector3");

// Defined at the end, in the original's order.
template <>
TINT TStack<ACollisionHitBlock *, 0x80>::Count() const;

ACollisionManager2::ACollisionManager2()
    : m_oList()
{
}

ACollisionManager2::~ACollisionManager2()
{
    ms_pSingleton = TNULL;
}

ACollisionObject *ACollisionManager2::CollideAABB(const TVector4 &a_rcCentre, const TVector4 *a_pHalfSize, ACollisionObject *a_pIgnored,
                                        ACollisionFunctor *a_pFilter, TINT a_iFlags, TINT a_iMask, TINT a_iMeshMask)
{
    TVector4 *pBox = (TVector4 *)a_pHalfSize;
    ACollisionObject *pObject;
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pNode = (ACollisionObject *)itNode.m_pNode;
            pObject = pNode;
            if (a_pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            TBOOL bHit;
            if (pObject->m_pList)
                bHit = pObject->m_pList->TestBox((TVector4 *)&a_rcCentre, pBox, a_iMeshMask, a_pFilter);
            else
                bHit = TMath_AABBVsAABB(a_rcCentre, pBox, &pObject->m_vCentre, &pObject->m_vHalfSize, 0);
            if (bHit) {
                TBOOL bMatch = (pNode->m_iFlags & a_iMask) != 0;
                if (bMatch || (a_pFilter && a_pFilter->HitNonSolidObject(pNode)))
                    return pNode;
            }
        }
    }
    if ((a_iFlags & 1) == 0) {
        TFLOAT *pfY = &pBox->y;
        TFLOAT *pfZ = &pBox->z;
        TFLOAT *pfMax = pfY;
        if (*pfY < *pfZ)
            pfMax = pfZ;
        TFLOAT *pfRadius = &pBox->x;
        if (*pfRadius < *pfMax)
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rcCentre, *pfRadius, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            TBOOL bHit;
            if (pObject->m_pList)
                bHit = pObject->m_pList->TestBox((TVector4 *)&a_rcCentre, pBox, a_iMeshMask, a_pFilter);
            else
                bHit = TMath_AABBVsAABB(a_rcCentre, pBox, &pObject->m_vCentre, &pObject->m_vHalfSize, 0);
            if (bHit) {
                TBOOL bMatch = (pObject->m_iFlags & a_iMask) != 0;
                if (bMatch || (a_pFilter && a_pFilter->HitNonSolidObject(pObject)))
                    return pObject;
            }
        }
    }
    return TNULL;
}

ACollisionObject *ACollisionManager2::CollideSweptAABB(const TVector4 &a_rStart, const TVector4 &a_rvFilter,
                                const TVector4 &a_rvDirection, TFLOAT *a_pfDelta,
                                TVector4 *a_pvOut, TFLOAT a_fDistance, TINT *a_piOut,
                                ACollisionObject *a_pIgnored, ACollisionFunctor *a_pFilter, TINT a_iFlags,
                                TINT a_iMask, TINT a_iMeshMask)
{
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    TFLOAT fBest = *a_pfDelta;
    if ((a_iFlags & 1) == 0) {
        TVector4 vBox = a_rvFilter;
        vBox.Add(vBox * fBest);
        TFLOAT *pfMax = &vBox.y;
        if (vBox.y < vBox.z)
            pfMax = &vBox.z;
        TFLOAT *pfRadius = &vBox.x;
        if (vBox.x < *pfMax)
            pfRadius = pfMax;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rStart, *pfRadius, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->CollideSweptBox(a_rStart, a_rvFilter, a_rvDirection, a_pfDelta, a_pvOut, a_fDistance,
                                         (TFLOAT *)a_piOut, a_iMeshMask, a_pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (a_pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->CollideSweptBox(a_rStart, a_rvFilter, a_rvDirection, a_pfDelta, a_pvOut, a_fDistance,
                                         (TFLOAT *)a_piOut, a_iMeshMask, a_pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideRay(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        const TFLOAT &a_rDistance, ACollisionHitList *a_pHits, ACollisionObject *a_pIgnored,
                                        ACollisionFunctor *a_pFilter, TINT a_iFlags, TINT a_iMask, TINT a_iMeshMask)
{
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    TFLOAT fBest = fInitial;
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fInitial * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&vCentre, fHalf, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *pfDistance = fInitial;
            if (pObject->CollideRay(a_rStart, a_rDirection, *pfDistance, a_pHits, a_iMeshMask)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask || (a_pFilter && a_pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pResults[i].m_pEntity->m_pCollision;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pResults[i].m_pEntity->m_pCollision;
                    if (fBest > 0.0f)
                        continue;
                    *pfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            *pfDistance = fInitial;
            if (a_pIgnored == pObject)
                continue;
            if (pObject->CollideRay(a_rStart, a_rDirection, *pfDistance, a_pHits, a_iMeshMask)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask || (a_pFilter && a_pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pObject;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pObject;
                    if (fBest <= 0.0f) {
                        *pfDistance = 0.0f;
                        return pResult;
                    }
                }
            }
        }
    }
    if (pResult)
        *pfDistance = fBest;
    return pResult;
}

TBOOL ACollisionManager2::CollideRayUp(const TFLOAT &a_rDistance, ACollisionObject *a_pIgnored, TVector4 *a_pStart,
                                TVector4 *a_pHit, TVector4 *a_pScaled)
{
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    if (fInitial <= 0.0f)
        return TFALSE;
    {
        AGroundTestHits oHits;
        ACollisionObject *pHit = ms_pSingleton->CollideRay(*a_pStart, TVector4::VEC_POSY, a_rDistance, (ACollisionHitList *)&oHits, a_pIgnored, TNULL,
                                         10, -0xB1, 0x27);
        if (pHit && (TUINT32)(pHit->m_iOwnerKind - 1) <= 1U && *pfDistance >= 0.0f) {
            ANTWorldEntity *pEntity = GetHitEntity(pHit);
            TBOOL bGround = pEntity->TestEntityBits(0x80);
            if (bGround) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                *a_pScaled = TVector4::VEC_NEGY;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    {
        AGroundTestHits oHits;
        ACollisionObject *pHit = ms_pSingleton->CollideRay(*a_pStart, TVector4::VEC_POSY, a_rDistance, (ACollisionHitList *)&oHits, a_pIgnored, TNULL,
                                         1, -0xB1, 0x27);
        if (pHit) {
            ACollisionHitList *pHits = (ACollisionHitList *)&oHits;
            ACollisionHitListIterator itBegin = pHits->Begin();
            ACollisionHitListIterator itEnd = pHits->End();
            if (itBegin != itEnd) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                TVector4 vNormal = GetHitNormal(itBegin.operator->());
                *a_pScaled = vNormal;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    return TFALSE;
}

ACollisionObject *ACollisionManager2::CollideRaySolidFast(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        TFLOAT &a_rDistance, ACollisionObject *a_pIgnored, ACollisionFunctor *a_pFilter,
                                        TINT a_iFlags, TINT a_iMask, TINT a_iMeshMask)
{
    if (a_rDistance <= 0.0f)
        return TNULL;
    TFLOAT fBest = a_rDistance;
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fBest * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&vCentre, fHalf, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            a_rDistance = fBest;
            if (pObject->CollideRay(a_rStart, a_rDirection, a_rDistance, a_iMeshMask)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pResults[i].m_pEntity->m_pCollision;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            a_rDistance = fBest;
            if (a_pIgnored == pObject)
                continue;
            if (pObject->CollideRay(a_rStart, a_rDirection, a_rDistance, a_iMeshMask)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideSweptSphere(const TVector4 &a_rStart, TFLOAT a_fRadius, TFLOAT a_fExtra, void *a_pUnk,
                                        TFLOAT *a_pfDistance, void *a_pUnk2, void *a_pUnk3, ACollisionFunctor *a_pFilter,
                                        ACollisionObject *a_pIgnored, TINT a_iMask, TINT a_iFlags, TINT a_iType)
{
    ACollisionObject *pResult = TNULL;
    TFLOAT fBest = *a_pfDistance;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rStart, fBest + (a_fRadius + a_fRadius),
            &uiCount, TNULL, 0, 0x1F4, 0);
    if ((a_iFlags & 1) == 0) {
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (pObject->CollideSweptSphere(a_rStart, a_fRadius, *(const TVector4 *)a_pUnk, a_pfDistance,
                                            (TVector4 *)a_pUnk2, a_fExtra, (TFLOAT *)a_pUnk3, a_pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (a_pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (pObject->CollideSweptSphere(a_rStart, a_fRadius, *(const TVector4 *)a_pUnk, a_pfDistance,
                                            (TVector4 *)a_pUnk2, a_fExtra, (TFLOAT *)a_pUnk3, a_pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (a_pFilter) {
                    a_pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideSphere(TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk,
                                        ACollisionObject *a_pIgnored, ACollisionFunctor *a_pFilter, TINT a_iFlags, TINT a_iMask,
                                        TINT a_iMeshMask)
{
    TFLOAT fValue = *a_pfValue;
    if ((a_iFlags & 1) == 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(a_pQuery, a_pQuery->w, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (pObject->CollideSphere(*a_pQuery, a_pfValue, (TVector4 *)a_pUnk, a_iMeshMask, a_pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask)
                    return pObject;
                if (a_pFilter) {
                    if (a_pFilter->HitNonSolidObject(pObject))
                        return pObject;
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (a_pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (a_pFilter)
                bSkip = a_pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (pObject->CollideSphere(*a_pQuery, a_pfValue, (TVector4 *)a_pUnk, a_iMeshMask, a_pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask)
                    return pObject;
                if (a_pFilter) {
                    if (a_pFilter->HitNonSolidObject(pObject))
                        return pObject;
                }
            }
        }
    }
    return TNULL;
}

void ACollisionManager2::AddObject(ACollisionObject *a_pFilter)
{
    m_oList.PushBack(a_pFilter);
}

void ACollisionManager2::CollectInBox(ACollisionHitPool *a_pPool, ACollisionManager2BoxQuery *a_pQuery, TINT a_iMeshMask)
{
    TVector4 *pCentre = &a_pQuery->m_vCentre;
    TVector4 *pExtents = &a_pQuery->m_vExtents;
    ACollisionObject *pObject;
    if (!(a_pQuery->m_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            pObject = (ACollisionObject *)itNode.m_pNode;
            if (a_pQuery->m_pIgnored == pObject)
                continue;
            TINT iMask = a_pQuery->m_iMask;
            TBOOL bMask = (pObject->m_iFlags & iMask) != 0;
            if (!bMask)
                continue;
            ACollisionHitBlockOwner *pEntry = a_pPool->NewOwner(pObject);
            if (!pEntry)
                break;
            pObject->CollideBox(*pCentre, *pExtents, pEntry, a_iMeshMask);
            if (pEntry->m_oBlocks.Count() <= 0)
                a_pPool->ReturnOwner(pEntry);
        }
    }
    if ((a_pQuery->m_iFlags & 1) == 0) {
        TFLOAT *pfY = &pExtents->y;
        TFLOAT *pfZ = &pExtents->z;
        TFLOAT *pfMax = pfY;
        if (*pfY < *pfZ)
            pfMax = pfZ;
        TFLOAT *pfRadius = &pExtents->x;
        if (*pfRadius < *pfMax)
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(pCentre, *pfRadius * 1.414f, &uiCount,
                                                                              a_pQuery->m_pCallback, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_pQuery->m_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_pQuery->m_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            pObject = pResults[i].m_pEntity->m_pCollision;
            if (a_pQuery->m_pIgnored == pObject || pObject == TNULL)
                continue;
            TINT iMask = a_pQuery->m_iMask;
            TBOOL bMask = (pObject->m_iFlags & iMask) != 0;
            if (!bMask)
                continue;
            ACollisionHitBlockOwner *pEntry = a_pPool->NewOwner(pObject);
            if (!pEntry)
                break;
            pObject->CollideBox(*pCentre, *pExtents, pEntry, a_iMeshMask);
            if (pEntry->m_oBlocks.Count() <= 0)
                a_pPool->ReturnOwner(pEntry);
        }
    }
}

ACollisionObjectList::Iterator ACollisionObjectList::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

ACollisionObjectList::Iterator ACollisionObjectList::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

ACollisionHitBegin::ACollisionHitBegin(ACollisionHitArray *a_pList)
    : m_iUnk0(0), m_pUnk4(a_pList)
{
}

ACollisionHitEnd::ACollisionHitEnd(ACollisionHitArray *a_pList)
    : m_iUnk0(a_pList->m_iCount), m_pUnk4(a_pList)
{
}

void ACollisionObjectList::PushBack(ACollisionObject *a_pItem)
{
    a_pItem->m_oNode.InsertBefore(&m_oRoot);
}

template <>
TINT TStack<ACollisionHitBlock *, 0x80>::Count() const
{
    return m_iTop + 1;
}

void DebugPrintf(const TCHAR *a_szFormat, ...)
{
}

// The original's last constants, 0.0f and -1.0f, belong to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT ACollisionManager2_Stripped(TBOOL a_bFlag) { return a_bFlag ? 0.0f : -1.0f; }
