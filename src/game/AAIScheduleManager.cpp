// Unit 0x7F1C2810-0x7F1C2928: AAIScheduleManager.
#include <new>
#include "game/AAIScheduleManager.h"

AAIScheduleManager::AAIScheduleManager()
{
    m_iUnk0 = 0;
    m_ppTasks = TNULL;
    m_iUnk8 = -1;
    m_fTaskTime = 0.0f;
}

void AAIScheduleManager::Update(TFLOAT a_fDelta)
{
    m_fTaskTime += a_fDelta;
}

void AAIScheduleManager::Reset()
{
    m_iUnk0 = 0;
    m_fTaskTime = 0.0f;
}

void AAIScheduleManager::AdvanceTask()
{
    if (IsLastTask())
        return;
    m_iUnk0++;
    m_fTaskTime = 0.0f;
}

void AAIScheduleManager::SetScheduleList(const AAITask **a_ppUnk4, TINT a_iUnk8)
{
    m_ppTasks = a_ppUnk4;
    m_iUnk8 = a_iUnk8;
    Reset();
}

// The current task pair's float (0.0f with no task table; the same as
// AAIScheduleManager::GetTaskTimeLimit) plus 0.01f.
void AAIScheduleManager::ExpireTask()
{
    TFLOAT fTime = m_ppTasks != TNULL ? (*m_ppTasks)[m_iUnk0].m_fUnk4 : 0.0f;
    m_fTaskTime = fTime + 0.01f;
}
