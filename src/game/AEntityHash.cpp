// Unit 0x7F075134-0x7F076214 (was game/Unk7F075134.cpp): AEntityHash,
// the spatial hash of the world entities, as in OpenToshi (de Blob).

#include <new>
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F076068.h"


TDEFINE_CLASS(AEntityHash, TObject, 0x10000, 16);

AEntityHash::AEntityHash()
{
    m_oFreeList.Unk7F29A52C(&m_oFreeList.m_aRefs[0], 0x400, 0x14);

    AEntityHashCell *pRoot = &m_oFreeList.m_Unk5050;
    pRoot->m_pNext = (AEntityHashRef *)pRoot;
    pRoot->m_pPrev = (AEntityHashRef *)pRoot;
    pRoot->m_iUnk0 = 0;
    pRoot->m_iCount = 0;

    AEntityHashCell *pRow = &m_aCells[0][0];
    for (TINT i = 63; i >= 0; i--, pRow += 64) {
        AEntityHashCell *pCell = pRow;
        for (TINT j = 0; j < 64; j++, pCell++) {
            pCell->m_pNext = (AEntityHashRef *)pCell;
            pCell->m_pPrev = (AEntityHashRef *)pCell;
            pCell->m_iUnk0 = 0;
            pCell->m_iCount = 0;
        }
    }

    m_iYDiv = 0;
    m_fYOffset = 0.0f;
    m_pManager = TNULL;
    m_fMaxX = 0.0f;
    m_fMaxY = 0.0f;
    m_iXDiv = 0;
    m_fCellWidth = 0.0f;
    m_fCellHeight = 0.0f;
    m_fInvCellWidth = 0.0f;
    m_fInvCellHeight = 0.0f;
    m_fXOffset = 0.0f;
}

AEntityHash::~AEntityHash()
{
    

    AEntityHashCell *pCell = &m_aCells[63][63] + 1;
    AEntityHashCell *pFirst = &m_aCells[0][0];
    while (pCell != pFirst) {
        pCell--;
        if (pCell->m_pNext != (AEntityHashRef *)pCell) {
            do {
                AEntityHashRef *pRef = (AEntityHashRef *)pCell->m_pNext;
                pRef->m_pCell = TNULL;
                pRef->m_pPrev->m_pNext = pRef->m_pNext;
                pRef->m_pNext->m_pPrev = pRef->m_pPrev;
                pRef->m_pNext = pRef;
                pRef->m_pPrev = pRef;
                pCell->m_iCount--;
                if (pCell->m_iCount != 0)
                    pRef->Unk7F075E88(3);
            } while (pCell->m_pNext != (AEntityHashRef *)pCell);
        }
    }

    if (m_oFreeList.m_Unk5050.m_pNext != (AEntityHashRef *)&m_oFreeList.m_Unk5050) {
        do {
            AEntityHashRef *pRef = (AEntityHashRef *)m_oFreeList.m_Unk5050.m_pNext;
            pRef->m_pCell = TNULL;
            pRef->m_pPrev->m_pNext = pRef->m_pNext;
            pRef->m_pNext->m_pPrev = pRef->m_pPrev;
            pRef->m_pNext = pRef;
            pRef->m_pPrev = pRef;
            m_oFreeList.m_Unk5050.m_iCount--;
            if (m_oFreeList.m_Unk5050.m_iCount != 0)
                pRef->Unk7F075E88(3);
        } while (m_oFreeList.m_Unk5050.m_pNext != (AEntityHashRef *)&m_oFreeList.m_Unk5050);
    }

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
            pCur->Unk7F075E88(2);
            TUnk7F0760B4 &rFreeList = m_oFreeList;
            rFreeList.Unk7F0760DC(pCur);
        } while (pRef != TNULL);
    }
    a_pEntity->m_pHashRefs = TNULL;
}

AEntityHashRef *AEntityHash::Unk7F075498(ANTWorldEntity *a_pEntity, AEntityHashRef *a_pNextRef)
{
    TUnk7F0760B4 *pPool = &m_oFreeList;
    AEntityHashRef *pRef = static_cast<AEntityHashRef *>(pPool->Unk7F0760B4(0x14));
    if (pRef != TNULL)
        new (pRef) AEntityHashRef(a_pNextRef, a_pEntity);
    pRef->m_pNextRef = a_pNextRef;
    pRef->m_pEntity = a_pEntity;
    return pRef;
}

TINT AEntityHash::Unk7F07550C(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue * m_fInvCellWidth;
    TFLOAT fResult;
    if (fValue < 0.0f)
        fResult = fValue - 1.0f;
    else
        fResult = fValue;
    return (TINT)fResult;
}

TINT AEntityHash::Unk7F075550(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue * m_fInvCellHeight;
    TFLOAT fResult;
    if (fValue < 0.0f)
        fResult = fValue - 1.0f;
    else
        fResult = fValue;
    return (TINT)fResult;
}

