// Unit 0x7F0BB31C-0x7F0BB4EC (was game/ANTEntityComponent.cpp): ANTEntityComponent
// (include/game/ANTEntityComponent.h), the base of the entity components.

#include <new>
#include "game/ANTEntityComponent.h"

TDEFINE_CLASS_NORUNTIME(ANTEntityComponent, TObject, 0x10000, 1);

ANTEntityComponent::ANTEntityComponent()
{
    m_fTickInterval = 1.0f / 60.0f;
    m_pOwner = TNULL;
    m_iEnabled = 1;
    m_fTimeSinceTick = 0.0f;
}
