// Unit 0x7F13CC30-0x7F13CFA8: ATimer (include/game/ATimer.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ATimer.h"

TDEFINE_CLASS(ATimer, ANTWorldEntity, 0x10000, 16);

ATimer::ATimer()
    : m_fUnkE0(0.0f), m_fUnkE4(0.0f), m_iUnkE8(0)
{
}

ATimer::~ATimer()
{
}

void ATimer::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);

    if (m_iUnkE8 == 1) {
        TFLOAT fRemaining = m_fUnkE4 - a_fDeltaTime;
        m_fUnkE4 = fRemaining;

        if (fRemaining <= 0.0f) {
            if (GetFirstTarget()) {
                GetFirstTarget()->OnTriggered(this, TNULL);
                m_iUnkE8 = 0;
            }
        }
    }
}

void ATimer::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnkE8 == 0) {
        m_iUnkE8 = 1;
        m_fUnkE4 = m_fUnkE0;
    }
}

void ATimer::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->Unk7F069E78(m_fUnkE0, "Delay");
}
