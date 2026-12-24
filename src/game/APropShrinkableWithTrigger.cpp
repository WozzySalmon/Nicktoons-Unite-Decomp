// Unit 0x7F16BF6C-0x7F16C240: APropShrinkableWithTrigger
// (include/game/APropShrinkable.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// inline SetName strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropShrinkable.h"

TDEFINE_CLASS(APropShrinkableWithTrigger, APropShrinkable, 0x10000, 16);

APropShrinkableWithTrigger::APropShrinkableWithTrigger()
    : m_iUnk190(0)
{
}

APropShrinkableWithTrigger::~APropShrinkableWithTrigger() {}

void APropShrinkableWithTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    APropShrinkable::ProcessParams(a_pProperties);
}

void APropShrinkableWithTrigger::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk160 == 3 && m_iUnk190 == 0) {
        GetFirstTarget()->OnTriggered(this, TNULL);
        m_iUnk190 = 1;
    }
    APropShrinkable::Tick(a_fDeltaTime);
}
