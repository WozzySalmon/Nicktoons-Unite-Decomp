// Unit 0x7F1277E8-0x7F127BD8: the bomb manager ABombManager (include/game/ABombManager.h), split from game/APropCalamitousBarrier.cpp.
#include <new>
#include "toshi/TMemory.h"
// This unit's .rodata has TRenderName's "[ERROR] %s is to long..." message
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/ABombManager.h"
#include "game/APropBomb.h"
#include "game/ANTEntityManager.h"
#include "game/AModelManager.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

ABombManager *ABombManagerBase::ms_pSingleton = TNULL;

ABombManager::ABombManager()
{
    m_oArray8.m_iCount = 0;
    m_oBombs.m_iCount = 0;
    CreateBombs();
}

ABombManager::~ABombManager()
{
    ClearBombs();
}

void ABombManager::CreateBombs()
{
    APropBomb *pBomb = TNULL;
    for (TUINT i = 0; i <= 2; i++) {
        pBomb = static_cast<APropBomb *>(ANTEntityManager::ms_pSingleton->CreateEntity(&APropBomb::ms_oClass));
        pBomb->m_iBombIndex = i;
        PushEntity(&m_oArray8, &pBomb);
    }
}

void ABombManager::ClearBombs()
{
    ClearEntities(&m_oArray8);
    ClearEntities(&m_oBombs);
}

APropBomb *ABombManager::TakeBomb()
{
    if (IsArrayEmpty(&m_oArray8) == TTRUE)
        return TNULL;

    APropBomb *pBomb = (APropBomb *)*GetLastEntity(&m_oArray8);
    PopEntity(&m_oArray8);
    PushEntity(&m_oBombs, &pBomb);
    return pBomb;
}

void ABombManager::ReturnBomb(APropBomb *a_pBomb)
{
    a_pBomb->Deactivate();

    ABombArray::Iterator it = m_oBombs.Begin();
    ABombArray::Iterator itEnd = m_oBombs.End();
    for (; it != itEnd; ++it) {
        if ((*it)->m_iBombIndex == a_pBomb->m_iBombIndex) {
            m_oBombs.Remove(it);
            break;
        }
    }
    PushEntity(&m_oArray8, &a_pBomb);
}

void ABombManager::PushEntity(ABombArray *a_pArray, APropBomb **a_ppEntity)
{
    a_pArray->m_apEntities[a_pArray->m_iCount] = *a_ppEntity;
    a_pArray->m_iCount = a_pArray->m_iCount + 1;
}

void ABombManager::ClearEntities(ABombArray *a_pArray)
{
    for (TINT i = 0; i < a_pArray->m_iCount; i++)
        a_pArray->m_apEntities[i] = TNULL;
    a_pArray->m_iCount = 0;
}

TBOOL ABombManager::IsArrayEmpty(ABombArray *a_pArray)
{
    return a_pArray->m_iCount == 0;
}

TINT *ABombManager::GetLastEntity(ABombArray *a_pArray)
{
    return &a_pArray->m_iCount + a_pArray->m_iCount;
}

void ABombManager::PopEntity(ABombArray *a_pArray)
{
    TINT i = a_pArray->m_iCount - 1;
    a_pArray->m_iCount = i;
    a_pArray->m_apEntities[i] = TNULL;
}

ABombArray::Iterator ABombArray::Begin()
{
    return Iterator(0, this);
}

ABombArray::Iterator ABombArray::End()
{
    return Iterator(m_iCount, this);
}

ABombArray::Iterator ABombArray::Remove(Iterator a_oIt)
{
    for (TINT i = a_oIt.m_iIndex; i < m_iCount - 1; i++)
        m_apEntities[i] = m_apEntities[i + 1];
    m_apEntities[m_iCount - 1] = TNULL;
    m_iCount = m_iCount - 1;
    return Iterator(a_oIt.m_iIndex, this);
}
