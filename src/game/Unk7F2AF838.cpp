// Unit 0x7F2AF838-0x7F2AF938: TResetThread (include/game/TResetThread.h),
// the reset-button thread.

#include <new>
#include "game/TResetThread.h"
#include "toshi/TMemory.h"

// The SDK's reset button state (not identified yet).
extern "C" TBOOL fn_8001954C();

TResetThread::TResetThread()
{
    m_bPressed = TFALSE;
    m_bReset = TFALSE;
}

TResetThread::~TResetThread()
{
}

void TResetThread::Start()
{
    Create(0x3000, 0, 0);
}

TBOOL TResetThread::IsReset()
{
    return m_bReset;
}

void TResetThread::Main()
{
    while (!m_bReset) {
        if (m_bPressed) {
            if (!fn_8001954C()) {
                m_bReset = TTRUE;
                break;
            }
        } else if (fn_8001954C()) {
            m_bPressed = TTRUE;
        }
        TThread::Sleep(20);
    }
}
