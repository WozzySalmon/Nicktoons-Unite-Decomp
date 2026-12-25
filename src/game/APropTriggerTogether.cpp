// Unit 0x7F155494-0x7F155894: APropTriggerTogether, a trigger that keeps
// track of up to four players that entered it.

#include <new>
// Nothing here uses TTextureFactory, but the original's .rodata has its two
// HAL names (and TRenderName.h's message) after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/APropTriggerTogether.h"
#include "game/APlayerEntity.h"

TDEFINE_CLASS(APropTriggerTogether, APropTrigger, 0x10000, 16);

APropTriggerTogether::APropTriggerTogether()
{
    ClearEntities();
}

void APropTriggerTogether::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (!a_rObject.GetClass()->IsA(pClass))
        return;
    TINT i = 0;
    for (TINT n = 0; n < 4; ++n, ++i) {
        if (m_aEntities[i] != TNULL && *a_rObject.GetClass() == *m_aEntities[i]->GetClass())
            return;
    }
    for (TINT n = 0; n < 4; ++n) {
        if (m_aEntities[n] == TNULL) {
            m_aEntities[n] = &static_cast<ANTWorldEntity &>(a_rObject);
            return;
        }
    }
}

void APropTriggerTogether::Tick(TFLOAT a_fDeltaTime)
{
    APropTrigger::Tick(a_fDeltaTime);
    TBOOL bAll = TTRUE;
    for (TINT i = 0; i < 4; ++i) {
        if (m_aEntities[i] == TNULL) {
            bAll = TFALSE;
            break;
        }
    }
    if (bAll == TTRUE) {
        if (GetFirstTarget() != TNULL)
            GetFirstTarget()->OnTriggered(this, TNULL);
    }
    ClearEntities();
}

void APropTriggerTogether::ClearEntities()
{
    for (TINT i = 3; i >= 0; --i)
        m_aEntities[i] = TNULL;
}
