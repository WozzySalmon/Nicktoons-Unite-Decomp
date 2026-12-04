// Unit 0x7F1C9628-0x7F1C976C: TUnk7F1C9628 (include/game/TUnk7F1C84DC.h),
// the in-game menu's message screen for a command.

#include <new>
#include "game/TUnk7F1C84DC.h"
#include "game/TUnk7F20EFA4.h"
#include "toshi/PPropertyReader.h"

TUnk7F1C9628::TUnk7F1C9628(AInGameMainMenuState *a_pState, TUnkCommand a_oCommand)
    : TUnk7F1C8B04(a_pState, a_oCommand)
{
    m_iUnk08 = 0;
    m_pSelf = this;
}

TUnk7F1C9628::~TUnk7F1C9628() {}

void TUnk7F1C9628::Unk01()
{
    switch (m_oCommand.m_iCommand) {
    case 4:
        Unk7F0124B0(m_wszText, 300, 1000, PPropertyValue(m_oCommand.m_iUnk00 + 1));
        break;
    case 6:
        Unk7F012460(m_wszText, 300, 1001);
        break;
    case 5:
        break;
    }
    TUnk7F1C8B04::Unk01();
}
