// Unit 0x7F14E008-0x7F14E698 (will be game/APropPausedPlatform.cpp):
// APropPausedPlatform (include/game/APropPausedPlatform.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropPausedPlatform.h"

TDEFINE_CLASS(APropPausedPlatform, APropLift, 0x10000, 16);

APropPausedPlatform::APropPausedPlatform()
{
    m_iMoveMode = 1;
}

APropPausedPlatform::~APropPausedPlatform()
{
}

void APropPausedPlatform::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    m_iTriggered = 1;
}

void APropPausedPlatform::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iTriggered != 1)
        return;

    if (m_iMoving == 0) {
        if (m_iLiftState == 0) {
            if (m_iEntry >= m_oEntries.Size() - 1)
                m_iLiftState = 1;
        } else if (m_iLiftState == 1) {
            if (m_iEntry <= 0)
                m_iLiftState = 0;
        }

        if (m_iLiftState == 0) {
            if (m_iEntry < m_oEntries.Size() - 1) {
                m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                m_vMoveTo = m_oEntries.Data()[++m_iEntry].m_oPosition.m_oPos;
                GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                            m_oEntries.Data()[m_iEntry - 1].m_afValues[0]);
            }
        } else if (m_iLiftState == 1) {
            if (m_iEntry > 0) {
                m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                m_vMoveTo = m_oEntries.Data()[--m_iEntry].m_oPosition.m_oPos;
                GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                            m_oEntries.Data()[m_iEntry + 1].m_afValues[0]);
            }
        }
    }

    MoveTowards(m_vMoveFrom, m_vMoveTo, a_fDeltaTime);
    UpdateDelay(m_oEntries.Data()[m_iEntry], a_fDeltaTime);
    if (m_iRotationDone == 0)
        UpdateRotation(m_oEntries.Data()[m_iEntry], a_fDeltaTime);

    if (m_iMoving == 0 && ATriggerUtil::GetFirstTarget() != TNULL) {
        ATriggerUtil::GetFirstTarget()->OnTriggered(this, TNULL);
        m_iTriggered = 0;
    }
}
