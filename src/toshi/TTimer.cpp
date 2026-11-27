// Unit 0x7F296B70-0x7F296ED8 (split from game/Unk7F296B00.cpp): TTimer, a
// task that sends timed events (include/toshi/TTimer.h). All functions
// match and the unit is linked.

#include <new>
#include "toshi/TTimer.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(TTimer, TTask, 0x10000, 4);

TTimer::TTimer() : m_oEmitter(this)
{
    m_eMode = 0;
    m_iMaxCount = 0;
    m_iCount = 0;
    m_fTargetTime = 0.0f;
    m_fTime = 0.0f;
    Unk7F296DD0();
}

TTimer::~TTimer()
{
}

TBOOL TTimer::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    switch (m_eMode) {
    case 0:
        break;
    case 1: {
        Event oEvent(m_eMode, 0, 0.0f, m_fTime);
        m_oEmitter.Throw(&oEvent);
        break;
    }
    case 2:
        m_iCount++;
        if (m_iCount > m_iMaxCount) {
            Event oEvent(m_eMode, m_iMaxCount, 0.0f, m_fTime);
            m_oEmitter.Throw(&oEvent);
        }
        break;
    case 3:
        if (!(m_fTime < m_fTargetTime)) {
            Event oEvent(m_eMode, 0, m_fTargetTime, m_fTime);
            m_oEmitter.Throw(&oEvent);
        }
        break;
    case 4: {
        Event oEvent(m_eMode, 0, 0.0f, m_fTime);
        m_oEmitter.Throw(&oEvent);
        break;
    }
    }
    return TTRUE;
}

void TTimer::OnDestroy()
{
}

// The original has four functions here that nothing calls, so the linker
// left them out; their 0.0f constants are still in .rodata (TSTRIPPED in
// include/toshi/Defines.h). They are guessed as starting the timer in each
// of OnUpdate's modes.
TSTRIPPED void TTimer::StartEveryUpdate()
{
    m_eMode = 1;
    m_fTime = 0.0f;
}

TSTRIPPED void TTimer::StartCount(TINT a_iCount)
{
    m_eMode = 2;
    m_iMaxCount = a_iCount;
    m_iCount = 0;
    m_fTime = 0.0f;
}

TSTRIPPED void TTimer::StartTime(TFLOAT a_fTime)
{
    m_eMode = 3;
    m_fTargetTime = a_fTime;
    m_fTime = 0.0f;
}

TSTRIPPED void TTimer::StartEveryUpdate2()
{
    m_eMode = 4;
    m_fTime = 0.0f;
}

void TTimer::Unk7F296DD0()
{
    m_eMode = 0;
    m_fTime = 0.0f;
}
