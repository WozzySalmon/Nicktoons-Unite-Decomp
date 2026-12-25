// Unit 0x7F13CC30-0x7F13CFA8: ATimer (include/game/ATimer.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ATimer.h"

TDEFINE_CLASS(ATimer, ANTWorldEntity, 0x10000, 16);

ATimer::ATimer()
    : m_fDelay(0.0f), m_fTimeLeft(0.0f), m_iCounting(0)
{
}

ATimer::~ATimer()
{
}

void ATimer::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);

    if (m_iCounting == 1) {
        TFLOAT fRemaining = m_fTimeLeft - a_fDeltaTime;
        m_fTimeLeft = fRemaining;

        if (fRemaining <= 0.0f) {
            if (GetFirstTarget()) {
                GetFirstTarget()->OnTriggered(this, TNULL);
                m_iCounting = 0;
            }
        }
    }
}

void ATimer::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iCounting == 0) {
        m_iCounting = 1;
        m_fTimeLeft = m_fDelay;
    }
}

void ATimer::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetValue(m_fDelay, "Delay");
}
