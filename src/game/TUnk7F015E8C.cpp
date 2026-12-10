// Unit 0x7F015E8C-0x7F015F80: TUnk7F015E8C, which owns sixteen TUnk7F015BD8
// objects (include/game/TUnk7F015BD8.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/TUnk7F015BD8.h"

TUnk7F015E8C::~TUnk7F015E8C()
{
    Unk7F015F14();
    delete[] m_pItems;
}

void TUnk7F015E8C::Unk7F015F14()
{
    for (TINT i = 0; i < 16; i++) {
        m_apNodes[i]->Unk7F015C28();
        delete m_apNodes[i];
    }
}

const TCHAR *TUnk7F015E8C::UnkStripped0(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return "Jimmy";
    if (a_iIndex == 1)
        return "Timmy";
    if (a_iIndex == 2)
        return "Bob";
    return "Danny";
}

TFLOAT TUnk7F015E8C::UnkStripped1(TFLOAT a_fValue)
{
    return a_fValue == 1.0f ? 0.0f : 2.0f;
}

TFLOAT TUnk7F015E8C::UnkStripped2(TFLOAT a_fValue)
{
    return a_fValue < -5.0f ? 1.0f : 0.0f;
}
