// Unit 0x7F075134-0x7F076214 (was game/Unk7F075134.cpp): AEntityHash,
// the spatial hash of the world entities, as in OpenToshi (de Blob).

#pragma implementation "AEntityHashCallback.h"
#include <new>
#include "game/TUnk7F076068.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"


TDEFINE_CLASS(AEntityHash, TObject, 0x10000, 16);

AEntityHash::AEntityHash()
{
    // In declaration order: the scheduler moves the last integer store and
    // the last float store first, which gives the original's order.
    m_pManager = TNULL;
    m_fMaxX = 0.0f;
    m_fMaxY = 0.0f;
    m_iXDiv = 0;
    m_iYDiv = 0;
    m_fCellWidth = 0.0f;
    m_fCellHeight = 0.0f;
    m_fInvCellWidth = 0.0f;
    m_fInvCellHeight = 0.0f;
    m_fXOffset = 0.0f;
    m_fYOffset = 0.0f;
}

AEntityHash::~AEntityHash()
{
    // The cells', the root's and the free list's destructors do the work.
}

void AEntityHash::Unk7F0753E4(ANTWorldEntity *a_pEntity)
{
    AEntityHashRef *pRef = a_pEntity->m_pHashRefs;
    if (pRef != TNULL) {
        do {
            AEntityHashCell *pCell = pRef->m_pCell;
            AEntityHashRef *pCur = pRef;
            pRef->m_pCell = TNULL;
            pRef->m_pPrev->m_pNext = pRef->m_pNext;
            pRef->m_pNext->m_pPrev = pRef->m_pPrev;
            pRef->m_pNext = pRef;
            pRef->m_pPrev = pRef;
            pCell->m_iCount--;
            pRef = pRef->m_pNextRef;
            pCur->~AEntityHashRef();
            TUnk7F075044 &rFreeList = m_oFreeList;
            rFreeList.Unk7F0760DC(pCur);
        } while (pRef != TNULL);
    }
    a_pEntity->m_pHashRefs = TNULL;
}

AEntityHashRef *AEntityHash::Unk7F075498(ANTWorldEntity *a_pEntity, AEntityHashRef *a_pNextRef)
{
    TUnk7F075044 *pPool = &m_oFreeList;
    AEntityHashRef *pRef = static_cast<AEntityHashRef *>(pPool->Unk7F0760B4(0x14));
    if (pRef != TNULL)
        pRef = new (pRef) AEntityHashRef(a_pNextRef, a_pEntity);
    pRef->m_pNextRef = a_pNextRef;
    pRef->m_pEntity = a_pEntity;
    return pRef;
}

// A stripped function's 0.0 comes before Unk7F07550C's constants.
static TSTRIPPED TFLOAT AEntityHash_StrippedZero() { return 0.0f; }

TINT AEntityHash::Unk7F07550C(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue * m_fInvCellWidth;
    TFLOAT fResult;
    if (fValue >= 0.0f)
        fResult = fValue;
    else
        fResult = fValue - 1.0f;
    return (TINT)fResult;
}

TINT AEntityHash::Unk7F075550(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue * m_fInvCellHeight;
    TFLOAT fResult;
    if (fValue >= 0.0f)
        fResult = fValue;
    else
        fResult = fValue - 1.0f;
    return (TINT)fResult;
}

