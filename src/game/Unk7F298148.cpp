// Unit 0x7F298148-0x7F298260: the global TUnk8012EF50 (include/game/Unk7F298148.h).

#include <new>
#include "game/Unk7F298148.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"


TUnk8012EF50::TUnk8012EF50()
{
    m_iUnk00 = 0;
    TUtil::MemSet(m_aUnk04, 0, sizeof(m_aUnk04));
}

TUnk8012EF50::~TUnk8012EF50()
{
}

TUnk8012EF50 lbl_8012EF50;
