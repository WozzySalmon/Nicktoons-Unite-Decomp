// Unit 0x7F00F70C-0x7F00F7F0: TUnk7F00F70C, the save/load object that asks
// where to save (include/game/AGoddardSaveState.h). Its .rodata has no
// "[ERROR]" string.
#include <new>
#include "game/AGoddardSaveState.h"

TUnk7F00F70C::TUnk7F00F70C(TINT *a_pAnswer, TUnk7F240314 *a_pMemory)
    : TUnk7F240BBCGoddard(a_pMemory, 1)
{
    m_pAnswerAC = a_pAnswer;
    m_pMemoryB0 = a_pMemory;
}

void TUnk7F00F70C::Unk17()
{
    TUnk7F240BBCGoddard::Unk17();

    switch (m_aUnk[0x74 / 4 - 1]) {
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

TUnk7F00F70C::~TUnk7F00F70C()
{
}
