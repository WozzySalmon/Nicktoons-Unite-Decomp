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
#include "game/AEntityParams.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

TUnk7F1277E8::TUnk7F1277E8()
{
    m_oArray8.m_iCount = 0;
    m_oArray18.m_iCount = 0;
    CreateBombs();
}

TUnk7F1277E8::~TUnk7F1277E8()
{
    ClearBombs();
}

void TUnk7F1277E8::CreateBombs()
{
    APropBomb *pBomb = TNULL;
    for (TUINT i = 0; i <= 2; i++) {
        pBomb = static_cast<APropBomb *>(ANTEntityManager::ms_pSingleton->CreateEntity(&APropBomb::ms_oClass));
        pBomb->m_iUnk250 = i;
        PushEntity(&m_oArray8, &pBomb);
    }
}

void TUnk7F1277E8::ClearBombs()
{
    ClearEntities(&m_oArray8);
    ClearEntities(&m_oArray18);
}

APropBomb *TUnk7F1277E8::TakeBomb()
{
    if (IsArrayEmpty(&m_oArray8) == TTRUE)
        return TNULL;

    APropBomb *pBomb = (APropBomb *)*GetLastEntity(&m_oArray8);
    PopEntity(&m_oArray8);
    PushEntity(&m_oArray18, &pBomb);
    return pBomb;
}

void TUnk7F1277E8::ReturnBomb(APropBomb *a_pBomb)
{
    a_pBomb->Deactivate();

    TUnk7F1277E8Array::Iterator it = m_oArray18.Begin();
    TUnk7F1277E8Array::Iterator itEnd = m_oArray18.End();
    for (; it != itEnd; ++it) {
        if ((*it)->m_iUnk250 == a_pBomb->m_iUnk250) {
            m_oArray18.Remove(it);
            break;
        }
    }
    PushEntity(&m_oArray8, &a_pBomb);
}

void TUnk7F1277E8::PushEntity(TUnk7F1277E8Array *a_pArray, APropBomb **a_ppEntity)
{
    a_pArray->m_apEntities[a_pArray->m_iCount] = *a_ppEntity;
    a_pArray->m_iCount = a_pArray->m_iCount + 1;
}

void TUnk7F1277E8::ClearEntities(TUnk7F1277E8Array *a_pArray)
{
    for (TINT i = 0; i < a_pArray->m_iCount; i++)
        a_pArray->m_apEntities[i] = TNULL;
    a_pArray->m_iCount = 0;
}

TBOOL TUnk7F1277E8::IsArrayEmpty(TUnk7F1277E8Array *a_pArray)
{
    return a_pArray->m_iCount == 0;
}

TINT *TUnk7F1277E8::GetLastEntity(TUnk7F1277E8Array *a_pArray)
{
    return &a_pArray->m_iCount + a_pArray->m_iCount;
}

void TUnk7F1277E8::PopEntity(TUnk7F1277E8Array *a_pArray)
{
    TINT i = a_pArray->m_iCount - 1;
    a_pArray->m_iCount = i;
    a_pArray->m_apEntities[i] = TNULL;
}

TUnk7F1277E8Array::Iterator TUnk7F1277E8Array::Begin()
{
    return Iterator(0, this);
}

TUnk7F1277E8Array::Iterator TUnk7F1277E8Array::End()
{
    return Iterator(m_iCount, this);
}

TUnk7F1277E8Array::Iterator TUnk7F1277E8Array::Remove(Iterator a_oIt)
{
    for (TINT i = a_oIt.m_iIndex; i < m_iCount - 1; i++)
        m_apEntities[i] = m_apEntities[i + 1];
    m_apEntities[m_iCount - 1] = TNULL;
    m_iCount = m_iCount - 1;
    return Iterator(a_oIt.m_iIndex, this);
}