AEntityHashRef *AEntityHash::Unk7F075594(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    Unk7F0753E4(a_pEntity);
    AEntityHashRef *pFirst = TNULL;

    TVector4 vPos = a_pEntity->m_vTranslation;

    TFLOAT fRadius = a_pEntity->m_fUnk80;
    TINT iX0 = Unk7F07550C(vPos.x - fRadius + m_fXOffset);
    TINT iX1 = Unk7F07550C(vPos.x + fRadius + m_fXOffset) + 1;
    TINT iY0 = Unk7F075550(vPos.z - fRadius + m_fYOffset);
    TINT iY1 = Unk7F075550(vPos.z + fRadius + m_fYOffset) + 1;

    if (iY0 < iY1) {
        TINT iY = iY0;
        do {
            TINT iX = iX0;
            if (iX < iX1) {
                do {
                    AEntityHashCell *pCell = &m_aCells[iX & 0x3F][iY & 0x3F];
                    AEntityHashRef *pRef = Unk7F075498(a_pEntity, pFirst);
                    if (pRef != TNULL) {
                        pRef->m_pCell = pCell;
                        pFirst = pRef;
                        pRef->m_pNext = (AEntityHashRef *)pCell;
                        pRef->m_pPrev = (AEntityHashRef *)pCell->m_pPrev;
                        pCell->m_pPrev->m_pNext = pRef;
                        pCell->m_pPrev = (AEntityHashRef *)pRef;
                        pCell->m_iCount++;
                    }
                    iX++;
                } while (iX < iX1);
            }
            iY++;
        } while (iY < iY1);
    }
    a_pEntity->m_pHashRefs = pFirst;
    return pFirst;
}

TBOOL AEntityHash::Unk7F075704(ANTWorldEntity *a_pEntity, const TVector3 &a_rcPosition, TINT a_iUnk,
                                TUINT32 *a_pCount, TINT a_iMax, TFLOAT a_fRadius)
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
            vPos.z -= a_rcPosition.z;
            vPos.x -= a_rcPosition.x;
            fDistSq = vPos.x * vPos.x;
            fDistSq = fDistSq + vPos.z * vPos.z;
        } else {
            vPos.y -= a_rcPosition.y;
            vPos.x -= a_rcPosition.x;
            vPos.z -= a_rcPosition.z;
            fDistSq = vPos.x * vPos.x;
            fDistSq = fDistSq + vPos.y * vPos.y;
            fDistSq = fDistSq + vPos.z * vPos.z;
        }

        TFLOAT fReach = fRadius + fEntityRadius;
        if (!(fDistSq >= fReach * fReach)) {
            m_apResults[*a_pCount].m_pEntity = a_pEntity;
            m_apResults[*a_pCount].m_fUnk04 = fReach * fReach - fEntityRadius * fEntityRadius;
            (*a_pCount)++;
            if ((TINT)*a_pCount == a_iMax)
                bResult = TFALSE;
        }
    }
    return bResult;
}

void AEntityHash::Unk7F07583C(const TVector3 *a_pPosition, TUINT32 *a_pCount, TINT a_iUnk, TINT a_iMax,
                               AEntityHashCallback *a_pCallback, TFLOAT a_fRadius)
{
    m_pQueryCount = a_pCount;
    m_iQueryUse3D = a_iUnk;
    m_iQueryMax = a_iMax;
    m_vQuery.x = a_pPosition->x;
    m_vQuery.y = a_pPosition->y;
    m_vQuery.z = a_pPosition->z;
    m_fQueryRadius = a_fRadius;
    m_bQueryFull = TFALSE;

    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    T2GenericSList::Node *pEnd = &pManager->m_oEntities.m_oRoot;
    T2GenericSList::Node *pNode = pManager->m_oEntities.m_oRoot.m_pNext;
    while (pNode != pEnd) {
        // fn_7F080774 links the node at entity+0x1C into this list.
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(static_cast<T2SList<ANTWorldEntity>::Node *>(pNode));
        if (a_pCallback != TNULL && a_pCallback->Unk1(pEntity) == TFALSE) {
            pNode = pNode->m_pNext;
            continue;
        }
        if (Unk7F075704(pEntity, m_vQuery, m_iQueryUse3D, a_pCount, a_iMax, a_fRadius) == TFALSE) {
            m_bQueryFull = TTRUE;
            return;
        }
        pNode = pNode->m_pNext;
    }
}