AEntityHashRef *AEntityHash::Unk7F075594(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    Unk7F0753E4(a_pEntity);

    TVector4 vPos = a_pEntity->m_vTranslation;

    TFLOAT fRadius = a_pEntity->m_fUnk80;
    TFLOAT fX0 = vPos.x - fRadius;
    TFLOAT fX1 = vPos.x + fRadius;
    TFLOAT fY0 = vPos.z - fRadius;
    TFLOAT fY1 = vPos.z + fRadius;
    fX0 += m_fXOffset;
    fX1 += m_fXOffset;
    fY0 += m_fYOffset;
    fY1 += m_fYOffset;
    TINT iX0 = Unk7F07550C(fX0);
    TINT iX1 = Unk7F07550C(fX1) + 1;
    TINT iY0 = Unk7F075550(fY0);
    TINT iY1 = Unk7F075550(fY1) + 1;
    AEntityHashRef *pFirst = TNULL;

    for (TINT iY = iY0; iY < iY1; iY++) {
        for (TINT iX = iX0; iX < iX1; iX++) {
            AEntityHashCell *pCell = &m_aCells[iX & 0x3F][iY & 0x3F];
            AEntityHashRef *pRef = Unk7F075498(a_pEntity, pFirst);
            if (pRef != TNULL) {
                pRef->m_pCell = pCell;
                pRef->m_pNext = (AEntityHashRef *)pCell;
                AEntityHashRef *pPrev = (AEntityHashRef *)pCell->m_pPrev;
                pRef->m_pPrev = pPrev;
                pPrev->m_pNext = pRef;
                pCell->m_pPrev = (AEntityHashRef *)pRef;
                pCell->m_iCount++;
                pFirst = pRef;
            }
        }
    }
    a_pEntity->m_pHashRefs = pFirst;
    return pFirst;
}

TBOOL AEntityHash::Unk7F075704(ANTWorldEntity *a_pEntity, const TVector3 &a_rcPosition, TFLOAT a_fRadius,
                                TINT a_iUnk, TUINT32 *a_pCount, TINT a_iMax)
{
    TBOOL bResult = TTRUE;
    TFLOAT fRadius = a_fRadius;
    if (ms_uiTimeStamp != a_pEntity->m_uiUnk94) {
        a_pEntity->m_uiUnk94 = ms_uiTimeStamp;

        TVector4 vPos;
        a_pEntity->Unk7F0840F0(vPos);
        TFLOAT fEntityRadius = a_pEntity->m_fUnk80;
        TFLOAT fDistSq;
        if (a_iUnk == 0) {
            vPos.x -= a_rcPosition.x;
            vPos.z -= a_rcPosition.z;
            fDistSq = vPos.x * vPos.x + vPos.z * vPos.z;
        } else {
            vPos.y -= a_rcPosition.y;
            vPos.x -= a_rcPosition.x;
            vPos.z -= a_rcPosition.z;
            fDistSq = vPos.x * vPos.x + vPos.y * vPos.y + vPos.z * vPos.z;
        }

        TFLOAT fReach = fRadius + fEntityRadius;
        if (fDistSq < fReach * fReach) {
            m_apResults[*a_pCount].m_fUnk04 = fReach * fReach - fEntityRadius * fEntityRadius;
            m_apResults[(*a_pCount)++].m_pEntity = a_pEntity;
            if ((TINT)*a_pCount == a_iMax)
                bResult = TFALSE;
        }
    }
    return bResult;
}

void AEntityHash::Unk7F07583C(const TVector4 *a_pPosition, TFLOAT a_fRadius, TUINT32 *a_pCount, TINT a_iUnk,
                              TINT a_iMax, AEntityHashCallback *a_pCallback)
{
    m_iQueryUse3D = a_iUnk;
    m_pQueryCount = a_pCount;
    m_iQueryMax = a_iMax;
    m_vQuery = *a_pPosition;
    m_fQueryRadius = a_fRadius;
    m_bQueryFull = TFALSE;

    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    T2SList<ANTWorldEntity>::Iterator it;
    for (it = pManager->m_oEntities.Begin(); it != pManager->m_oEntities.End(); it++) {
        // The callback's argument is the entity reached from the iterator
        // (its node is the entity at +0x1C); the query takes the iterator.
        ANTWorldEntity *pEntity = it;
        if (a_pCallback != TNULL && a_pCallback->Unk1(pEntity) == TFALSE)
            continue;
        if (Unk7F075704(it, m_vQuery.AsVector3(), m_fQueryRadius, m_iQueryUse3D, m_pQueryCount, m_iQueryMax) == TFALSE) {
            m_bQueryFull = TTRUE;
            return;
        }
    }
}

