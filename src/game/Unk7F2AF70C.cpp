// Unit 0x7F2AF70C-0x7F2AF838: TUnk80196104 (include/game/TUnk80196104.h),
// the reset watcher. Its .rodata is only "bad_alloc".

#include <new>
#include "game/TUnk80196104.h"
#include "game/TUnk7F2AF838.h"
#include "toshi/TMemory.h"

TUnk80196104::TUnk80196104(void (*a_fnExit)())
{
    m_fnExit = a_fnExit;
    m_pThread = new TUnk7F2AF838;
    m_pThread->Start();
}

TUnk80196104::~TUnk80196104()
{
    if (m_pThread)
        delete m_pThread;
}

void TUnk80196104::Unk7F2AF7D0(TINT a_iUnk)
{
    if (m_pThread->IsReset())
        m_fnExit();
}

TBOOL TUnk80196104::Unk7F2AF814(TINT a_iUnk)
{
    return m_pThread->IsReset();
}
