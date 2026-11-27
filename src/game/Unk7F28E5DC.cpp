// Unit 0x7F28E5DC-0x7F28E64C: TUnk7F28E5DC (include/game/Unk7F28E5DC.h).

#include <new>
#include "game/Unk7F28E5DC.h"
#include "toshi/TMemory.h"

TUnk7F28E5DC *TUnk7F28E5DC::ms_pInstance = TNULL;

TUnk7F28E5DC::TUnk7F28E5DC(t_Callback a_fnCallback)
{
    ms_pInstance = this;
    m_fnCallback = a_fnCallback;
}

TUnk7F28E5DC::~TUnk7F28E5DC()
{
    ms_pInstance = TNULL;
}

void TUnk7F28E5DC::Unk7F28E61C()
{
    if (m_fnCallback)
        m_fnCallback();
}