AEntityHashResult *AEntityHash::Unk7F07596C(ANTWorldEntity *a_pEntity, TUINT32 *a_pCount,
                                              AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax)
{
    // DUMMYLOCAL: every instruction matches with a compiled-out call of 11 or 12
    // words of arguments (`while (0) F(1, ..., 12);`) at the top of both loop
    // bodies: it reserves the original's 16 bytes at 0x8 (argument space: vPos
    // is still the frame's first variable) and ends CSE's path there, so the
    // body reads the iterator again (`mr r4,r0`). Unk7F075B94 needs the same
    // in its two loops. Nothing shows what the call was (no string is left in
    // .rodata), so it isn't written.
    TUINT32 uiStamp = Unk7F075EB0();
    *a_pCount = 0;

    TVector4 vPos = a_pEntity->m_vTranslation;
    TFLOAT fRadius = a_pEntity->m_fUnk80;
    a_pEntity->m_uiUnk94 = uiStamp;
    AEntityHashRef *pFirst = a_pEntity->m_pHashRefs;

    if (pFirst == TNULL || pFirst->m_pCell == &m_oRoot) {
        Unk7F07583C(&vPos, fRadius, a_pCount, a_iUnk, a_iMax, a_pCallback);
    } else {
        AEntityHashCell::Iterator it = m_oRoot.Begin();
        while (it != m_oRoot.End()) {
            ANTWorldEntity *pOther = it->m_pEntity;
            if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                if (Unk7F075704(pOther, vPos.AsVector3(), fRadius, a_iUnk, a_pCount, a_iMax) == TFALSE)
                    return m_apResults;
            }
            ++it;
        }

        while (pFirst != TNULL) {
            AEntityHashCell *pCell = pFirst->m_pCell;
            for (it = pCell->Begin(); it != pCell->End(); ++it) {
                ANTWorldEntity *pOther = it->m_pEntity;
                if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                    if (Unk7F075704(pOther, vPos.AsVector3(), fRadius, a_iUnk, a_pCount, a_iMax) == TFALSE)
                        return m_apResults;
                }
            }
            pFirst = pFirst->m_pNextRef;
        }
    }
    return m_apResults;
}

AEntityHashResult *AEntityHash::Unk7F075B94(const void *a_pKey, TUINT32 *a_pCount, TFLOAT a_fRadius,
                                            AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax, TINT a_iUnk2)
{
    // DUMMYLOCAL: matches like Unk7F07596C, with the same compiled-out call at
    // the top of both loop bodies, and an unused 16-byte local after the
    // iterator (the original's frame has 16 bytes there).
    Unk7F075EB0();
    *a_pCount = 0;
    const TVector4 &rcPosition = *(const TVector4 *)a_pKey;
    if (a_iUnk2 != 0) {
        Unk7F07583C(&rcPosition, a_fRadius, a_pCount, a_iUnk, a_iMax, a_pCallback);
    } else {
        AEntityHashCell::Iterator it = m_oRoot.Begin();
        while (it != m_oRoot.End()) {
            ANTWorldEntity *pOther = it->m_pEntity;
            if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                if (Unk7F075704(pOther, rcPosition.AsVector3(), a_fRadius, a_iUnk, a_pCount, a_iMax) == TFALSE)
                    return m_apResults;
            }
            ++it;
        }

        TFLOAT fX0 = rcPosition.x - a_fRadius;
        TFLOAT fX1 = rcPosition.x + a_fRadius;
        TFLOAT fY0 = rcPosition.z - a_fRadius;
        TFLOAT fY1 = rcPosition.z + a_fRadius;
        fX0 += m_fXOffset;
        fX1 += m_fXOffset;
        fY0 += m_fYOffset;
        fY1 += m_fYOffset;
        if (fX0 < -a_fRadius || fX1 < -a_fRadius || fY0 < -a_fRadius || fY1 < -a_fRadius) {
            *a_pCount = 0;
            return m_apResults;
        }

        TINT iX0 = Unk7F07550C(fX0);
        TINT iX1 = Unk7F07550C(fX1) + 1;
        TINT iY0 = Unk7F075550(fY0);
        TINT iY1 = Unk7F075550(fY1) + 1;
        for (TINT iY = iY0; iY < iY1; iY++) {
            for (TINT iX = iX0; iX < iX1; iX++) {
                AEntityHashCell *pCell = &m_aCells[iX & 0x3F][iY & 0x3F];
                for (it = pCell->Begin(); it != pCell->End(); ++it) {
                    ANTWorldEntity *pOther = it->m_pEntity;
                    if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                        if (Unk7F075704(pOther, rcPosition.AsVector3(), a_fRadius, a_iUnk, a_pCount, a_iMax) == TFALSE)
                            return m_apResults;
                    }
                }
            }
        }
    }
    return m_apResults;
}

