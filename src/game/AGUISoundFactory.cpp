// Unit 0x7F035548-0x7F035CA8 (was game/Unk7F035548.cpp): AGUISoundFactory
// (include/game/AGUISoundFactory.h), the game's TGUISoundFactory.

#include <new>
#include "toshi/TMemory.h"
#include "game/AGUISoundFactory.h"

TDEFINE_CLASS(AGUISoundFactory, TGUISoundFactory, 0x10000, 4);

AGUISoundFactory::AGUISoundFactory()
{
    TUnk4 *pUnk = &m_oUnk4;
    pUnk->m_pUnkC = TNULL;
    pUnk->m_pUnk10 = TNULL;
    pUnk->m_iUnk8 = 0;
    pUnk->m_iUnk4 = 10;
}

AGUISoundFactory::~AGUISoundFactory()
{
    TUnk4 *pUnk = &m_oUnk4;
    if (pUnk->m_pUnk10 != TNULL) {
        TINT iCount = *(TINT *)((TUINT8 *)pUnk->m_pUnk10 - 8);
        TUnk7F035610 *pEntry = pUnk->m_pUnk10 + iCount;
        if (pUnk->m_pUnk10 != pEntry) {
            do {
                pEntry--;
                pEntry->m_oName0.~PPropertyName();
            } while (pUnk->m_pUnk10 != pEntry);
        }
        TFree((TUINT8 *)pUnk->m_pUnk10 - 8);
    }
}

TINT16 AGUISoundFactory::GetSoundID(const PPropertyName &a_rcName)
{
    PPropertyName oName;
    oName = a_rcName;

    TUnk7F0356A0 it;
    it = Unk7F0356A0(oName);
    TINT16 iResult = -1;
    if (!it.Unk7F035914())
        iResult = it.Unk7F035B88().m_iUnkA;
    return iResult;
}

TINT16 AGUISoundFactory::Unknown_0x18(const PPropertyName &a_rcName)
{
    PPropertyName oName;
    oName = a_rcName;

    TUnk7F0356A0 it;
    it = Unk7F0356A0(oName);
    TINT16 iResult = -1;
    if (!it.Unk7F035914())
        iResult = it.Unk7F035B88().m_iUnkA;
    return iResult;
}

PPropertyName AGUISoundFactory::Unknown_0x1C()
{
    return PPropertyName();
}
