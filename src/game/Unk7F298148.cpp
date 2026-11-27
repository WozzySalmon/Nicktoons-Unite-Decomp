// Unit 0x7F298148-0x7F298260: the global TUnk8012EF50 (include/game/Unk7F298148.h).

#include <new>
#include "game/Unk7F298148.h"
#include "toshi/TMemory.h"

// TUtil::MemSet in OpenBarnyard: memset (in game/Unk7F298260.cpp).
extern "C" void *fn_7F29842C(void *a_pMem, TINT a_iValue, TUINT a_uiSize);

TUnk8012EF50::TUnk8012EF50()
{
    m_iUnk00 = 0;
    fn_7F29842C(m_aUnk04, 0, sizeof(m_aUnk04));
}

TUnk8012EF50::~TUnk8012EF50()
{
}

TUnk8012EF50 lbl_8012EF50;
