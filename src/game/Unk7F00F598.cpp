// Unit 0x7F00F598-0x7F00F70C: TUnk7F00F598, the save/load object a main
// menu screen (TUnk7F00D59C) opens. Its .rodata has no "[ERROR]" string.
#include <new>
#include "game/TUnk7F00B270.h"
#include "game/AGoddardSaveState.h"

TUnk7F00F598::TUnk7F00F598(TUnk7F00D59C *a_pScreen, TUnk7F240314 *a_pMemory)
    : TUnk7F240BBCGoddard(a_pMemory, 1)
{
    m_pScreen = a_pScreen;
    m_pMemory = a_pMemory;
}

void TUnk7F00F598::Unk17()
{
    TUnk7F240BBCGoddard::Unk17();

    switch (m_aUnk[0x74 / 4 - 1]) {
    case 1: {
        TUnk7F00F7F0 *pNext = new TUnk7F00F7F0(m_pScreen->m_pState, m_pMemory);
        m_pScreen->SwitchTo(pNext);
        break;
    }
    case -2:
        m_pScreen->Unk10(9);
        break;
    case -9:
        m_pScreen->Unk10(6);
        break;
    case -7:
        m_pScreen->Unk7F00DC4C();
        m_pScreen->Unk10(0);
        break;
    default:
        m_pScreen->Unk10(10);
        break;
    }
}

TUnk7F00F598::~TUnk7F00F598()
{
}
