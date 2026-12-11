// Unit 0x7F1277E8-0x7F127BD8: the bomb manager TUnk7F1277E8 (include/game/TUnk7F1277E8.h), split from game/APropCalamitousBarrier.cpp.
#include <new>
#include "toshi/TMemory.h"
// This unit's .rodata has TRenderName's "[ERROR] %s is to long..." message
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1277E8.h"
#include "game/APropBomb.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F069E78.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

TUnk7F1277E8::TUnk7F1277E8()
{
    m_oArray8.m_iCount = 0;
    m_oArray18.m_iCount = 0;
    Unk7F127888();
}

TUnk7F1277E8::~TUnk7F1277E8()
{
    Unk7F1278F4();
}

void TUnk7F1277E8::Unk7F127888()
{
    APropBomb *pBomb = TNULL;
    for (TUINT i = 0; i <= 2; i++) {
        pBomb = static_cast<APropBomb *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&APropBomb::ms_oClass));
        pBomb->m_iUnk250 = i;
        Unk7F127A94(&m_oArray8, &pBomb);
    }
}

void TUnk7F1277E8::Unk7F1278F4()
{
    Unk7F127AB8(&m_oArray8);
    Unk7F127AB8(&m_oArray18);
}

APropBomb *TUnk7F1277E8::Unk7F12792C()
{
    if (Unk7F127AF4(&m_oArray8) == TTRUE)
        return TNULL;

    APropBomb *pBomb = (APropBomb *)*Unk7F127B04(&m_oArray8);
    Unk7F127B14(&m_oArray8);
    Unk7F127A94(&m_oArray18, &pBomb);
    return pBomb;
}

void TUnk7F1277E8::Unk7F127998(APropBomb *a_pBomb)
{
    a_pBomb->Unk93();

    TUnk7F127B34 oBegin;
    TUnk7F127B34 oEnd;
    oBegin.Unk7F127B34(&m_oArray18);
    oEnd.Unk7F127B48(&m_oArray18);
    do {
        APropBomb *pBomb = oBegin.m_pArray->m_apEntities[oBegin.m_iIndex];
        if (pBomb->m_iUnk250 == a_pBomb->m_iUnk250) {
            TUnk7F127B34 oRemoved;
            oRemoved.Unk7F127B5C(&m_oArray18, &oBegin);
            break;
        }
        oBegin.m_iIndex++;
    } while (oBegin.m_iIndex != oEnd.m_iIndex || oBegin.m_pArray != oEnd.m_pArray);
    Unk7F127A94(&m_oArray8, &a_pBomb);
}

void TUnk7F1277E8::Unk7F127A94(TUnk7F1277E8Array *a_pArray, APropBomb **a_ppEntity)
{
    a_pArray->m_apEntities[a_pArray->m_iCount] = *a_ppEntity;
    a_pArray->m_iCount = a_pArray->m_iCount + 1;
}

void TUnk7F1277E8::Unk7F127AB8(TUnk7F1277E8Array *a_pArray)
{
    for (TINT i = 0; i < a_pArray->m_iCount; i++)
        a_pArray->m_apEntities[i] = TNULL;
    a_pArray->m_iCount = 0;
}

TBOOL TUnk7F1277E8::Unk7F127AF4(TUnk7F1277E8Array *a_pArray)
{
    return a_pArray->m_iCount == 0;
}

TINT *TUnk7F1277E8::Unk7F127B04(TUnk7F1277E8Array *a_pArray)
{
    return &a_pArray->m_iCount + a_pArray->m_iCount;
}

void TUnk7F1277E8::Unk7F127B14(TUnk7F1277E8Array *a_pArray)
{
    TINT i = a_pArray->m_iCount - 1;
    a_pArray->m_iCount = i;
    a_pArray->m_apEntities[i] = TNULL;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B34(TUnk7F1277E8Array *a_pArray)
{
    m_iIndex = 0;
    m_pArray = a_pArray;
    return this;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B48(TUnk7F1277E8Array *a_pArray)
{
    TINT i = a_pArray->m_iCount;
    TUnk7F127B34 *p = this;
    p->m_pArray = a_pArray;
    p->m_iIndex = i;
    return p;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B5C(TUnk7F1277E8Array *a_pArray, TUnk7F127B34 *a_pCursor)
{
    for (TINT i = a_pCursor->m_iIndex; i < a_pArray->m_iCount - 1; i++)
        a_pArray->m_apEntities[i] = a_pArray->m_apEntities[i + 1];
    a_pArray->m_apEntities[a_pArray->m_iCount - 1] = TNULL;
    a_pArray->m_iCount = a_pArray->m_iCount - 1;
    m_iIndex = a_pCursor->m_iIndex;
    m_pArray = a_pArray;
    return this;
}