AEntityHashResult *AEntityHash::Unk7F07596C(ANTWorldEntity *a_pEntity, TUINT32 *a_pCount,
                                              AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax,
                                              TFLOAT a_fRadius)
{
    Unk7F075EB0();
    *a_pCount = 0;

    TVector4 vPos = a_pEntity->m_vTranslation;
    a_pEntity->m_uiUnk94 = ms_uiTimeStamp;

    AEntityHashRef *pFirst = a_pEntity->m_pHashRefs;
    AEntityHashCell *pRoot = &m_oFreeList.m_Unk5050;
    if (pFirst == TNULL || pFirst->m_pCell == pRoot) {
        Unk7F07583C(&vPos.AsVector3(), a_pCount, a_iUnk, a_iMax, a_pCallback, a_fRadius);
        return m_apResults;
    }

    AEntityHashRef *pNode = (AEntityHashRef *)pRoot->m_pNext;
    while (pNode != (AEntityHashRef *)pRoot) {
        ANTWorldEntity *pOther = pNode->m_pEntity;
        if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
            if (Unk7F075704(pOther, vPos.AsVector3(), a_iUnk, a_pCount, a_iMax, a_fRadius) == TFALSE)
                return m_apResults;
        }
        pNode = pNode->m_pNext;
    }

    if (pFirst != TNULL) {
        do {
            AEntityHashCell *pCell = pFirst->m_pCell;
            AEntityHashRef *pRef = (AEntityHashRef *)pCell->m_pNext;
            while (pRef != (AEntityHashRef *)pCell) {
                ANTWorldEntity *pOther = pRef->m_pEntity;
                if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                    if (Unk7F075704(pOther, vPos.AsVector3(), a_iUnk, a_pCount, a_iMax, a_fRadius) == TFALSE)
                        return m_apResults;
                }
                pRef = static_cast<AEntityHashRef *>(pRef->m_pNext);
            }
            pFirst = pFirst->m_pNextRef;
        } while (pFirst != TNULL);
    }
    return m_apResults;
}

AEntityHashResult *AEntityHash::Unk7F075B94(const void *a_pKey, TUINT32 *a_pCount,
                                              AEntityHashCallback *a_pCallback, TINT a_iUnk, TINT a_iMax,
                                              TINT a_iUnk2, TFLOAT a_fRadius)
{
    Unk7F075EB0();
    *a_pCount = 0;
    const TVector4 &a_rcPosition = *(const TVector4 *)a_pKey;
    if (a_iUnk2 != 0) {
        Unk7F07583C(&a_rcPosition.AsVector3(), a_pCount, a_iUnk, a_iMax, a_pCallback, a_fRadius);
        return m_apResults;
    }

    AEntityHashCell *pRoot = &m_oFreeList.m_Unk5050;
    AEntityHashRef *pNode = (AEntityHashRef *)pRoot->m_pNext;
    while (pNode != (AEntityHashRef *)pRoot) {
        ANTWorldEntity *pOther = pNode->m_pEntity;
        if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
            if (Unk7F075704(pOther, a_rcPosition.AsVector3(), a_iUnk, a_pCount, a_iMax, a_fRadius) == TFALSE)
                return m_apResults;
        }
        pNode = pNode->m_pNext;
    }

    TINT iX0 = Unk7F07550C(a_rcPosition.x - a_fRadius + m_fXOffset);
    TINT iX1 = Unk7F07550C(a_rcPosition.x + a_fRadius + m_fXOffset) + 1;
    TINT iY0 = Unk7F075550(a_rcPosition.z - a_fRadius + m_fYOffset);
    TINT iY1 = Unk7F075550(a_rcPosition.z + a_fRadius + m_fYOffset) + 1;
    if (iY0 < iY1) {
        TINT iY = iY0;
        do {
            TINT iX = iX0;
            if (iX < iX1) {
                do {
                    AEntityHashCell *pCell = &m_aCells[iX & 0x3F][iY & 0x3F];
                    AEntityHashRef *pRef = (AEntityHashRef *)pCell->m_pNext;
                    while (pRef != (AEntityHashRef *)pCell) {
                        ANTWorldEntity *pOther = pRef->m_pEntity;
                        if (a_pCallback == TNULL || a_pCallback->Unk1(pOther) != TFALSE) {
                            if (Unk7F075704(pOther, a_rcPosition.AsVector3(), a_iUnk, a_pCount, a_iMax, a_fRadius) == TFALSE)
                                return m_apResults;
                        }
                        pRef = static_cast<AEntityHashRef *>(pRef->m_pNext);
                    }
                    iX++;
                } while (iX < iX1);
            }
            iY++;
        } while (iY < iY1);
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

void AEntityHashRef::Unk7F075E88(TINT a_iFlag)
{
    if (a_iFlag & 1)
        TFree(this);
}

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

    if (!(a_fMinX >= 0.0f))
        m_fXOffset = -a_fMinX;
    if (!(a_fMinY >= 0.0f))
        m_fYOffset = -a_fMinY;
}

TUnk7F075044::~TUnk7F075044() {}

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
    return a_pIndex >= (const void *)&m_aRefs[0] && a_pIndex < (const void *)&m_Unk5050;
}

TBOOL TUnk7F076068::Unk1(ANTWorldEntity *a_pEntity)
{
    return m_pEntity != a_pEntity;
}
