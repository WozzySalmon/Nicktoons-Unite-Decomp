// Unit 0x7F2AF70C-0x7F2AF838: TResetMonitor (include/game/TResetMonitor.h),
// the reset watcher. Its .rodata is only "bad_alloc".

#include <new>
#include "game/TResetMonitor.h"
#include "game/TResetThread.h"
#include "toshi/TMemory.h"

TResetMonitor::TResetMonitor(void (*a_fnExit)())
{
    m_fnExit = a_fnExit;
    m_pThread = new TResetThread;
    m_pThread->Start();
}

TResetMonitor::~TResetMonitor()
{
    if (m_pThread)
        delete m_pThread;
}

void TResetMonitor::CheckReset(TINT a_iUnk)
{
    if (m_pThread->IsReset())
        m_fnExit();
}

TBOOL TResetMonitor::IsReset(TINT a_iUnk)
{
    return m_pThread->IsReset();
}
