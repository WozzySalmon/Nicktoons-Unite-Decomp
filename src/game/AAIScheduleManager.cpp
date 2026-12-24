// Unit 0x7F1C2810-0x7F1C2928: AAIScheduleManager.
#include <new>
#include "game/TUnk7F1C27E4.h"

AAIScheduleManager::AAIScheduleManager()
{
    m_iUnk0 = 0;
    m_pUnk4 = TNULL;
    m_iUnk8 = -1;
    m_fUnkC = 0.0f;
}

void AAIScheduleManager::Unk7F1C2844(TFLOAT a_fDelta)
{
    m_fUnkC += a_fDelta;
}

void AAIScheduleManager::Unk7F1C2854()
{
    m_iUnk0 = 0;
    m_fUnkC = 0.0f;
}

void AAIScheduleManager::Unk7F1C286C()
{
    if (IsLastTask())
        return;
    m_iUnk0++;
    m_fUnkC = 0.0f;
}

void AAIScheduleManager::Unk7F1C28BC(const TUnk7F1C2378Pair **a_ppUnk4, TINT a_iUnk8)
{
    m_pUnk4 = a_ppUnk4;
    m_iUnk8 = a_iUnk8;
    Unk7F1C2854();
}

// The current task pair's float (0.0f with no task table; the same as
// AAIScheduleManager::Unk7F0E8424) plus 0.01f.
void AAIScheduleManager::Unk7F1C28E8()
{
    TFLOAT fTime = m_pUnk4 != TNULL ? (*m_pUnk4)[m_iUnk0].m_fUnk4 : 0.0f;
    m_fUnkC = fTime + 0.01f;
}
