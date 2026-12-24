// Unit 0x7F0152E8-0x7F0154C0 (the second file of the old
// game/AHudDataFile.cpp): AHudElement (include/game/AHudElement.h).

#include <new>
#include "game/AHudElement.h"

TDEFINE_CLASS_NORUNTIME(AHudElement, TObject, 0x10000, 1);

// GCC stores the last two in the other order.
AHudElement::AHudElement(Mask a_eMask)
{
    m_eMask = a_eMask;
    m_bForceHide = TFALSE;
    m_bCurrentlyVisible = TFALSE;
}

AHudElement::~AHudElement() {}
