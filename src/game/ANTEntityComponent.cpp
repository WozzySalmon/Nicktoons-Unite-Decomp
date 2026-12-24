// Unit 0x7F0BB31C-0x7F0BB4EC (was game/Unk7F0BB31C.cpp): ANTEntityComponent
// (include/game/ANTEntityComponent.h), the base of the entity components.

#include <new>
#include "game/ANTEntityComponent.h"

TDEFINE_CLASS_NORUNTIME(ANTEntityComponent, TObject, 0x10000, 1);

ANTEntityComponent::ANTEntityComponent()
{
    m_fUnk08 = 1.0f / 60.0f;
    m_pOwner = TNULL;
    m_iEnabled = 1;
    m_fUnk14 = 0.0f;
}