AEntityHashRef::AEntityHashRef(AEntityHashRef *a_pNextRef, ANTWorldEntity *a_pEntity)
{
    m_pCell = TNULL;
    m_pEntity = a_pEntity;
    m_pNextRef = a_pNextRef;
    m_pNext = this;
    m_pPrev = this;
}

AEntityHashRef::~AEntityHashRef() {}

TUINT32 AEntityHash::Unk7F075EB0()
{
    TUINT32 uiOld = ms_uiTimeStamp++;
    if (uiOld > ms_uiTimeStamp) {
        ms_uiTimeStamp = 1;
        if (m_pManager != TNULL)
            m_pManager->Unk7F080B2C(0);
    }
    return ms_uiTimeStamp;
}

void AEntityHash::Unk7F075F0C(ANTEntityManager *a_pManager, TFLOAT a_fMinX, TFLOAT a_fMinY, TFLOAT a_fMaxX,
                               TFLOAT a_fMaxY, TINT a_iXDiv, TINT a_iYDiv)
{
    m_pManager = a_pManager;
    m_fMaxX = a_fMaxX;
    m_fMaxY = a_fMaxY;
    m_iXDiv = a_iXDiv;
    m_iYDiv = a_iYDiv;

    TFLOAT fCellWidth = (a_fMaxX - a_fMinX) / (TFLOAT)a_iXDiv;
    TFLOAT fCellHeight = (a_fMaxY - a_fMinY) / (TFLOAT)a_iYDiv;
    m_fCellWidth = fCellWidth;
    m_fInvCellWidth = 1.0f / fCellWidth;
    m_fCellHeight = fCellHeight;
    m_fInvCellHeight = 1.0f / fCellHeight;

    if (a_fMinX < 0.0f)
        m_fXOffset = -a_fMinX;
    if (a_fMinY < 0.0f)
        m_fYOffset = -a_fMinY;
}

void *TUnk7F075044::Unk7F0760B4(TINT a_iUnk) { return Unk7F29A584(); }

TINT TUnk7F075044::Unk7F0760D4() { return 0; }

void TUnk7F075044::Unk7F0760DC(AEntityHashRef *a_pRef) { Unk7F29A598(a_pRef); }

TBOOL TUnk7F075044::Unk7F0760FC() { return m_pUnk4 != 0; }

void *TUnk7F075044::Unk7F076114()
{
    TBOOL bUnk = m_pUnk4 != 0;
    void *pResult = TNULL;
    if (bUnk)
        pResult = Unk7F29A584();
    return pResult;
}

TINT TUnk7F075044::Unk7F07615C() { return 0; }

TINT TUnk7F075044::Unk7F076164() { return (0x400 - Unk7F29A560()) * 0x14; }

TINT TUnk7F075044::Unk7F07618C() { return 0x5000; }

TBOOL TUnk7F075044::Unk7F076194(const void *a_pIndex)
{
    return a_pIndex >= (const void *)&m_aRefs[0] && a_pIndex < (const void *)&m_aRefs[sizeof(m_aRefs)];
}

TBOOL TUnk7F076068::Unk1(ANTWorldEntity *a_pEntity)
{
    return m_pEntity != a_pEntity;
}
