// Unit 0x7F2A7E70-0x7F2A7F80 (the start of the old game/Unk7F2A7E70.cpp):
// TUnk7F2A7E70 (include/toshi/Unk7F2A7E70.h), an unknown engine class.

#include <new>
#include "toshi/Unk7F2A7E70.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderName.h"

TUnk7F2A7E70::TUnk7F2A7E70()
    : m_pItems(TNULL)
{
    m_pRecords = TNULL;
    m_iNumRecords = 0;
    m_iUnk28AC = 0;
    m_iUnk28C0 = 0;
}

TUnk7F2A7E70::~TUnk7F2A7E70()
{
    Destroy();
}

void TUnk7F2A7E70::Destroy()
{
    Reset();
    if (m_pRecords) {
        TFree(m_pRecords);
        m_pRecords = TNULL;
    }
}

void TUnk7F2A7E70::Reset()
{
    for (TINT i = 0; i < m_iNumRecords; i++)
        m_pItems->m_apItems[m_pRecords[i].m_iItem]->m_iUnk80 = 0;
    m_iNumRecords = 0;
    m_iUnk28AC = 0;
}

// The original has functions here that nothing calls, so the linker left
// them out; their float constants are still in .rodata (TSTRIPPED in
// include/toshi/Defines.h). What they did is unknown: these only use the
// same constants in the same order (0.0f and 1.0f, then the int-to-float
// double, 8-aligned, and six floats).
TSTRIPPED TFLOAT TUnk7F2A7E70_Stripped1(TFLOAT a_fValue)
{
    return a_fValue > 0.0f ? 1.0f : a_fValue;
}

TSTRIPPED void TUnk7F2A7E70_Stripped2(TFLOAT *a_pOut, TINT a_iValue)
{
    a_pOut[0] = (TFLOAT)a_iValue;
    a_pOut[1] = 0.0f;
    a_pOut[2] = 3.4028234663852886e38f;
    a_pOut[3] = -3.4028234663852886e38f;
    a_pOut[4] = 0.1f;
    a_pOut[5] = 1.0f;
    a_pOut[6] = 0.5f;
}

// The 0x80 bytes of .bss at 0x80133360 are used by no code in the game; as
// this file has removed functions, they are guessed to be one's static.
TSTRIPPED TUINT8 *TUnk7F2A7E70_Stripped3()
{
    static TUINT8 s_aUnk[0x80];
    return s_aUnk;
}
