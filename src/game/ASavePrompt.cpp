// Unit 0x7F00F70C-0x7F00F7F0: ASavePrompt, the save/load object that asks
// where to save (include/game/AGoddardSaveState.h). Its .rodata has no
// "[ERROR]" string.
#include <new>
#include "game/AGoddardSaveState.h"

ASavePrompt::ASavePrompt(TINT *a_pAnswer, ASaveFile *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pAnswerAC = a_pAnswer;
    m_pSaveFile = a_pMemory;
}

void ASavePrompt::OnRemoval()
{
    SaveLoadSKU::OnRemoval();

    switch (m_iResult) {
    case 1:
        *m_pAnswerAC = 1;
        break;
    case -8:
        *m_pAnswerAC = 2;
        break;
    default:
        *m_pAnswerAC = 0;
        break;
    }
}

ASavePrompt::~ASavePrompt()
{
}
