// Unit 0x7F076214-0x7F0768D4 (to be renamed game/AFriendEntity.cpp):
// AFriendEntity (include/game/AFriendEntity.h).
#include <new>
#include "game/AFriendEntity.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F076240Elem.h"
#include "game/TUnk7F0154C0.h"
#include "toshi/TMath.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS_NORUNTIME(AFriendEntity, ANTCharEntity, 0x10000, 1);


void Unk7F076240(TUnk7F076240Elem *a_pElems, TINT a_iCount, T2DynamicVector<TUnk7F076240Elem *> *a_pVector)
{
    typedef T2DynamicVector<TUnk7F076240Elem *>::Iterator TIt;
    TIt oIt;
    TUnk7F076240Elem *pElem;
    TINT iLow, iHigh, iSum, iSign, iMid, iCmp, iIndex, iNext;

    for (TINT i = 0; i < a_iCount;) {
        pElem = &a_pElems[i];
        iLow = 0;
        iHigh = a_pVector->Size() - 1;
        iNext = i + 1;
        oIt = TIt(a_pVector, iLow);

        if (iLow <= iHigh) {
            for (;;) {
                iSum = iLow + iHigh;
                iSign = (TUINT)iSum >> 31;
                iMid = (iSum + iSign) >> 1;
                iCmp = a_pVector->Unk7F076214(pElem, a_pVector->operator[](iMid));

                if (iCmp < 0) {
                    iHigh = iMid - 1;
                } else if (iCmp > 0) {
                    iLow = iMid + 1;
                } else {
                    iIndex = iMid + 1;
                    while (iIndex <= iHigh && a_pVector->Unk7F076214(pElem, a_pVector->operator[](iIndex)) == 0)
                        iIndex++;
                    oIt = TIt(a_pVector, iIndex);
                    break;
                }
                if (iLow > iHigh) {
                    oIt = TIt(a_pVector, iLow);
                    break;
                }
            }
        }
        a_pVector->Insert(oIt, pElem);
        i = iNext;
    }
}

AFriendEntity::AFriendEntity(const TPString8 &a_rName)
    : ANTCharEntity(a_rName)
{
    m_pHudElement = TNULL;
    m_iUnk2E4 = 0;
    m_pHelper = TNULL;
}

AFriendEntity::~AFriendEntity()
{
    if (m_pHudElement != TNULL) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(m_pHudElement);
        delete m_pHudElement;
    }
    delete m_pHelper;
}

void AFriendEntity::Unk7F076560()
{
    m_pHelper = new TUnk7F0873E0(this);
}

TBOOL AFriendEntity::Unk146(const TPString8 &a_rName)
{
    if (m_pAnimD0->Unk7F020E64(a_rName) == TFALSE) {
        m_pAnimD0->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void AFriendEntity::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Unk7F082B5C(a_fDeltaTime);
    if (m_pHudElement != TNULL)
        m_pHudElement->Update(a_fDeltaTime);
    if (m_pHelper != TNULL)
        m_pHelper->Unk7F087464(a_fDeltaTime);
}

void AFriendEntity::Unk7F076680(TUnk7F01D9B8 *a_pHudElement)
{
    m_pHudElement = a_pHudElement;
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(a_pHudElement);
    m_pHudElement->Unk7F017438(0);
}

void AFriendEntity::Unk7F0766D8(TINT a_iUnk)
{
    if (m_pHudElement != TNULL)
        m_pHudElement->Unk7F017438(a_iUnk);
}

void AFriendEntity::Unk7F076760(TINT a_iUnk, TINT a_iRange)
{
    if (m_pHelper != TNULL)
        m_pHelper->Unk7F0874B4(a_iUnk, a_iRange);
}

void AFriendEntity::Unk7F07678C(TINT a_iUnk)
{
    if (m_pHelper != TNULL)
        m_pHelper->m_iUnk04 = a_iUnk;
}

void AFriendEntity::Unk7F0767A0(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2)
{
    if (m_pHelper != TNULL)
        m_pHelper->Unk7F087758(a_iUnk, a_f1, a_f2);
}

void AFriendEntity::Unk7F084690()
{
    Unk7F0766D8(0);
}
