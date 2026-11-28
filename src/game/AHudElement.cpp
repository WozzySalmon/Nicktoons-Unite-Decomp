// Unit 0x7F0152E8-0x7F0154C0 (the second file of the old
// game/Unk7F015224.cpp): AHudElement (include/game/AHudElement.h).

#include <new>
#include "game/AHudElement.h"

TDEFINE_CLASS_NORUNTIME(AHudElement, TObject, 0x10000, 1);

AHudElement::AHudElement(TINT a_iUnk)
{
    m_iUnk0C = a_iUnk;
    m_iUnk10 = 0;
    m_bUnk14 = TFALSE;
}

AHudElement::~AHudElement() {}
