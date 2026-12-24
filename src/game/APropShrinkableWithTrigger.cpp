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

void APropShrinkableWithTrigger::Unk7F0828CC(AEntityParams *a_pProperties)
{
    APropShrinkable::Unk7F0828CC(a_pProperties);
}

void APropShrinkableWithTrigger::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk160 == 3 && m_iUnk190 == 0) {
        Unk7F13F218()->Unk7F08467C(this, TNULL);
        m_iUnk190 = 1;
    }
    APropShrinkable::Unk7F082B5C(a_fDeltaTime);
}
