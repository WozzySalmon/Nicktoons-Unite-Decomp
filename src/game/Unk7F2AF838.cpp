// Unit 0x7F2AF838-0x7F2AF938: TUnk7F2AF838 (include/game/TUnk7F2AF838.h),
// the reset-button thread.

#include <new>
#include "game/TUnk7F2AF838.h"
#include "toshi/TMemory.h"

// The SDK's reset button state (not identified yet).
extern "C" TBOOL fn_8001954C();

TUnk7F2AF838::TUnk7F2AF838()
{
    m_bPressed = TFALSE;
    m_bReset = TFALSE;
}

TUnk7F2AF838::~TUnk7F2AF838()
{
}

void TUnk7F2AF838::Start()
{
    Create(0x3000, 0, 0);
}

TBOOL TUnk7F2AF838::IsReset()
{
    return m_bReset;
}

void TUnk7F2AF838::Main()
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
