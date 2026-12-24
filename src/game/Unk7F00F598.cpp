// Unit 0x7F00F598-0x7F00F70C: AFrontEndSaveCheck, the save/load object a main
// menu screen (ASaveLoadScreen) opens. Its .rodata has no "[ERROR]" string.
#include <new>
#include "game/AMainMenuScreen.h"
#include "game/AGoddardSaveState.h"

AFrontEndSaveCheck::AFrontEndSaveCheck(ASaveLoadScreen *a_pScreen, ASaveFile *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pScreen = a_pScreen;
    m_pMemory = a_pMemory;
}

void AFrontEndSaveCheck::OnRemoval()
{
    SaveLoadSKU::OnRemoval();

    switch (m_iResult) {
    case 1: {
        ASaveGameScreen *pNext = new ASaveGameScreen(m_pScreen->m_pState, m_pMemory);
        m_pScreen->SwitchTo(pNext);
        break;
    }
    case -2:
        m_pScreen->SetStep(9);
        break;
    case -9:
        m_pScreen->SetStep(6);
        break;
    case -7:
        m_pScreen->DeleteMemory();
        m_pScreen->SetStep(0);
        break;
    default:
        m_pScreen->SetStep(10);
        break;
    }
}

AFrontEndSaveCheck::~AFrontEndSaveCheck()
{
}
