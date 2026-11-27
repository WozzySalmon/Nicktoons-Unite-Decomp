// Unit 0x7F296B70-0x7F296ED8 (split from game/Unk7F296B00.cpp): TTimer, a
// task that sends timed events (include/toshi/TTimer.h). All functions
// match, but the unit isn't linked: the original's .rodata has 16 more zero
// bytes after OnUpdate's 0.0f (0x800AE3DC-0x800AE3EC) that this source
// doesn't give.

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

void TTimer::Unk7F296DD0()
{
    m_eMode = 0;
    m_fTime = 0.0f;
}
