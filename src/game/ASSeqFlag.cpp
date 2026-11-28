// Unit 0x7F23CECC-0x7F23D16C (was game/Unk7F23CECC.cpp): ASSeqFlag
// (include/game/ASSeqFlag.h).

#include <new>
#include "game/ASSeqFlag.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(ASSeqFlag, TObject, 0x10000, 4);

ASSeqFlag::ASSeqFlag(TINT a_iNumFlags)
{
    m_iNumFlags = a_iNumFlags;
    m_pFlags = new TUINT[a_iNumFlags / 32 + 1];
    Clear();
}

ASSeqFlag::~ASSeqFlag()
{
    if (m_pFlags)
        delete[] m_pFlags;
}

void ASSeqFlag::Clear()
{
    TINT iNumWords = m_iNumFlags / 32 + 1;
    for (TINT i = 0; i < iNumWords; i++)
        m_pFlags[i] = 0;
}
