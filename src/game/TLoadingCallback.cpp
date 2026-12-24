// Unit 0x7F28E5DC-0x7F28E64C: TLoadingCallback (include/game/TLoadingCallback.h).

#include <new>
#include "game/TLoadingCallback.h"
#include "toshi/TMemory.h"

TLoadingCallback *TLoadingCallback::ms_pInstance = TNULL;

TLoadingCallback::TLoadingCallback(t_Callback a_fnCallback)
{
    ms_pInstance = this;
    m_fnCallback = a_fnCallback;
}

TLoadingCallback::~TLoadingCallback()
{
    ms_pInstance = TNULL;
}

void TLoadingCallback::RunCallback()
{
    if (m_fnCallback)
        m_fnCallback();
}
